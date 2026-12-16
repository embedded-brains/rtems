#!/usr/bin/env python3
# SPDX-License-Identifier: BSD-2-Clause
""" Check the static analysers against the seeded defects. """

# Copyright (C) 2026 embedded brains GmbH & Co. KG
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions
# are met:
# 1. Redistributions of source code must retain the above copyright
#    notice, this list of conditions and the following disclaimer.
# 2. Redistributions in binary form must reproduce the above copyright
#    notice, this list of conditions and the following disclaimer in the
#    documentation and/or other materials provided with the distribution.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
# AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
# IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
# ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
# LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
# CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
# SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
# INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
# CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
# ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
# POSSIBILITY OF SUCH DAMAGE.

# Metis applies each seeded defect of tooling/seeded-defects/ to the source
# tree of the analysis of a package build and runs Cppcheck and the Clang
# Static Analyzer on it.  A package build with the steps of PREREQUISITES must
# exist in the workspace.  The commands of the analysers come from the make
# items of spec-pkg-analysis/, substituted by specmakesub in the context of the
# analysis items of the package.
#
# A seeded defect is a patch file of git format-patch.  Its subject names the
# defect.  The trailer Kind: gives the defect class.  The trailers Cppcheck:
# and Clang: give the expectation of each tool:
#
#   found RULE     the patched function has a new finding of RULE
#   absent RULE    the patched function has no new finding of RULE
#   complete       the patched unit compiles and is analysed to completion
#
# The patched unit of each tool has to compile and be analysed to completion
# for every expectation.  Metis fails if an expected finding is missing or if
# a patched unit is not analysed.  It reports a finding which an absent
# expectation does not expect, so that the expectation can be raised.

import argparse
import contextlib
import dataclasses
import email
import email.policy
import json
import logging
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
import time
from typing import Any, Iterator

import yaml

_ROOT = Path(__file__).resolve().parent.parent

_TOOLS = {
    "Cppcheck": "cppcheck",
    "Clang": "clang-analyzer",
}

# The warning flags of the Clang analyser build.  The flags of the package build
# turn warnings into errors, and some seeded defects give a warning.
_WARNING_FLAGS = "-Wall -Wextra"

# The prerequisite steps of the package build relative to the component.
PREREQUISITES = ("deployment-qual-only", "config-qual-only-analyzer")

# The Cppcheck messages which show that a unit was not analysed completely.
_CPPCHECK_INCOMPLETE = frozenset(
    ("cppcheckError", "internalAstError", "internalError",
     "preprocessorErrorDirective", "syntaxError", "unhandledChar",
     "unknownMacro", "missingFile", "includeNestedTooDeeply",
     "instantiationError"))

_EXPECTATION = re.compile(r"^(found|absent)\s+(\S+)$|^complete$")

_TEMPLATE = re.compile(r"\$\{\.:/(params|make-params|output)/([^}]+)\}")


@dataclasses.dataclass
class SeededDefect:
    """ Describes a seeded defect. """
    path: Path
    subject: str
    kind: str
    expectations: dict[str, tuple[str, str]]
    patch: str
    files: list[str]


@dataclasses.dataclass
class Finding:
    """ Describes a finding of a SARIF log. """
    rule: str
    locations: list[tuple[str, int]]


def _parse_seeded_defect(path: Path) -> SeededDefect:
    message = email.message_from_bytes(path.read_bytes(),
                                       policy=email.policy.default)
    subject = re.sub(r"^\[PATCH[^]]*\]\s*", "", str(message["Subject"]))
    body = message.get_content()
    head, separator, patch = body.partition("\n---\n")
    if not separator:
        raise ValueError(f"{path}: the patch file has no diff")
    trailers: dict[str, str] = {}
    for line in head.splitlines():
        match = re.match(r"^([A-Za-z-]+):\s*(.*)$", line)
        if match:
            trailers[match.group(1)] = match.group(2).strip()
    kind = trailers.get("Kind")
    if not kind:
        raise ValueError(f"{path}: the trailer Kind: is missing")
    expectations: dict[str, tuple[str, str]] = {}
    for tool in _TOOLS:
        value = trailers.get(tool)
        if value is None:
            raise ValueError(f"{path}: the trailer {tool}: is missing")
        match = _EXPECTATION.match(value)
        if match is None:
            raise ValueError(f"{path}: the trailer {tool}: has the invalid "
                             f"expectation '{value}'")
        if match.group(1):
            expectations[tool] = (match.group(1), match.group(2))
        else:
            expectations[tool] = ("complete", "")
    files = re.findall(r"^\+\+\+ b/(\S+)$", patch, re.M)
    if not files:
        raise ValueError(f"{path}: the diff changes no file")
    return SeededDefect(path, subject, kind, expectations, patch, files)


def _functions(source: Path, patch: str) -> dict[str, list[tuple[int, int]]]:
    """
    Return the line ranges of the functions which contain a hunk of the patch
    in the patched source tree.
    """
    ranges: dict[str, list[tuple[int, int]]] = {}
    current = ""
    for line in patch.splitlines():
        match = re.match(r"^\+\+\+ b/(\S+)$", line)
        if match:
            current = match.group(1)
            continue
        match = re.match(r"^@@ -\d+(?:,\d+)? \+(\d+)(?:,(\d+))? @@", line)
        if match:
            start = int(match.group(1))
            count = int(match.group(2) or "1")
            lines = (source / current).read_text(
                encoding="utf-8", errors="replace").splitlines()
            ranges.setdefault(current, []).append(
                _function_range(lines, start, start + max(count, 1) - 1))
    return ranges


def _function_range(lines: list[str], first: int,
                    last: int) -> tuple[int, int]:
    """
    Return the lines of the function definition around the lines.  A function
    body opens with a brace in the first column and closes with a brace in the
    first column.  The definition starts after the preceding empty line.
    """
    begin = first
    while begin > 1 and lines[begin - 1] != "{":
        begin -= 1
    while begin > 1 and lines[begin - 2].strip() and lines[begin - 2] != "}":
        begin -= 1
    end = last
    while end < len(lines) and lines[end - 1] != "}":
        end += 1
    return begin, end


def _sarif_findings(paths: Iterator[Path]) -> list[Finding]:
    findings: list[Finding] = []
    for path in paths:
        log = json.loads(path.read_text(encoding="utf-8"))
        for run in log["runs"]:
            for result in run.get("results", []):
                locations: list[tuple[str, int]] = []
                for location in result.get("locations", []):
                    locations.append(_physical(location))
                for flow in result.get("codeFlows", []):
                    for thread in flow.get("threadFlows", []):
                        for item in thread.get("locations", []):
                            locations.append(_physical(item["location"]))
                findings.append(
                    Finding(result.get("ruleId", ""),
                            [item for item in locations if item[0]]))
    return findings


def _physical(location: dict) -> tuple[str, int]:
    physical = location.get("physicalLocation", {})
    uri = physical.get("artifactLocation", {}).get("uri", "")
    line = physical.get("region", {}).get("startLine", 0)
    return uri, line


def _count(findings: list[Finding], rule: str,
           ranges: dict[str, list[tuple[int, int]]]) -> int:
    count = 0
    for finding in findings:
        if rule and finding.rule != rule:
            continue
        for uri, line in finding.locations:
            if any(begin <= line <= end for begin, end in ranges.get(uri, [])):
                count += 1
                break
    return count


def _rules(findings: list[Finding],
           ranges: dict[str, list[tuple[int, int]]]) -> dict[str, int]:
    rules: dict[str, int] = {}
    for finding in findings:
        for uri, line in finding.locations:
            if any(begin <= line <= end for begin, end in ranges.get(uri, [])):
                rules[finding.rule] = rules.get(finding.rule, 0) + 1
                break
    return rules


class _Analysis:
    """ Runs one analyser with the commands of its make item. """

    def __init__(self, tool: str, actions: list[dict], directory: Path,
                 extra: list[str]) -> None:
        self.tool = tool
        self.actions = actions
        self.directory = directory
        self.extra = extra

    def _subprocesses(self) -> Iterator[dict]:
        for action in self.actions:
            if action["action"] == "subprocess":
                yield action

    def run(self, log: Path, patched: bool = False) -> int:
        """
        Run the analysis and return the exit status.  A patched run keeps the
        configuration of the baseline, so that the build analyses only the
        changed units.
        """
        with log.open("a", encoding="utf-8") as file:
            for action in self._subprocesses():
                if patched and "configure" in action["command"]:
                    continue
                status = _run_action(action, self.extra, file)
                if status != action.get("expected-return-code", 0):
                    return status or 1
        return 0


def _run_action(action: dict, extra: list[str], file) -> int:
    command = list(action["command"])
    if command[0] in ("cppcheck", "scan-build"):
        command[1:1] = extra
    env = dict(os.environ)
    for item in action.get("env", []):
        name = item["name"]
        if item["action"] == "path-prepend":
            env[name] = f"{item['value']}:{env.get(name, '')}"
        elif item["action"] == "set":
            env[name] = item["value"]
        else:
            raise ValueError(f"unsupported environment action {item}")
    file.write(f"$ cd {action['working-directory']} && "
               f"{' '.join(command)}\n")
    file.flush()
    stdout = action.get("stdout")
    with open(stdout, "w", encoding="utf-8"
              ) if stdout else contextlib.nullcontext(file) as out:
        result = subprocess.run(command,
                                cwd=action["working-directory"],
                                env=env,
                                stdout=out,
                                stderr=file,
                                check=False)
    return result.returncode


def _substitute_make_item(make: dict, analysis: dict, output: Path,
                          build: Path) -> str:
    """
    Replace the parameters and the output directory of the make item.  The
    remaining substitutions need the context of the analysis item.
    """
    link = next(link for link in analysis["links"]
                if link.get("role") == "make")
    make_params = link.get("params", {})
    params = make.get("params", {})

    def _replace(text: str, depth: int = 0) -> str:
        if depth > 8:
            raise ValueError(f"the substitution of '{text}' does not end")

        def _one(match: re.Match) -> str:
            kind, key = match.group(1), match.group(2)
            if kind == "output":
                if key != "deployment/directory":
                    raise ValueError(f"unsupported output '{key}'")
                return str(output)
            if kind == "make-params":
                return _replace(make_params[key], depth + 1)
            if key == "build-directory":
                return str(build)
            return _replace(params[key], depth + 1)

        return _TEMPLATE.sub(_one, text)

    actions = [
        action for action in make["actions"]
        if action["action"] == "subprocess"
    ]
    return _replace(json.dumps(actions))


def _resolve(args: argparse.Namespace, tool: str, output: Path,
             build: Path) -> list[dict]:
    name = _TOOLS[tool]
    make = yaml.safe_load((_ROOT / "spec-pkg-analysis" / "pkg" / "make" /
                           f"{name}.yml").read_text(encoding="utf-8"))
    uid = f"{args.component}/analysis-{name}-qual-only"
    analysis = json.loads(
        (args.workspace / "build" / "spec" /
         f"{uid.lstrip('/')}.json").read_text(encoding="utf-8"))
    text = _substitute_make_item(make, analysis, output, build)
    result = subprocess.run([
        str(args.specmakesub), "--cache-directory",
        str(args.cache_directory), "--spec-directory",
        str(args.workspace / "build" / "spec"), uid
    ],
                            input=text + "\n",
                            capture_output=True,
                            text=True,
                            check=True)
    return json.loads(result.stdout)


def _apply(source: Path, patch: Path, reverse: bool = False) -> None:
    """
    Apply the patch to the source tree.  The source tree of a package build
    may be a subdirectory of a Git repository, so git apply does not fit.
    """
    command = [
        "patch", "-p1", "--batch", "--silent", "--no-backup-if-mismatch", "-i",
        str(patch.resolve())
    ]
    command.append("--reverse" if reverse else "--forward")
    subprocess.run(command, cwd=source, check=True)


def _set_warning_flags(actions: list[dict], build: Path) -> None:
    """
    Configure the Clang analyser build with a copy of the configuration file
    of the package which sets the warning flags.
    """
    for action in actions:
        command = action["command"]
        for index, argument in enumerate(command):
            if argument.startswith("--rtems-config="):
                config = Path(argument.split("=", 1)[1])
                lines = config.read_text(encoding="utf-8").splitlines()
                sections = [
                    i for i, line in enumerate(lines) if line.startswith("[")
                ]
                if len(sections) != 1:
                    raise ValueError(f"{config}: expected one section")
                lines.insert(sections[0] + 1,
                             f"WARNING_FLAGS = {_WARNING_FLAGS}")
                build.mkdir(parents=True, exist_ok=True)
                copy = build.parent / "config-metis.ini"
                copy.write_text("\n".join(lines) + "\n", encoding="utf-8")
                command[index] = f"--rtems-config={copy}"


def _source_directory(actions: list[dict]) -> Path:
    for action in actions:
        if action["command"][0] == "scan-build":
            return Path(action["working-directory"])
    raise ValueError("the Clang make item has no scan-build command")


def _clang_incomplete(output: Path, log: Path, units: list[str]) -> list[str]:
    problems = [
        f"the analyser failed on {path}"
        for failure in output.rglob("failures")
        for path in sorted(failure.glob("*.stderr.txt"))
    ]
    compiled = set(
        re.findall(r"^\[\s*\d+/\d+\] Compiling (\S+)$",
                   log.read_text(encoding="utf-8", errors="replace"), re.M))
    for unit in units:
        if unit.endswith((".c", ".cc", ".cpp")) and unit not in compiled:
            problems.append(f"the build did not analyse {unit}")
    if not any(output.rglob("*.sarif")):
        problems.append("the analyser wrote no SARIF file")
    return problems


def _cppcheck_incomplete(findings: list[Finding]) -> list[str]:
    """
    Return the fatal messages of a Cppcheck run.  Cppcheck reports a syntax
    error of a header once for all units, so each fatal message counts,
    whatever file it names.
    """
    return [
        f"{finding.rule} in {uri}:{line}" for finding in findings
        if finding.rule in _CPPCHECK_INCOMPLETE
        for uri, line in finding.locations[:1]
    ]


def _judge(defect: SeededDefect, tool: str, baseline: list[Finding],
           findings: list[Finding], ranges: dict[str, list[tuple[int, int]]],
           problems: list[str]) -> tuple[str, str]:
    kind, rule = defect.expectations[tool]
    new = _rules(findings, ranges)
    old = _rules(baseline, ranges)
    added = {key: value - old.get(key, 0) for key, value in new.items()}
    added = {key: value for key, value in added.items() if value > 0}
    detail = ", ".join(f"{key} {value}"
                       for key, value in sorted(added.items()))
    if problems:
        return "fail", "; ".join(problems)
    if kind == "found":
        if added.get(rule, 0) > 0:
            return "pass", detail
        return "fail", f"{rule} missing" + (f", new: {detail}"
                                            if detail else "")
    if kind == "absent" and added.get(rule, 0) > 0:
        return "found", detail
    return "pass", detail


def _baseline(analysis: _Analysis, output: Path, log: Path) -> None:
    shutil.rmtree(output, ignore_errors=True)
    output.mkdir(parents=True)
    status = analysis.run(log)
    if status != 0:
        raise RuntimeError(f"{analysis.tool}: the baseline analysis failed "
                           f"with status {status}, see {log}")


def _findings(output: Path) -> list[Finding]:
    return _sarif_findings(sorted(output.rglob("*.sarif")))


def main(argv: list[str]) -> int:
    """ Run Metis. """
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--workspace",
                        type=Path,
                        default=_ROOT / "workspace",
                        help="the workspace of the package build")
    parser.add_argument("--component",
                        required=True,
                        help="the component UID of the BSP, for example "
                        "/pkg/sparc/gr712rc/smp")
    parser.add_argument("--work-directory",
                        type=Path,
                        default=_ROOT / "workspace" / "metis",
                        help="the directory of the Metis runs")
    parser.add_argument("--specmakesub",
                        type=Path,
                        default=Path(sys.executable).parent / "specmakesub",
                        help="the specmakesub command")
    parser.add_argument("--cache-directory",
                        type=Path,
                        default=None,
                        help="the item cache directory of specmakesub")
    parser.add_argument("--tool",
                        choices=sorted(_TOOLS),
                        action="append",
                        help="run only this tool; the option can be given "
                        "multiple times")
    parser.add_argument("--extra",
                        action="append",
                        default=[],
                        metavar="TOOL=ARGUMENT",
                        help="add the argument to the analyser of the tool")
    parser.add_argument("--report",
                        type=Path,
                        help="write the report in Markdown to this file")
    parser.add_argument("patches",
                        type=Path,
                        nargs="*",
                        help="the seeded defects, by default all of "
                        "tooling/seeded-defects/")
    args = parser.parse_args(argv[1:])
    logging.basicConfig(level=logging.INFO,
                        format="%(asctime)s %(levelname)-8s %(message)s")
    work = args.work_directory.resolve()
    if args.cache_directory is None:
        args.cache_directory = work / "cache"
    patches = args.patches or sorted(
        (_ROOT / "tooling" / "seeded-defects").glob("*.patch"))
    defects = [_parse_seeded_defect(path) for path in patches]
    tools = args.tool or list(_TOOLS)
    extra: dict[str, list[str]] = {tool: [] for tool in _TOOLS}
    for item in args.extra:
        tool, _, value = item.partition("=")
        extra[tool].append(value)
    rows: list[tuple[str, str, str, str]] = []
    failed = False
    for tool in tools:
        base_output = work / tool / "baseline"
        build = work / tool / "build"
        actions = _resolve(args, tool, base_output, build)
        if tool == "Clang":
            _set_warning_flags(actions, build)
        if tool == "Cppcheck":
            for action in actions:
                if action["command"][0] == "cppcheck":
                    action["command"].insert(
                        1, f"--cppcheck-build-dir={build / 'cppcheck'}")
            (build / "cppcheck").mkdir(parents=True, exist_ok=True)
        source = _source_directory(_resolve(args, "Clang", base_output, build))
        log = work / tool / "log.txt"
        log.unlink(missing_ok=True)
        analysis = _Analysis(tool, actions, base_output, extra[tool])
        start = time.monotonic()
        _baseline(analysis, base_output, log)
        baseline = _findings(base_output)
        if tool == "Cppcheck":
            fatal = _cppcheck_incomplete(baseline)
            if fatal:
                raise RuntimeError(f"{tool}: the baseline analysis is "
                                   f"incomplete: {'; '.join(fatal)}")
        logging.info("%s: baseline with %d findings in %.0f s", tool,
                     len(baseline),
                     time.monotonic() - start)
        for defect in defects:
            output = work / tool / defect.path.stem
            patched = json.loads(
                json.dumps(actions).replace(str(base_output), str(output)))
            run = _Analysis(tool, patched, output, extra[tool])
            shutil.rmtree(output, ignore_errors=True)
            output.mkdir(parents=True)
            run_log = output / "log.txt"
            _apply(source, defect.path)
            try:
                ranges = _functions(source, defect.patch)
                start = time.monotonic()
                status = run.run(run_log, patched=True)
            finally:
                _apply(source, defect.path, reverse=True)
            findings = _findings(output)
            if tool == "Clang":
                problems = _clang_incomplete(output, run_log, defect.files)
            else:
                problems = _cppcheck_incomplete(findings)
            if status != 0:
                problems.insert(0, f"the analysis ended with status {status}")
            verdict, detail = _judge(defect, tool, baseline, findings, ranges,
                                     problems)
            failed = failed or verdict == "fail"
            kind, rule = defect.expectations[tool]
            rows.append((defect.path.stem, tool, f"{kind} {rule}".strip(),
                         f"{verdict}: {detail}" if detail else verdict))
            logging.info("%s: %s: %s, %s, %.0f s", tool, defect.path.stem,
                         verdict, detail,
                         time.monotonic() - start)
        if tool == "Clang":
            for pattern in (".lock-waf*", ".waf*"):
                for path in source.glob(pattern):
                    if path.is_dir():
                        shutil.rmtree(path)
                    else:
                        path.unlink()
    report = [
        "| Seeded defect | Tool | Expectation | Result |",
        "| --- | --- | --- | --- |",
    ] + [f"| {a} | {b} | {c} | {d} |" for a, b, c, d in rows]
    text = "\n".join(report) + "\n"
    sys.stdout.write(text)
    if args.report:
        args.report.write_text(text, encoding="utf-8")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
