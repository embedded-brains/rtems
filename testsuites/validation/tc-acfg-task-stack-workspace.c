/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup AcfgValTaskStackWorkspace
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
#include <rtems/score/rbheap.h>
#include <rtems/score/thread.h>
#include <rtems/score/wkspace.h>
#include <rtems/score/wkspacedata.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup AcfgValTaskStackWorkspace spec:/acfg/val/task-stack-workspace
 *
 * @ingroup TestsuitesValidationHeap1
 *
 * @brief Tests the default task stack allocator, which allocates the task
 *   stacks from the RTEMS Workspace.
 *
 * This test case performs the following actions:
 *
 * - Check the task stack allocator configuration options of the test suite.
 *
 *   - Check the default value of CONFIGURE_TASK_STACK_ALLOCATOR.
 *
 *   - Check the default value of CONFIGURE_TASK_STACK_DEALLOCATOR.
 *
 *   - Check that CONFIGURE_TASK_STACK_ALLOCATOR_AVOIDS_WORK_SPACE is not
 *     defined.
 *
 * - Create a task with the default task stack allocator.
 *
 *   - Check that the task was created.
 *
 *   - Get the begin and the end of the stack of the task. Check that the stack
 *     is in the RTEMS Workspace.
 *
 *   - Delete the task and free the zombie thread. Check that the task was
 *     deleted.
 *
 *   - Check that the deletion returned the stack of the task to the RTEMS
 *     Workspace.
 *
 * @{
 */

/**
 * @brief Check the task stack allocator configuration options of the test
 *   suite.
 */
static void AcfgValTaskStackWorkspace_Action_0( void )
{
  /* Nothing to do */

  /*
   * Check the default value of CONFIGURE_TASK_STACK_ALLOCATOR.
   */
  T_step_eq_ptr(
    0,
    rtems_configuration_get_stack_allocate_hook(),
    _Workspace_Allocate
  );

  /*
   * Check the default value of CONFIGURE_TASK_STACK_DEALLOCATOR.
   */
  T_step_eq_ptr(
    1,
    rtems_configuration_get_stack_free_hook(),
    _Workspace_Free
  );

  /*
   * Check that CONFIGURE_TASK_STACK_ALLOCATOR_AVOIDS_WORK_SPACE is not
   * defined.
   */
  T_step_false(
    2,
    rtems_configuration_get_stack_allocator_avoids_work_space()
  );
}

/**
 * @brief Create a task with the default task stack allocator.
 */
static void AcfgValTaskStackWorkspace_Action_1( void )
{
  rtems_status_code create_sc;
  rtems_status_code delete_sc;
  rtems_id          id;
  Thread_Control   *thread;
  uintptr_t         begin;
  uintptr_t         end;
  uintptr_t         free_before;
  uintptr_t         free_after;

  free_before = _Workspace_RBHeap.free_size;
  create_sc = rtems_task_create(
    rtems_build_name( 'T', 'A', 'S', 'K' ),
    1,
    RTEMS_MINIMUM_STACK_SIZE,
    RTEMS_DEFAULT_MODES,
    RTEMS_DEFAULT_ATTRIBUTES,
    &id
  );

  /*
   * Check that the task was created.
   */
  T_step_assert_rsc_success( 3, create_sc );

  /*
   * Get the begin and the end of the stack of the task. Check that the stack
   * is in the RTEMS Workspace.
   */
  thread = GetThread( id );
  T_quiet_assert_not_null( thread );
  begin = (uintptr_t) thread->Start.Initial_stack.area;
  end = begin + thread->Start.Initial_stack.size;
  T_step_ge_uptr( 4, begin, _Workspace_RBHeap.area_begin );
  T_step_le_uptr( 5, end, _Workspace_RBHeap.area_end );

  /*
   * Delete the task and free the zombie thread. Check that the task was
   * deleted.
   */
  delete_sc = rtems_task_delete( id );
  KillZombies();
  free_after = _Workspace_RBHeap.free_size;
  T_step_rsc_success( 6, delete_sc );

  /*
   * Check that the deletion returned the stack of the task to the RTEMS
   * Workspace.
   */
  T_step_eq_uptr( 7, free_after, free_before );
}

/**
 * @fn void T_case_body_AcfgValTaskStackWorkspace( void )
 */
T_TEST_CASE( AcfgValTaskStackWorkspace )
{
  T_plan( 8 );

  AcfgValTaskStackWorkspace_Action_0();
  AcfgValTaskStackWorkspace_Action_1();
}

/** @} */
