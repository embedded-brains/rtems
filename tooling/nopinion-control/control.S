/* SPDX-License-Identifier: BSD-2-Clause */

/* Copyright (C) 2026 embedded brains GmbH & Co. KG */

/*
 * Each function holds one instruction sequence of an erratum which the
 * errata checker nopinion reports.  The package build checks this object
 * with nopinion and compares the report with expected-<part>.txt.
 */

	.text
	.align	16

#define FUNC(name) .global name; .type name, #function; name:

FUNC(control_tn_0009)
	st	%g1, [%o0]
	add	%g1, 1, %g1
	st	%g1, [%o0]
	retl
	 nop

FUNC(control_tn_0011)
	call	1f
	 swap	[%o0], %g1
1:	retl
	 nop

FUNC(control_tn_0012)
	subcc	%g1, 1, %g1
	bne,a	2f
	 fadds	%f0, %f1, %f2
2:	retl
	 nop

FUNC(control_tn_0013)
	fdivs	%f0, %f1, %f2
	fadds	%f3, %f4, %f5
	fadds	%f3, %f4, %f5
	fdivs	%f7, %f8, %f9
	retl
	 nop

FUNC(control_tn_0016)
	fadds	%f0, %f1, %f2
	st	%fsr, [%o0]
	retl
	 nop

FUNC(control_tn_0018)
	jmpl	%g1, %g0
	 rett	%g2
	nop

FUNC(control_asi_0x1c)
	sta	%g1, [%o0] 0x1c
	retl
	 nop

FUNC(control_power_down)
	wr	%g0, %asr19
	retl
	 nop
