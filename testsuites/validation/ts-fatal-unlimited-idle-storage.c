/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup TestsuitesFatalUnlimitedIdleStorage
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

#include <rtems/score/stack.h>

#include "tr-fatal-unlimited-idle-storage.h"

#include <rtems/test.h>

/**
 * @defgroup TestsuitesFatalUnlimitedIdleStorage \
 *   spec:/testsuites/fatal-unlimited-idle-storage
 *
 * @ingroup RTEMSTestSuitesValidation
 *
 * @brief This validation test suite contains a test case which triggers the
 *   fatal error of the INTERNAL_ERROR_CORE fatal source with the
 *   INTERNAL_ERROR_NO_MEMORY_FOR_IDLE_TASK_STORAGE fatal code during system
 *   initialization.
 *
 * The application configuration of the test suite defines
 * CONFIGURE_MAXIMUM_TASKS in the unlimited mode. The test suite wraps the
 * allocator of the C Program Heap, so that each allocation fails.
 *
 * @{
 */

const char rtems_test_name[] = "TestsuitesFatalUnlimitedIdleStorage";

void *__wrap__Malloc_Allocate_unbound( size_t size );

/* The C Program Heap cannot provide memory */
void *__wrap__Malloc_Allocate_unbound( size_t size )
{
  (void) size;
  return NULL;
}

#define FATAL_SYSINIT_RUN AcfgValFatalUnlimitedIdleStorage_Run

#define CONFIGURE_APPLICATION_DOES_NOT_NEED_CLOCK_DRIVER

#define CONFIGURE_MAXIMUM_TASKS rtems_resource_unlimited( 1 )

#define CONFIGURE_WORKSPACE_ALLOCATOR RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE

#define CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE \
  _Stack_Allocator_allocate_for_idle_heap

#include "ts-fatal-sysinit.h"

/** @} */
