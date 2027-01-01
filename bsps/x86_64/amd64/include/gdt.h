/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSBSPsX8664AMD64
 *
 * @brief Global Descriptor Table
 */

/*
 * Copyright (C) 2024 Matheus Pecoraro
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

#ifndef GDT_H
#define GDT_H

#define GDT_CODE_SEG_OFFSET 0x8
#define GDT_DATA_SEG_OFFSET 0x10

/**
 * @brief Interrupt stack table entry used by the interrupts.
 */
#define AMD64_IST_INDEX_INTERRUPT 1

/**
 * @brief Interrupt stack table entry used by the raw interrupt handlers.
 */
#define AMD64_IST_INDEX_RAW 2

/**
 * @brief Size in bytes of the raw interrupt stack of each processor.
 */
#define AMD64_RAW_INTERRUPT_STACK_SIZE 4096

/**
 * @brief Interrupt stack table entry used by the NMI.
 */
#define AMD64_IST_INDEX_NMI 3

/**
 * @brief Interrupt stack table entry used by the double fault.
 */
#define AMD64_IST_INDEX_DOUBLE_FAULT 4

/**
 * @brief Interrupt stack table entry used by the machine check.
 */
#define AMD64_IST_INDEX_MACHINE_CHECK 5

/**
 * @brief Size in bytes of the NMI, double fault and machine check stacks of
 *   each processor.
 */
#define AMD64_EXCEPTION_STACK_SIZE 4096

#ifndef ASM
#include <rtems/score/basedefs.h>

#include <stdint.h>

typedef struct {
    uint16_t limit_low;         /* Lower 16 bits of the limit */
    uint16_t base_low;          /* Lower 16 bits of the base */
    uint8_t  base_middle;       /* Next 8 bits of the base */
    uint8_t  access;            /* Access flags */
    uint8_t  gran_limit_middle; /* Granularity flags and upper 4 bits of the limit */
    uint8_t  base_high;         /* Last 8 bits of the base */
} RTEMS_PACKED gdt_entry;

typedef struct {
    uint16_t size;
    uint64_t addr;
} RTEMS_PACKED gdt_desc;

extern const gdt_desc amd64_gdt_descriptor;

/**
 * @brief Loads the task state segment of the processor into the task
 *   register.
 *
 * The task state segment holds the interrupt stack table.  Each processor
 * calls the function once, before it loads the interrupt descriptor table.
 *
 * @param cpu_index is the index of the executing processor.
 */
void amd64_load_task_state_segment(uint32_t cpu_index);
#endif // ASM

#endif // GDT_H
