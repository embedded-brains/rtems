/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup AcfgValUnlimitedThreads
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

#include <rtems.h>
#include <rtems/malloc.h>
#include <rtems/posix/keyimpl.h>
#include <rtems/rtems/tasksdata.h>
#include <rtems/score/rbheap.h>
#include <rtems/score/stack.h>
#include <rtems/score/threadimpl.h>
#include <rtems/score/tls.h>
#include <rtems/score/wkspace.h>
#include <rtems/score/wkspacedata.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup AcfgValUnlimitedThreads spec:/acfg/val/unlimited-threads
 *
 * @ingroup TestsuitesValidationUnlimited2
 *
 * @brief Tests the placement of the thread storage areas and the default value
 *   of CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS in a configuration with the
 *   class of the tasks in the unlimited mode.
 *
 * The test suite defines CONFIGURE_MAXIMUM_TASKS to two in the unlimited mode
 * and CONFIGURE_MAXIMUM_POSIX_KEYS to two. It defines none of
 * CONFIGURE_MAXIMUM_POSIX_THREADS, CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS,
 * CONFIGURE_MAXIMUM_THREAD_LOCAL_STORAGE_SIZE, CONFIGURE_TASK_STACK_ALLOCATOR,
 * CONFIGURE_IDLE_TASK_STORAGE_SIZE and
 * CONFIGURE_TASK_STACK_ALLOCATOR_FOR_IDLE. The test case defines a TLS object
 * which is larger than a reserved area of the RTEMS Workspace.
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
 * - Get the TLS allocation size.
 *
 *   - Check that the TLS allocation size exceeds the size of a reserved area
 *     of the RTEMS Workspace. The system initialization did not terminate with
 *     a fatal error.
 *
 * - Count the IDLE tasks and those of them with a task storage area in the C
 *   Program Heap.
 *
 *   - Check that each processor has an IDLE task.
 *
 *   - Check that the C Program Heap provides the task storage area of each
 *     IDLE task.
 *
 * - Create two tasks. This uses the first allocation block of the class of the
 *   tasks. Delete the first task. Create two more tasks. The last one extends
 *   the class of the tasks. Count the tasks with a stack in the C Program
 *   Heap.
 *
 *   - Check that the class of the tasks extended.
 *
 *   - Check that the C Program Heap provides the stack of each task.
 *
 *   - Check that the RTEMS Workspace allocated no memory. Delete the tasks.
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

#define MAX_TASKS 2

#define MAX_POSIX_THREADS 0

static _Thread_local volatile char
  large_tls_object[ 2 * THREAD_DEFAULT_MAXIMUM_TLS_SIZE ];

static bool IsInHeap( const Stack_Control *stack )
{
  uintptr_t begin;
  uintptr_t end;

  begin = (uintptr_t) stack->area;
  end = begin + stack->size;

  return begin >= _Malloc_Heap.area_begin && end <= _Malloc_Heap.area_end;
}

static rtems_id CreateQuietly( uint32_t index )
{
  rtems_status_code sc;
  rtems_id          id;

  sc = rtems_task_create(
    rtems_build_name( 'T', 'A', 'S', (char) ( '0' + index ) ),
    1,
    RTEMS_MINIMUM_STACK_SIZE,
    RTEMS_DEFAULT_MODES,
    RTEMS_DEFAULT_ATTRIBUTES,
    &id
  );
  T_quiet_rsc_success( sc );

  return id;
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
static void AcfgValUnlimitedThreads_Action_0( void )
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
 * @brief Get the TLS allocation size.
 */
static void AcfgValUnlimitedThreads_Action_1( void )
{
  size_t tls_size;

  large_tls_object[ 0 ] = 1;
  tls_size = _TLS_Get_allocation_size();

  /*
   * Check that the TLS allocation size exceeds the size of a reserved area of
   * the RTEMS Workspace. The system initialization did not terminate with a
   * fatal error.
   */
  T_step_gt_sz( 3, tls_size, THREAD_DEFAULT_MAXIMUM_TLS_SIZE );
}

/**
 * @brief Count the IDLE tasks and those of them with a task storage area in
 *   the C Program Heap.
 */
static void AcfgValUnlimitedThreads_Action_2( void )
{
  const Objects_Information *info;
  Objects_Maximum            index;
  Objects_Maximum            maximum;
  uint32_t                   idle_count;
  uint32_t                   in_heap_count;

  info = &_Thread_Information.Objects;
  maximum = _Objects_Get_maximum_index( info );
  idle_count = 0;
  in_heap_count = 0;

  for ( index = 0; index < maximum; ++index ) {
    const Thread_Control *thread;

    thread = (const Thread_Control *) info->local_table[ index ];

    if ( thread != NULL && thread->is_idle ) {
      ++idle_count;

      if ( IsInHeap( &thread->Start.Initial_stack ) ) {
        ++in_heap_count;
      }
    }
  }

  /*
   * Check that each processor has an IDLE task.
   */
  T_step_eq_u32( 4, idle_count, rtems_scheduler_get_processor_maximum() );

  /*
   * Check that the C Program Heap provides the task storage area of each IDLE
   * task.
   */
  T_step_eq_u32( 5, in_heap_count, idle_count );
}

/**
 * @brief Create two tasks. This uses the first allocation block of the class
 *   of the tasks. Delete the first task. Create two more tasks. The last one
 *   extends the class of the tasks. Count the tasks with a stack in the C
 *   Program Heap.
 */
static void AcfgValUnlimitedThreads_Action_3( void )
{
  uint64_t workspace_before;
  rtems_id ids[ 4 ];
  size_t   i;
  size_t   in_heap_count;

  workspace_before = GetWorkspaceAllocatedSize();
  T_quiet_eq_u32(
    _Objects_Get_maximum_index( &_RTEMS_tasks_Information.Objects ),
    2
  );
  ids[ 0 ] = CreateQuietly( 0 );
  ids[ 1 ] = CreateQuietly( 1 );
  T_quiet_rsc_success( rtems_task_delete( ids[ 0 ] ) );
  KillZombies();
  ids[ 2 ] = CreateQuietly( 2 );
  ids[ 3 ] = CreateQuietly( 3 );
  in_heap_count = 0;

  for ( i = 1; i < RTEMS_ARRAY_SIZE( ids ); ++i ) {
    const Thread_Control *thread;

    thread = GetThread( ids[ i ] );
    T_quiet_assert_not_null( thread );

    if ( IsInHeap( &thread->Start.Initial_stack ) ) {
      ++in_heap_count;
    }
  }

  /*
   * Check that the class of the tasks extended.
   */
  T_step_eq_u32(
    6,
    _Objects_Get_maximum_index( &_RTEMS_tasks_Information.Objects ),
    4
  );

  /*
   * Check that the C Program Heap provides the stack of each task.
   */
  T_step_eq_sz( 7, in_heap_count, 3 );

  /*
   * Check that the RTEMS Workspace allocated no memory. Delete the tasks.
   */
  T_step_eq_u64( 8, GetWorkspaceAllocatedSize(), workspace_before );

  for ( i = 1; i < RTEMS_ARRAY_SIZE( ids ); ++i ) {
    T_quiet_rsc_success( rtems_task_delete( ids[ i ] ) );
  }

  KillZombies();
}

/**
 * @brief Get the maximum number of POSIX key value pairs.
 */
static void AcfgValUnlimitedThreads_Action_4( void )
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
    9,
    maximum,
    rtems_resource_unlimited( MAX_KEYS * ( MAX_TASKS + MAX_POSIX_THREADS ) )
  );
}

/**
 * @fn void T_case_body_AcfgValUnlimitedThreads( void )
 */
T_TEST_CASE( AcfgValUnlimitedThreads )
{
  T_plan( 10 );

  AcfgValUnlimitedThreads_Action_0();
  AcfgValUnlimitedThreads_Action_1();
  AcfgValUnlimitedThreads_Action_2();
  AcfgValUnlimitedThreads_Action_3();
  AcfgValUnlimitedThreads_Action_4();
}

/** @} */
