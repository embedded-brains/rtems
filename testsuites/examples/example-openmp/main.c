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
 * @brief This source file provides the application of the OpenMP example.
 */

#include <assert.h>
#include <stdbool.h>

#include <omp.h>

#include <rtems.h>
#include <rtems/bspIo.h>

#include "appl-config.h"

/**
 * @defgroup RTEMSExamplesOpenMP OpenMP Example
 *
 * @ingroup Examples
 *
 * @brief This group contains an application which distributes work to the
 *   processors with OpenMP.
 *
 * The OpenMP example multiplies two matrices in a parallel loop.  It then
 * computes a Fibonacci number with OpenMP tasks.  The compiler
 * translates the OpenMP directives into calls of libgomp, the OpenMP library
 * of GCC.  libgomp runs on the POSIX threads of RTEMS.
 *
 * ### How it works
 *
 * The initialization task is the initial thread of OpenMP.  At the first
 * parallel region, libgomp creates a POSIX thread for each other processor.
 * The threads stay in the thread pool of libgomp and run each parallel region
 * which follows.
 *
 * The loop of multiply() distributes the rows of the product to the threads of
 * the team.  Each thread computes its rows on its own, because no two threads
 * write the same element.  The loop ends with an implicit barrier, so main()
 * checks the product only after all threads finished their rows.
 *
 * The function fibonacci() creates an OpenMP task for one of its two recursive
 * calls.  Any thread of the team runs a pending task.  Below a cutoff, the
 * function computes the number directly, because a task costs more than a
 * small computation.
 *
 * ### Configuration
 *
 * The application configuration contains only what the example uses.  Each
 * option has its documentation in @ref RTEMSApplConfig.
 *
 * | Option | Why the example sets it |
 * | ------ | ----------------------- |
 * | #CONFIGURE_APPLICATION_DOES_NOT_NEED_CLOCK_DRIVER | No thread waits for a timeout, so the example needs no clock tick. |
 * | #CONFIGURE_MAXIMUM_PROCESSORS | The example runs on up to four processors. |
 * | #CONFIGURE_MAXIMUM_TASKS, #CONFIGURE_MINIMUM_TASKS_WITH_USER_PROVIDED_STORAGE | The only task is the initialization task.  The application provides its storage. |
 * | #CONFIGURE_MAXIMUM_POSIX_THREADS | libgomp creates a POSIX thread for each processor except the one of the initial thread. |
 * | #CONFIGURE_MAXIMUM_POSIX_KEYS | libgomp uses one key to release the resources of a thread. |
 * | #CONFIGURE_WORKSPACE_ALLOCATOR | The stacks of the POSIX threads come from the RTEMS Workspace. |
 * | #CONFIGURE_MAXIMUM_FILE_DESCRIPTORS, #CONFIGURE_APPLICATION_DISABLE_FILESYSTEM | The example opens no file. |
 * | #CONFIGURE_DISABLE_NEWLIB_REENTRANCY | The threads use no state of the C library which needs a copy for each thread. |
 * | #CONFIGURE_MAXIMUM_THREAD_LOCAL_STORAGE_SIZE | libgomp uses thread-local storage.  The storage of a task which the application provides has to hold it. |
 * | #CONFIGURE_RTEMS_INIT_TASKS_TABLE, #CONFIGURE_INIT_TASK_ATTRIBUTES, #CONFIGURE_INIT_TASK_INITIAL_MODES, #CONFIGURE_INIT_TASK_CONSTRUCT_STORAGE_SIZE | RTEMS constructs the initialization task in storage of the application.  The task is preemptible and may use the floating-point unit.  Its stack has the size of the stack of a POSIX thread. |
 * | #CONFIGURE_IDLE_TASK_STORAGE_SIZE | The storage of the idle task is a statically allocated area. |
 *
 * ### Try a change
 *
 * Set #CONFIGURE_MAXIMUM_POSIX_THREADS to 1 and run the example again on four
 * processors.  libgomp then fails to create its second POSIX thread.  It
 * prints "libgomp: Thread creation failed" and stops the example.
 */

#define MATRIX_SIZE 64

#define FIBONACCI_INDEX 25

#define FIBONACCI_NUMBER 75025

#define FIBONACCI_CUTOFF 15

static double matrix_a[MATRIX_SIZE][MATRIX_SIZE];

static double matrix_b[MATRIX_SIZE][MATRIX_SIZE];

static double matrix_c[MATRIX_SIZE][MATRIX_SIZE];

static void initialize(void)
{
	int i;
	int j;

	for (i = 0; i < MATRIX_SIZE; ++i) {
		for (j = 0; j < MATRIX_SIZE; ++j) {
			matrix_a[i][j] = i + j;
			matrix_b[i][j] = i - j;
		}
	}
}

static void multiply(void)
{
	int i;

#pragma omp parallel for
	for (i = 0; i < MATRIX_SIZE; ++i) {
		int j;

		for (j = 0; j < MATRIX_SIZE; ++j) {
			double sum;
			int k;

			sum = 0.0;

			for (k = 0; k < MATRIX_SIZE; ++k) {
				sum += matrix_a[i][k] * matrix_b[k][j];
			}

			matrix_c[i][j] = sum;
		}
	}
}

/*
 * The sums of k and k * k for k from 0 to n - 1 give the closed form of
 * (i + k) * (k - j).  All values are integers well below 2^53, so the
 * floating-point arithmetic is exact.
 */
static bool is_product_correct(void)
{
	double n;
	double sum_k;
	double sum_k2;
	int i;
	int j;

	n = MATRIX_SIZE;
	sum_k = n * (n - 1.0) / 2.0;
	sum_k2 = n * (n - 1.0) * (2.0 * n - 1.0) / 6.0;

	for (i = 0; i < MATRIX_SIZE; ++i) {
		for (j = 0; j < MATRIX_SIZE; ++j) {
			double expected;

			expected = sum_k2 + (i - j) * sum_k - n * i * j;

			if (matrix_c[i][j] != expected) {
				return false;
			}
		}
	}

	return true;
}

static int fibonacci(int n)
{
	int a;
	int b;

	if (n < 2) {
		return n;
	}

	if (n < FIBONACCI_CUTOFF) {
		return fibonacci(n - 1) + fibonacci(n - 2);
	}

#pragma omp task shared(a)
	a = fibonacci(n - 1);

	b = fibonacci(n - 2);

#pragma omp taskwait
	return a + b;
}

int main(void)
{
	int threads;
	int fib;

	threads = 0;

#pragma omp parallel
	{
#pragma omp single
		threads = omp_get_num_threads();
	}

	(void)printk("processors: %d, threads of the OpenMP team: %d\n", omp_get_num_procs(), threads);

	initialize();
	multiply();
	(void)printk("matrix product of size %d computed\n", MATRIX_SIZE);
	assert(is_product_correct());

#pragma omp parallel
	{
#pragma omp single
		fib = fibonacci(FIBONACCI_INDEX);
	}

	(void)printk("Fibonacci number %d is %d\n", FIBONACCI_INDEX, fib);
	assert(fib == FIBONACCI_NUMBER);

	return 0;
}
