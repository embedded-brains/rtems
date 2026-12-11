/* SPDX-License-Identifier: BSD-2-Clause */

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

/**
 * @file
 *
 * @ingroup RTEMSExamplesOpenMP
 *
 * @brief This header file provides the configuration of the OpenMP example.
 */

#ifndef APPL_CONFIG_H
#define APPL_CONFIG_H

#include <rtems.h>

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#define APPL_NAME "EXAMPLE OPENMP"

int main(void);

/* No thread of the example waits for a timeout, so it needs no clock tick. */
#define CONFIGURE_APPLICATION_DOES_NOT_NEED_CLOCK_DRIVER

/*
 * The example uses at most four processors.  Without SMP support, it runs on
 * one processor.
 */
#ifdef RTEMS_SMP
#define CONFIGURE_MAXIMUM_PROCESSORS 4
#else
#define CONFIGURE_MAXIMUM_PROCESSORS 1
#endif

/*
 * The initialization task is the initial thread of OpenMP.  The limit counts
 * only the tasks of the Classic API.  The threads of libgomp are POSIX
 * threads, see CONFIGURE_MAXIMUM_POSIX_THREADS.
 */
#define CONFIGURE_MAXIMUM_TASKS 1

/* The application provides the storage of the initialization task. */
#define CONFIGURE_MINIMUM_TASKS_WITH_USER_PROVIDED_STORAGE CONFIGURE_MAXIMUM_TASKS

/*
 * OpenMP runs a parallel region with one thread on each processor.  libgomp
 * creates a POSIX thread for each processor except the one of the initial
 * thread.
 */
#define CONFIGURE_MAXIMUM_POSIX_THREADS (CONFIGURE_MAXIMUM_PROCESSORS - 1)

/* libgomp uses one key to release the resources of a thread. */
#define CONFIGURE_MAXIMUM_POSIX_KEYS 1

/* SMP performance requires the red-black tree allocator. */
#define CONFIGURE_WORKSPACE_ALLOCATOR RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE

/*
 * libgomp allocates a block of the C Program Heap for each OpenMP task.  The
 * processor blocks serve these allocations without the lock of the heap.
 */
#define CONFIGURE_MALLOC_CPU_DESCRIPTORS 64

/* The example opens no file. */
#define CONFIGURE_MAXIMUM_FILE_DESCRIPTORS 0

#define CONFIGURE_APPLICATION_DISABLE_FILESYSTEM

#define CONFIGURE_DISABLE_NEWLIB_REENTRANCY

/* libgomp uses thread-local storage. */
#define CONFIGURE_MAXIMUM_THREAD_LOCAL_STORAGE_SIZE RTEMS_ALIGN_UP(256, RTEMS_TASK_STORAGE_ALIGNMENT)

#define CONFIGURE_RTEMS_INIT_TASKS_TABLE

#define CONFIGURE_INIT_TASK_ATTRIBUTES RTEMS_FLOATING_POINT

#define CONFIGURE_INIT_TASK_INITIAL_MODES RTEMS_DEFAULT_MODES

/* The initial thread of OpenMP gets the stack size of a POSIX thread. */
#define CONFIGURE_INIT_TASK_CONSTRUCT_STORAGE_SIZE \
	RTEMS_TASK_STORAGE_SIZE(CONFIGURE_MAXIMUM_THREAD_LOCAL_STORAGE_SIZE + CONFIGURE_MINIMUM_POSIX_THREAD_STACK_SIZE, \
				CONFIGURE_INIT_TASK_ATTRIBUTES)

#define CONFIGURE_IDLE_TASK_STORAGE_SIZE (CONFIGURE_MAXIMUM_THREAD_LOCAL_STORAGE_SIZE + RTEMS_MINIMUM_STACK_SIZE)

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif /* APPL_CONFIG_H */
