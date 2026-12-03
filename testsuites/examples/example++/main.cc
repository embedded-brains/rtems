/* SPDX-License-Identifier: BSD-2-Clause */

/*
 * Copyright (C) 2021, 2025 embedded brains GmbH & Co. KG
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
 * AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE
 * LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
 * CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
 * SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
 * INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
 * CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
 * ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 */

/**
 * @file
 *
 * @ingroup RTEMSExamplesCxx
 *
 * @brief This source file provides the application of the C++ example.
 */

#include <mutex>

#include <rtems/bspIo.h>

#include "appl-config.h"

/**
 * @defgroup RTEMSExamplesCxx C++ Example
 *
 * @ingroup Examples
 *
 * @brief This group contains an application in C++ which prints a text while
 *   it owns a std::mutex.
 *
 * The initialization task calls main(), which prints "Hello, C++ world!".  The
 * example shows that an application in C++ uses the synchronization of the
 * C++ standard library on RTEMS.
 *
 * The std::mutex is a self-contained object, so it needs no option of the
 * application configuration.  The configuration therefore allows only the
 * initialization task with #CONFIGURE_MAXIMUM_TASKS.  The other options are
 * those of the @ref RTEMSExamplesBase.
 */

static const char hello_world[] = "Hello, C++ world!\n";

static std::mutex mtx;

static void print(const char *str)
{
	std::lock_guard<std::mutex> guard(mtx);

	while (*str != '\0') {
		rtems_putc(*str);
		++str;
	}
}

int main(void)
{
	print(hello_world);
	return 0;
}
