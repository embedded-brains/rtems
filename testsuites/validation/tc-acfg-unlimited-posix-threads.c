/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup AcfgValUnlimitedPosixThreads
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

#include <pthread.h>
#include <rtems.h>
#include <string.h>
#include <rtems/malloc.h>
#include <rtems/posix/keyimpl.h>
#include <rtems/posix/pthreadimpl.h>
#include <rtems/score/stack.h>
#include <rtems/score/threadimpl.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup AcfgValUnlimitedPosixThreads \
 *   spec:/acfg/val/unlimited-posix-threads
 *
 * @ingroup TestsuitesValidationUnlimited3
 *
 * @brief Tests the placement of the thread storage areas and the default value
 *   of CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS in a configuration with the
 *   class of the POSIX threads in the unlimited mode and the class of the
 *   tasks in the limited mode.
 *
 * The test suite defines CONFIGURE_MAXIMUM_POSIX_THREADS to two in the
 * unlimited mode and CONFIGURE_MAXIMUM_POSIX_KEYS to two. It defines none of
 * CONFIGURE_MAXIMUM_TASKS, CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS,
 * CONFIGURE_TASK_STACK_ALLOCATOR, CONFIGURE_IDLE_TASK_STORAGE_SIZE and
 * CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE.
 *
 * This test case performs the following actions:
 *
 * - Check the stack allocator configuration of the test suite.
 *
 *   - Check that the stack allocator allocates from the C Program Heap.
 *
 *   - Check that the stack allocator of the IDLE tasks allocates from the C
 *     Program Heap.
 *
 * - Create two POSIX threads. This uses the first allocation block of the
 *   class of the POSIX threads. Create a third POSIX thread, which extends the
 *   class of the POSIX threads. Each thread suspends itself. Count the threads
 *   with a stack in the C Program Heap.
 *
 *   - Check that the class of the POSIX threads extended.
 *
 *   - Check that the C Program Heap provides the stack of each POSIX thread.
 *
 *   - Check that the RTEMS Workspace allocated no memory.
 *
 * - Get the maximum number of POSIX key value pairs.
 *
 *   - Check that the default value of CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS
 *     enables the unlimited mode. The number of objects per allocation block
 *     is the number of keys times the sum of the numbers of objects per
 *     allocation block of the tasks and the POSIX threads.
 *
 * @{
 */

#define MAX_KEYS 2

#define MAX_TASKS 0

#define MAX_POSIX_THREADS 2

static bool IsInHeap( const Stack_Control *stack )
{
  uintptr_t begin;
  uintptr_t end;

  begin = (uintptr_t) stack->area;
  end = begin + stack->size;

  return begin >= _Malloc_Heap.area_begin && end <= _Malloc_Heap.area_end;
}

static void *Suspend( void *arg )
{
  (void) arg;
  (void) rtems_task_suspend( RTEMS_SELF );

  return NULL;
}

static uint64_t GetWorkspaceAllocatedSize( void )
{
  rtems_heap_statistics stats;
  bool                  ok;

  ok = rtems_workspace_get_statistics( &stats );
  T_quiet_true( ok );

  return stats.lifetime_allocated - stats.lifetime_freed;
}

/**
 * @brief Check the stack allocator configuration of the test suite.
 */
static void AcfgValUnlimitedPosixThreads_Action_0( void )
{
  /* Nothing to do */

  /*
   * Check that the stack allocator allocates from the C Program Heap.
   */
  T_step_eq_ptr(
    0,
    rtems_configuration_get_stack_allocate_hook(),
    _Malloc_Allocate_unbound
  );
  T_step_true(
    1,
    rtems_configuration_get_stack_allocator_avoids_work_space()
  );

  /*
   * Check that the stack allocator of the IDLE tasks allocates from the C
   * Program Heap.
   */
  T_step_eq_ptr(
    2,
    rtems_configuration_get_stack_allocate_for_idle_hook(),
    _Stack_Allocator_allocate_for_idle_heap
  );
}

/**
 * @brief Create two POSIX threads. This uses the first allocation block of the
 *   class of the POSIX threads. Create a third POSIX thread, which extends the
 *   class of the POSIX threads. Each thread suspends itself. Count the threads
 *   with a stack in the C Program Heap.
 */
static void AcfgValUnlimitedPosixThreads_Action_1( void )
{
  uint64_t           workspace_before;
  pthread_t          threads[ 3 ];
  pthread_attr_t     attr;
  struct sched_param param;
  size_t             i;
  size_t             in_heap_count;

  workspace_before = GetWorkspaceAllocatedSize();
  T_quiet_eq_u32(
    _Objects_Get_maximum_index( &_POSIX_Threads_Information.Objects ),
    2
  );
  T_quiet_eq_int( pthread_attr_init( &attr ), 0 );
  T_quiet_eq_int(
    pthread_attr_setinheritsched( &attr, PTHREAD_EXPLICIT_SCHED ),
    0
  );
  T_quiet_eq_int( pthread_attr_setschedpolicy( &attr, SCHED_FIFO ), 0 );
  memset( &param, 0, sizeof( param ) );
  param.sched_priority = 1;
  T_quiet_eq_int( pthread_attr_setschedparam( &attr, &param ), 0 );

  for ( i = 0; i < RTEMS_ARRAY_SIZE( threads ); ++i ) {
    T_quiet_eq_int( pthread_create( &threads[ i ], &attr, Suspend, NULL ), 0 );
  }

  T_quiet_eq_int( pthread_attr_destroy( &attr ), 0 );
  in_heap_count = 0;

  for ( i = 0; i < RTEMS_ARRAY_SIZE( threads ); ++i ) {
    const Thread_Control *thread;

    thread = GetThread( threads[ i ] );
    T_quiet_assert_not_null( thread );

    if ( IsInHeap( &thread->Start.Initial_stack ) ) {
      ++in_heap_count;
    }
  }

  /*
   * Check that the class of the POSIX threads extended.
   */
  T_step_eq_u32(
    3,
    _Objects_Get_maximum_index( &_POSIX_Threads_Information.Objects ),
    4
  );

  /*
   * Check that the C Program Heap provides the stack of each POSIX thread.
   */
  T_step_eq_sz( 4, in_heap_count, 3 );

  /*
   * Check that the RTEMS Workspace allocated no memory.
   */
  T_step_eq_u64( 5, GetWorkspaceAllocatedSize(), workspace_before );
}

/**
 * @brief Get the maximum number of POSIX key value pairs.
 */
static void AcfgValUnlimitedPosixThreads_Action_2( void )
{
  uint32_t maximum;

  maximum = _POSIX_Keys_Key_value_pair_maximum;

  /*
   * Check that the default value of CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS
   * enables the unlimited mode. The number of objects per allocation block is
   * the number of keys times the sum of the numbers of objects per allocation
   * block of the tasks and the POSIX threads.
   */
  T_step_eq_u32(
    6,
    maximum,
    rtems_resource_unlimited( MAX_KEYS * ( MAX_TASKS + MAX_POSIX_THREADS ) )
  );
}

/**
 * @fn void T_case_body_AcfgValUnlimitedPosixThreads( void )
 */
T_TEST_CASE( AcfgValUnlimitedPosixThreads )
{
  T_plan( 7 );

  AcfgValUnlimitedPosixThreads_Action_0();
  AcfgValUnlimitedPosixThreads_Action_1();
  AcfgValUnlimitedPosixThreads_Action_2();
}

/** @} */
