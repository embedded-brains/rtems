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

#include <gdt.h>

#include <rtems/score/cpu.h>

#if defined(RTEMS_SMP)
#define AMD64_PROCESSOR_COUNT CPU_MAXIMUM_PROCESSORS
#else
#define AMD64_PROCESSOR_COUNT 1
#endif

/*
 * The interrupt entry code keeps the frame of the processor and three
 * registers on this stack.
 */
#define AMD64_INTERRUPT_ENTRY_STACK_SIZE 64

/* The null, code and data segments come before the task state segments */
#define GDT_TSS_FIRST_INDEX 3

/* A task state segment descriptor takes two entries */
#define GDT_TSS_ENTRY_COUNT 2

/* Present, privilege level 0, available 64-bit task state segment */
#define GDT_TSS_ACCESS 0x89

/*
 * The task state segment tells the processor which stack to use when an
 * interrupt arrives.  The processor finds it through a descriptor in the
 * global descriptor table, which the ltr instruction selects.  It is not
 * related to RTEMS tasks.
 */
typedef struct {
    uint32_t reserved_0;
    uint64_t rsp[3];
    uint64_t reserved_1;
    uint64_t ist[7];
    uint64_t reserved_2;
    uint16_t reserved_3;
    uint16_t io_map_base;
} RTEMS_PACKED amd64_task_state_segment;

static amd64_task_state_segment amd64_tss[AMD64_PROCESSOR_COUNT];

static uint8_t amd64_interrupt_entry_stacks[AMD64_PROCESSOR_COUNT]
    [AMD64_INTERRUPT_ENTRY_STACK_SIZE] RTEMS_ALIGNED(16);

/*
 * The NMI, the double fault and the machine check have one stack each.  The
 * processor blocks a nested NMI and shuts down on a nested double fault or
 * machine check, so none of these stacks is in use twice while the fatal error
 * handler runs with interrupts disabled.  bsp_reset() enables interrupts, so a
 * thread dispatch may suspend the handler on its stack.  A second NMI, double
 * fault or machine check on the same processor then overwrites this stack.
 *
 * TODO: A libdebugger backend will need a stack of its own for the debug
 * exception in the future.
 */
static uint8_t amd64_nmi_stacks[AMD64_PROCESSOR_COUNT]
    [AMD64_EXCEPTION_STACK_SIZE] RTEMS_ALIGNED(16);

static uint8_t amd64_double_fault_stacks[AMD64_PROCESSOR_COUNT]
    [AMD64_EXCEPTION_STACK_SIZE] RTEMS_ALIGNED(16);

static uint8_t amd64_machine_check_stacks[AMD64_PROCESSOR_COUNT]
    [AMD64_EXCEPTION_STACK_SIZE] RTEMS_ALIGNED(16);

static uint8_t amd64_raw_interrupt_stacks[AMD64_PROCESSOR_COUNT]
    [AMD64_RAW_INTERRUPT_STACK_SIZE] RTEMS_ALIGNED(16);

/*
 * The processor sets the busy flag of a task state segment descriptor when it
 * loads the task register.
 */
static gdt_entry gdt_entries[
    GDT_TSS_FIRST_INDEX + GDT_TSS_ENTRY_COUNT * AMD64_PROCESSOR_COUNT
] = {
    {0, 0, 0, 0, 0, 0},               /* NULL segment */
    {0xFFFF, 0, 0, 0x9E, 0xAF, 0},    /* Code segment */
    {0xFFFF, 0, 0, 0x92, 0xCF, 0}     /* Data segment */
};

const gdt_desc amd64_gdt_descriptor = {
    sizeof(gdt_entries) - 1,
    (uint64_t) gdt_entries
};

void amd64_load_task_state_segment(uint32_t cpu_index)
{
    amd64_task_state_segment *tss = &amd64_tss[cpu_index];
    uint32_t index = GDT_TSS_FIRST_INDEX + GDT_TSS_ENTRY_COUNT * cpu_index;
    gdt_entry *entry = &gdt_entries[index];
    uint64_t base = (uint64_t) tss;
    uint32_t limit = sizeof(*tss) - 1;
    uint16_t selector = (uint16_t) (index * sizeof(gdt_entry));

    tss->ist[AMD64_IST_INDEX_INTERRUPT - 1] = (uint64_t)
        &amd64_interrupt_entry_stacks[cpu_index]
            [AMD64_INTERRUPT_ENTRY_STACK_SIZE];
    tss->ist[AMD64_IST_INDEX_NMI - 1] = (uint64_t)
        &amd64_nmi_stacks[cpu_index][AMD64_EXCEPTION_STACK_SIZE];
    tss->ist[AMD64_IST_INDEX_DOUBLE_FAULT - 1] = (uint64_t)
        &amd64_double_fault_stacks[cpu_index][AMD64_EXCEPTION_STACK_SIZE];
    tss->ist[AMD64_IST_INDEX_MACHINE_CHECK - 1] = (uint64_t)
        &amd64_machine_check_stacks[cpu_index][AMD64_EXCEPTION_STACK_SIZE];
    tss->ist[AMD64_IST_INDEX_RAW - 1] = (uint64_t)
        &amd64_raw_interrupt_stacks[cpu_index][AMD64_RAW_INTERRUPT_STACK_SIZE];
    tss->io_map_base = sizeof(*tss);

    /* The first entry has the layout of a segment descriptor */
    entry[0].limit_low = (uint16_t) limit;
    entry[0].base_low = (uint16_t) base;
    entry[0].base_middle = (uint8_t) (base >> 16);
    entry[0].access = GDT_TSS_ACCESS;
    entry[0].gran_limit_middle = (uint8_t) ((limit >> 16) & 0xf);
    entry[0].base_high = (uint8_t) (base >> 24);

    /*
     * The second entry holds bits 32 to 63 of the base in its first four
     * bytes.  The other bytes are reserved and stay zero.
     */
    entry[1].limit_low = (uint16_t) (base >> 32);
    entry[1].base_low = (uint16_t) (base >> 48);

    __asm__ volatile ("ltr %0" : : "r" (selector) : "memory");
}
