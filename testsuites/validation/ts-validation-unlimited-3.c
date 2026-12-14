/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup TestsuitesValidationUnlimited3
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

#include "ts-acfg.h"
#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup TestsuitesValidationUnlimited3 \
 *   spec:/testsuites/validation-unlimited-3
 *
 * @ingroup RTEMSTestSuitesValidation
 *
 * @brief This validation test suite contains the test cases which need the
 *   class of the POSIX threads in the unlimited mode, the class of the tasks
 *   in the limited mode, and the default stack allocators.
 *
 * The application configuration of the test suite defines
 * CONFIGURE_MAXIMUM_POSIX_THREADS in the unlimited mode. It does not define
 * CONFIGURE_MAXIMUM_TASKS, so the class of the tasks has no object. It defines
 * no stack allocator and no IDLE task storage size. The test suite runs in the
 * IDLE task body of processor 0.
 *
 * @{
 */

const char rtems_test_name[] = "TestsuitesValidationUnlimited3";

#define CONFIGURE_MAXIMUM_PROCESSORS 4

#define CONFIGURE_IDLE_TASK_INITIALIZES_APPLICATION

/* The IDLE task of processor 0 runs the test suite */
void *IdleBody( uintptr_t ignored )
{
  (void) ignored;

  if ( rtems_scheduler_get_processor() == 0 ) {
    RunTestSuite();
  }

  while ( true ) {
    /* Wait */
  }
}

#define CONFIGURE_IDLE_TASK_BODY IdleBody

#define CONFIGURE_MAXIMUM_POSIX_THREADS rtems_resource_unlimited( 2 )

#define CONFIGURE_MAXIMUM_POSIX_KEYS 2

#define CONFIGURE_WORKSPACE_ALLOCATOR RTEMS_WORKSPACE_ALLOCATOR_RED_BLACK_TREE

#define CONFIGURE_INIT

#include <rtems/confdefs.h>

/** @} */
