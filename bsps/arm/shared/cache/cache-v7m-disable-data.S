/* SPDX-License-Identifier: BSD-2-Clause */

/*
 * Copyright (C) 2023 embedded brains GmbH (http://www.embedded-brains.de)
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

 #include <rtems/asm.h>

	.syntax     unified
	.section    .text.rtems_cache_disable_data

FUNCTION_ENTRY(rtems_cache_disable_data)
    
    ldr	r0, =0xe000ed00 /* CPUID Base Register */
    movs	r3, #0
    push	{r4, lr}
    str.w	r3, [r0, #132]	/* Cache Size Selection Register (CSSELR), set to Level 1 Data Cache */
    dsb	sy
    ldr.w	r3, [r0, #128]	/* Get contents of Cache Size ID Register (CCSIDR) */
    movw	r4, #16352
    ldr	    r2, [r0, #20] /* Configuration and Control Register (CCR) */
    ubfx	ip, r3, #13, #15
    ubfx	lr, r3, #3, #10
    bic.w	r2, r2, #65536
    mov.w	ip, ip, lsl #5
    str	r2, [r0, #20]
    .Lloop2:
    and.w	r1, ip, r4
    mov	r3, lr
    .Lloop1:
    orr.w	r2, r1, r3, lsl #30
    subs	r3, #1
    str.w	r2, [r0, #628] /* Data Cache Clean and Invalidate by Set/Way Register (DCCISW) */
    adds	r2, r3, #1
    bne.n	.Lloop1
    sub.w	ip, ip, #32
    cmn.w	ip, #32
    bne.n	.Lloop2
    dsb	    sy
    isb	    sy
    pop	    {r4, pc}
    nop
    bx      lr
    
FUNCTION_END(rtems_cache_disable_data)