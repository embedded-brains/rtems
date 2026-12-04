/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSBSPsAArch64Shared
 *
 * @brief This source file contains the default implementation of
 *   bsp_start_hook_el3_early().
 *
 * Where the MMU or the data cache of EL3 is enabled, the hook cleans and
 * invalidates each data or unified cache level up to the Level of Coherency
 * by set and way.  It then disables the MMU and the caches of EL3.  The hook
 * uses no memory.
 */

/*
 * Copyright (C) 2026 embedded brains GmbH & Co. KG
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

#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#include <rtems/asm.h>

	.section ".bsp_start_text", "ax"

FUNCTION_ENTRY(bsp_start_hook_el3_early)
	mrs	x0, SCTLR_EL3
	mov	x1, #((1 << 2) | (1 << 0))
	tst	x0, x1
	b.eq	.Ldone

	mrs	x0, CLIDR_EL1
	ubfx	x1, x0, #24, #3
	mov	x2, #0
	cbz	x1, .Lcaches_done
.Llevel:
	add	x3, x2, x2, lsl #1
	lsr	x4, x0, x3
	and	x4, x4, #7
	cmp	x4, #2
	b.lt	.Lnext_level
	lsl	x5, x2, #1
	msr	CSSELR_EL1, x5
	isb
	mrs	x6, CCSIDR_EL1
	and	x7, x6, #7
	add	x7, x7, #4
	ubfx	x8, x6, #3, #10
	ubfx	x9, x6, #13, #15
	clz	w10, w8
.Lway:
	mov	x11, x9
.Lset:
	lsl	x12, x8, x10
	orr	x12, x5, x12
	lsl	x13, x11, x7
	orr	x12, x12, x13
	dc	cisw, x12
	subs	x11, x11, #1
	b.ge	.Lset
	subs	x8, x8, #1
	b.ge	.Lway
.Lnext_level:
	add	x2, x2, #1
	cmp	x2, x1
	b.lt	.Llevel
.Lcaches_done:
	dsb	sy

	/* The RES1 fields, and SA set.  The MMU and the caches are off. */
	mov	x0, #0x0838
	movk	x0, #0x30c5, lsl #16
	msr	SCTLR_EL3, x0
	isb
	ic	iallu
	tlbi	alle3
	dsb	sy
	isb
.Ldone:
	ret
FUNCTION_END(bsp_start_hook_el3_early)
