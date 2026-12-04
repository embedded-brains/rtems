/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup ScoreThreadReqInitialize
 */

/*
 * Copyright (C) 2020, 2026 embedded brains GmbH & Co. KG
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

#include <rtems/rtems/tasksimpl.h>
#include <rtems/score/threadimpl.h>

#include "tr-thread-initialize.h"
#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup ScoreThreadReqInitialize spec:/score/thread/req/initialize
 *
 * @ingroup TestsuitesValidation1
 * @ingroup TestsuitesValidationNoClock0
 * @ingroup TestsuitesValidationOneCpu0
 * @ingroup TestsuitesValidationOneCpu1
 *
 * @brief Tests the action requirement.
 *
 * @{
 */

typedef struct {
  uint32_t Skip : 1;
  uint32_t Pre_CPUs_NA : 1;
  uint32_t Pre_FloatingPoint_NA : 1;
  uint32_t Pre_Preempt_NA : 1;
  uint32_t Pre_IntLvl_NA : 1;
  uint32_t Pre_CreateExt_NA : 1;
  uint32_t Post_Status : 2;
  uint32_t Post_Priority : 1;
  uint32_t Post_HomeScheduler : 1;
  uint32_t Post_FloatingPoint : 2;
  uint32_t Post_Preempt : 2;
  uint32_t Post_IntLvl : 2;
  uint32_t Post_TLS : 1;
  uint32_t Post_Stack : 2;
  uint32_t Post_CreateNew : 2;
  uint32_t Post_DeleteNew : 2;
} ScoreThreadReqInitialize_Entry;

/**
 * @brief Test context for spec:/score/thread/req/initialize test case.
 */
typedef struct {
  /**
   * @brief This member contains the status of the directive call.
   */
  Status_Control status;

  /**
   * @brief This member is true, while the user extensions count the calls.
   */
  bool active;

  /**
   * @brief This member specifies the return value of the first thread create
   *   user extension.
   */
  bool create_extension_status;

  /**
   * @brief This member references the thread which the thread create user
   *   extension saw.
   */
  rtems_tcb *created;

  /**
   * @brief This member counts the thread create user extension calls.
   */
  uint32_t create_extension_calls;

  /**
   * @brief This member counts the thread delete user extension calls.
   */
  uint32_t delete_extension_calls;

  /**
   * @brief This member contains the count of free stack areas before the
   *   directive call.
   */
  size_t free_stacks_before;

  /**
   * @brief This member contains the count of free stack areas after the
   *   directive call.
   */
  size_t free_stacks_after;

  /**
   * @brief This member contains the priority of the thread to create.
   */
  Priority_Control priority;

  /**
   * @brief This member contains the identifiers of the extension sets.
   */
  rtems_id extension_ids[ 2 ];

  /**
   * @brief This member contains a copy of the corresponding
   *   ScoreThreadReqInitialize_Run() parameter.
   */
  ThreadCreateContext *tc_ctx;

  struct {
    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 5 ];

    /**
     * @brief If this member is true, then the test action loop is executed.
     */
    bool in_action_loop;

    /**
     * @brief This member contains the next transition map index.
     */
    size_t index;

    /**
     * @brief This member contains the current transition map entry.
     */
    ScoreThreadReqInitialize_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} ScoreThreadReqInitialize_Context;

static ScoreThreadReqInitialize_Context ScoreThreadReqInitialize_Instance;

static const char *const ScoreThreadReqInitialize_PreDesc_CPUs[] =
  { "One", "More", "NA" };

static const char *const ScoreThreadReqInitialize_PreDesc_FloatingPoint[] =
  { "Yes", "No", "NA" };

static const char *const ScoreThreadReqInitialize_PreDesc_Preempt[] =
  { "Yes", "No", "NA" };

static const char *const ScoreThreadReqInitialize_PreDesc_IntLvl[] =
  { "Zero", "Positive", "NA" };

static const char *const ScoreThreadReqInitialize_PreDesc_CreateExt[] =
  { "Ok", "Error", "NA" };

static const char *const *const ScoreThreadReqInitialize_PreDesc[] = {
  ScoreThreadReqInitialize_PreDesc_CPUs,
  ScoreThreadReqInitialize_PreDesc_FloatingPoint,
  ScoreThreadReqInitialize_PreDesc_Preempt,
  ScoreThreadReqInitialize_PreDesc_IntLvl,
  ScoreThreadReqInitialize_PreDesc_CreateExt,
  NULL
};

typedef ScoreThreadReqInitialize_Context Context;

static bool ThreadCreate( rtems_tcb *executing, rtems_tcb *created )
{
  Context *ctx;

  (void) executing;
  (void) created;

  ctx = &ScoreThreadReqInitialize_Instance;

  if ( !ctx->active ) {
    return true;
  }

  ctx->created = created;
  ++ctx->create_extension_calls;
  return ctx->create_extension_status;
}

static bool SecondThreadCreate( rtems_tcb *executing, rtems_tcb *created )
{
  Context *ctx;

  (void) executing;
  (void) created;

  ctx = &ScoreThreadReqInitialize_Instance;

  if ( ctx->active ) {
    ++ctx->create_extension_calls;
  }

  return true;
}

static void ThreadDelete( rtems_tcb *executing, rtems_tcb *deleted )
{
  Context *ctx;

  (void) executing;

  ctx = &ScoreThreadReqInitialize_Instance;

  if ( ctx->active && ( ctx->created == NULL || deleted == ctx->created ) ) {
    ++ctx->delete_extension_calls;
  }
}

static const rtems_extensions_table extensions[] = {
  { .thread_create = ThreadCreate, .thread_delete = ThreadDelete },
  { .thread_create = SecondThreadCreate, .thread_delete = ThreadDelete }
};

static void ScoreThreadReqInitialize_Pre_CPUs_Prepare(
  ScoreThreadReqInitialize_Context *ctx,
  ScoreThreadReqInitialize_Pre_CPUs state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Pre_CPUs_One: {
      /*
       * Where the system does not need inter-processor interrupts, where the
       * scheduler does support the no-preempt mode.
       */
      if ( rtems_scheduler_get_processor_maximum() != 1 ) {
        ctx->Map.skip = true;
      }
      break;
    }

    case ScoreThreadReqInitialize_Pre_CPUs_More: {
      /*
       * Where the system needs inter-processor interrupts, where the scheduler
       * does not support the no-preempt mode.
       */
      if ( rtems_scheduler_get_processor_maximum() == 1 ) {
        ctx->Map.skip = true;
      }
      break;
    }

    case ScoreThreadReqInitialize_Pre_CPUs_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Pre_FloatingPoint_Prepare(
  ScoreThreadReqInitialize_Context          *ctx,
  ScoreThreadReqInitialize_Pre_FloatingPoint state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Pre_FloatingPoint_Yes: {
      /*
       * While the thread is configured to have a floating-point context.
       */
      ctx->tc_ctx->request.floating_point = true;
      break;
    }

    case ScoreThreadReqInitialize_Pre_FloatingPoint_No: {
      /*
       * While the thread is configured to have no floating-point context.
       */
      if ( !ctx->tc_ctx->can_disable_floating_point ) {
        ctx->Map.skip = true;
      }

      ctx->tc_ctx->request.floating_point = false;
      break;
    }

    case ScoreThreadReqInitialize_Pre_FloatingPoint_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Pre_Preempt_Prepare(
  ScoreThreadReqInitialize_Context    *ctx,
  ScoreThreadReqInitialize_Pre_Preempt state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Pre_Preempt_Yes: {
      /*
       * While the thread is configured to be preemptible.
       */
      ctx->tc_ctx->request.preemptible = true;
      break;
    }

    case ScoreThreadReqInitialize_Pre_Preempt_No: {
      /*
       * While the thread is configured to be not preemptible.
       */
      if ( !ctx->tc_ctx->can_disable_preemption ) {
        ctx->Map.skip = true;
      }

      ctx->tc_ctx->request.preemptible = false;
      break;
    }

    case ScoreThreadReqInitialize_Pre_Preempt_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Pre_IntLvl_Prepare(
  ScoreThreadReqInitialize_Context   *ctx,
  ScoreThreadReqInitialize_Pre_IntLvl state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Pre_IntLvl_Zero: {
      /*
       * While the thread is configured to start with an interrupt level of
       * zero.
       */
      ctx->tc_ctx->request.interrupts_disabled = false;
      break;
    }

    case ScoreThreadReqInitialize_Pre_IntLvl_Positive: {
      /*
       * While the thread is configured to start with a positive interrupt
       * level.
       */
      if ( !ctx->tc_ctx->can_disable_interrupts ) {
        ctx->Map.skip = true;
      }

      ctx->tc_ctx->request.interrupts_disabled = true;
      break;
    }

    case ScoreThreadReqInitialize_Pre_IntLvl_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Pre_CreateExt_Prepare(
  ScoreThreadReqInitialize_Context      *ctx,
  ScoreThreadReqInitialize_Pre_CreateExt state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Pre_CreateExt_Ok: {
      /*
       * While no thread create user extension returns false for the thread.
       */
      ctx->create_extension_status = true;
      break;
    }

    case ScoreThreadReqInitialize_Pre_CreateExt_Error: {
      /*
       * While a thread create user extension returns false for the thread.
       */
      ctx->create_extension_status = false;
      break;
    }

    case ScoreThreadReqInitialize_Pre_CreateExt_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_Status_Check(
  ScoreThreadReqInitialize_Context    *ctx,
  ScoreThreadReqInitialize_Post_Status state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_Status_Ok: {
      /*
       * The return status of the directive call shall be derived from
       * STATUS_SUCCESSFUL.
       */
      T_eq_int(
        ctx->status,
        ( *ctx->tc_ctx->convert_status )( STATUS_SUCCESSFUL )
      );
      break;
    }

    case ScoreThreadReqInitialize_Post_Status_Unsat: {
      /*
       * The return status of the directive call shall be derived from
       * STATUS_UNSATISFIED.
       */
      T_eq_int(
        ctx->status,
        ( *ctx->tc_ctx->convert_status )( STATUS_UNSATISFIED )
      );
      break;
    }

    case ScoreThreadReqInitialize_Post_Status_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_Priority_Check(
  ScoreThreadReqInitialize_Context      *ctx,
  ScoreThreadReqInitialize_Post_Priority state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_Priority_Request: {
      /*
       * The priority of the initialized thread shall be the priority specified
       * by the directive call.
       */
      T_eq_u64(
        ctx->tc_ctx->observation.priority,
        ctx->tc_ctx->request.priority
      );
      break;
    }

    case ScoreThreadReqInitialize_Post_Priority_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_HomeScheduler_Check(
  ScoreThreadReqInitialize_Context           *ctx,
  ScoreThreadReqInitialize_Post_HomeScheduler state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_HomeScheduler_Caller: {
      /*
       * The home scheduler of the initialized thread shall be the home
       * scheduler of the calling thread.
       */
      T_eq_ptr(
        ctx->tc_ctx->observation.home_scheduler,
        _Thread_Scheduler_get_home( _Thread_Get_executing() )
      );
      break;
    }

    case ScoreThreadReqInitialize_Post_HomeScheduler_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_FloatingPoint_Check(
  ScoreThreadReqInitialize_Post_FloatingPoint state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_FloatingPoint_Yes: {
      /*
       * Where threads have a dedicated floating-point context, the initialized
       * thread shall be able to use the floating-point unit.
       */
      /* Validated by ThreadCreateBody() */
      break;
    }

    case ScoreThreadReqInitialize_Post_FloatingPoint_No: {
      /*
       * Where threads have a dedicated floating-point context, the initialized
       * thread shall not be able to use the floating-point unit.
       */
      /* Validated by ThreadCreateBody() */
      break;
    }

    case ScoreThreadReqInitialize_Post_FloatingPoint_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_Preempt_Check(
  ScoreThreadReqInitialize_Context     *ctx,
  ScoreThreadReqInitialize_Post_Preempt state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_Preempt_Yes: {
      /*
       * The initialized thread shall be preemptible.
       */
      T_true( ctx->tc_ctx->observation.preemptible );
      break;
    }

    case ScoreThreadReqInitialize_Post_Preempt_No: {
      /*
       * The initialized thread shall not be preemptible.
       */
      T_false( ctx->tc_ctx->observation.preemptible );
      break;
    }

    case ScoreThreadReqInitialize_Post_Preempt_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_IntLvl_Check(
  ScoreThreadReqInitialize_Context    *ctx,
  ScoreThreadReqInitialize_Post_IntLvl state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_IntLvl_Zero: {
      /*
       * The initialized thread shall start with an interrupt level of zero.
       */
      T_eq_u32( ctx->tc_ctx->observation.isr_level, 0 );
      break;
    }

    case ScoreThreadReqInitialize_Post_IntLvl_Positive: {
      /*
       * The initialized thread shall start with a positive interrupt level.
       */
      T_ne_u32( ctx->tc_ctx->observation.isr_level, 0 );
      break;
    }

    case ScoreThreadReqInitialize_Post_IntLvl_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_TLS_Check(
  ScoreThreadReqInitialize_Context *ctx,
  ScoreThreadReqInitialize_Post_TLS state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_TLS_Initialized: {
      /*
       * The TLS objects of the initialized thread shall have their initial
       * values.
       */
      T_eq_int(
        ctx->tc_ctx->observation.tls_data,
        ThreadCreateExpectedTLSData()
      );
      T_eq_int( ctx->tc_ctx->observation.tls_bss, 0 );
      break;
    }

    case ScoreThreadReqInitialize_Post_TLS_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_Stack_Check(
  ScoreThreadReqInitialize_Context   *ctx,
  ScoreThreadReqInitialize_Post_Stack state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_Stack_Used: {
      /*
       * The initialized thread shall use the stack area which the directive
       * call provided.
       */
      T_eq_sz( ctx->free_stacks_after + 1, ctx->free_stacks_before );
      break;
    }

    case ScoreThreadReqInitialize_Post_Stack_Freed: {
      /*
       * The stack area which the directive call provided shall be freed by the
       * stack free handler of the directive.
       */
      T_eq_sz( ctx->free_stacks_after, ctx->free_stacks_before );
      break;
    }

    case ScoreThreadReqInitialize_Post_Stack_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_CreateNew_Check(
  ScoreThreadReqInitialize_Context       *ctx,
  ScoreThreadReqInitialize_Post_CreateNew state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_CreateNew_All: {
      /*
       * The thread create user extensions shall be invoked for the thread.
       */
      T_eq_u32( ctx->create_extension_calls, 2 );
      break;
    }

    case ScoreThreadReqInitialize_Post_CreateNew_UpToFailing: {
      /*
       * The thread create user extensions shall be invoked for the thread up
       * to the extension which returned false.
       */
      T_eq_u32( ctx->create_extension_calls, 1 );
      break;
    }

    case ScoreThreadReqInitialize_Post_CreateNew_Nop: {
      /*
       * The thread create user extensions shall not be invoked for the thread.
       */
      T_eq_u32( ctx->create_extension_calls, 0 );
      break;
    }

    case ScoreThreadReqInitialize_Post_CreateNew_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Post_DeleteNew_Check(
  ScoreThreadReqInitialize_Context       *ctx,
  ScoreThreadReqInitialize_Post_DeleteNew state
)
{
  switch ( state ) {
    case ScoreThreadReqInitialize_Post_DeleteNew_All: {
      /*
       * The thread delete user extensions shall be invoked for the thread.
       */
      T_eq_u32( ctx->delete_extension_calls, 2 );
      break;
    }

    case ScoreThreadReqInitialize_Post_DeleteNew_Nop: {
      /*
       * The thread delete user extensions shall not be invoked for the thread.
       */
      T_eq_u32( ctx->delete_extension_calls, 0 );
      break;
    }

    case ScoreThreadReqInitialize_Post_DeleteNew_NA:
      break;
  }
}

static void ScoreThreadReqInitialize_Setup(
  ScoreThreadReqInitialize_Context *ctx
)
{
  rtems_status_code sc;
  bool              valid;

  ctx->priority = _RTEMS_Priority_To_core(
    _Thread_Scheduler_get_home( _Thread_Get_executing() ),
    PRIO_HIGH,
    &valid
  );
  T_true( valid );

  sc = rtems_extension_create(
    rtems_build_name( 'T', 'C', 'R', '1' ),
    &extensions[ 0 ],
    &ctx->extension_ids[ 0 ]
  );
  T_rsc_success( sc );

  sc = rtems_extension_create(
    rtems_build_name( 'T', 'C', 'R', '2' ),
    &extensions[ 1 ],
    &ctx->extension_ids[ 1 ]
  );
  T_rsc_success( sc );
}

static void ScoreThreadReqInitialize_Setup_Wrap( void *arg )
{
  ScoreThreadReqInitialize_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  ScoreThreadReqInitialize_Setup( ctx );
}

static void ScoreThreadReqInitialize_Teardown(
  ScoreThreadReqInitialize_Context *ctx
)
{
  rtems_status_code sc;

  sc = rtems_extension_delete( ctx->extension_ids[ 0 ] );
  T_rsc_success( sc );

  sc = rtems_extension_delete( ctx->extension_ids[ 1 ] );
  T_rsc_success( sc );
}

static void ScoreThreadReqInitialize_Teardown_Wrap( void *arg )
{
  ScoreThreadReqInitialize_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  ScoreThreadReqInitialize_Teardown( ctx );
}

static void ScoreThreadReqInitialize_Prepare(
  ScoreThreadReqInitialize_Context *ctx
)
{
  KillZombies();
  ctx->status = STATUS_UNSATISFIED;
  ThreadCreateReset( ctx->tc_ctx );
  ctx->tc_ctx->request.priority = ctx->priority;
  ctx->active = true;
}

static void ScoreThreadReqInitialize_Action(
  ScoreThreadReqInitialize_Context *ctx
)
{
  ctx->created = NULL;
  ctx->create_extension_calls = 0;
  ctx->delete_extension_calls = 0;
  ctx->free_stacks_before = ( *ctx->tc_ctx->get_free_stacks )( ctx->tc_ctx );
  ctx->status = ( *ctx->tc_ctx->create )( ctx->tc_ctx );
  ctx->free_stacks_after = ( *ctx->tc_ctx->get_free_stacks )( ctx->tc_ctx );
  ctx->active = false;

  if ( ctx->status == ( *ctx->tc_ctx->convert_status )( STATUS_SUCCESSFUL ) ) {
    ThreadCreateWait( ctx->tc_ctx );
  }
}

static void ScoreThreadReqInitialize_Cleanup(
  ScoreThreadReqInitialize_Context *ctx
)
{
  if ( ctx->status == ( *ctx->tc_ctx->convert_status )( STATUS_SUCCESSFUL ) ) {
    ( *ctx->tc_ctx->destroy )( ctx->tc_ctx );
  }
}

/* clang-format off */

static const ScoreThreadReqInitialize_Entry
ScoreThreadReqInitialize_Entries[] = {
#if defined(RTEMS_SMP)
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_Nop,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#else
  { 1, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_NA,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_NA,
    ScoreThreadReqInitialize_Post_CreateNew_NA,
    ScoreThreadReqInitialize_Post_DeleteNew_NA },
#endif
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_UpToFailing,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#if CPU_ENABLE_ROBUST_THREAD_DISPATCH == TRUE
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_Nop,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#else
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_UpToFailing,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#endif
#if defined(RTEMS_SMP)
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_UpToFailing,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#else
  { 1, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_NA,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_NA,
    ScoreThreadReqInitialize_Post_CreateNew_NA,
    ScoreThreadReqInitialize_Post_DeleteNew_NA },
#endif
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_Yes,
    ScoreThreadReqInitialize_Post_Preempt_Yes,
    ScoreThreadReqInitialize_Post_IntLvl_Zero,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#if CPU_ENABLE_ROBUST_THREAD_DISPATCH == TRUE
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_Nop,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#else
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_Yes,
    ScoreThreadReqInitialize_Post_Preempt_Yes,
    ScoreThreadReqInitialize_Post_IntLvl_Positive,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#endif
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_Yes,
    ScoreThreadReqInitialize_Post_Preempt_No,
    ScoreThreadReqInitialize_Post_IntLvl_Zero,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#if CPU_ENABLE_ROBUST_THREAD_DISPATCH == TRUE
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_Nop,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#else
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_Yes,
    ScoreThreadReqInitialize_Post_Preempt_No,
    ScoreThreadReqInitialize_Post_IntLvl_Positive,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#endif
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_No,
    ScoreThreadReqInitialize_Post_Preempt_Yes,
    ScoreThreadReqInitialize_Post_IntLvl_Zero,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#if CPU_ENABLE_ROBUST_THREAD_DISPATCH == TRUE
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_Nop,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#else
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_No,
    ScoreThreadReqInitialize_Post_Preempt_Yes,
    ScoreThreadReqInitialize_Post_IntLvl_Positive,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#endif
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_No,
    ScoreThreadReqInitialize_Post_Preempt_No,
    ScoreThreadReqInitialize_Post_IntLvl_Zero,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#if CPU_ENABLE_ROBUST_THREAD_DISPATCH == TRUE
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Unsat,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_Freed,
    ScoreThreadReqInitialize_Post_CreateNew_Nop,
    ScoreThreadReqInitialize_Post_DeleteNew_All },
#else
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_No,
    ScoreThreadReqInitialize_Post_Preempt_No,
    ScoreThreadReqInitialize_Post_IntLvl_Positive,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#endif
#if defined(RTEMS_SMP)
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_Yes,
    ScoreThreadReqInitialize_Post_Preempt_Yes,
    ScoreThreadReqInitialize_Post_IntLvl_Zero,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop },
#else
  { 1, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_NA,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_NA,
    ScoreThreadReqInitialize_Post_CreateNew_NA,
    ScoreThreadReqInitialize_Post_DeleteNew_NA },
#endif
#if defined(RTEMS_SMP)
  { 0, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_Ok,
    ScoreThreadReqInitialize_Post_Priority_Request,
    ScoreThreadReqInitialize_Post_HomeScheduler_Caller,
    ScoreThreadReqInitialize_Post_FloatingPoint_No,
    ScoreThreadReqInitialize_Post_Preempt_Yes,
    ScoreThreadReqInitialize_Post_IntLvl_Zero,
    ScoreThreadReqInitialize_Post_TLS_Initialized,
    ScoreThreadReqInitialize_Post_Stack_Used,
    ScoreThreadReqInitialize_Post_CreateNew_All,
    ScoreThreadReqInitialize_Post_DeleteNew_Nop }
#else
  { 1, 0, 0, 0, 0, 0, ScoreThreadReqInitialize_Post_Status_NA,
    ScoreThreadReqInitialize_Post_Priority_NA,
    ScoreThreadReqInitialize_Post_HomeScheduler_NA,
    ScoreThreadReqInitialize_Post_FloatingPoint_NA,
    ScoreThreadReqInitialize_Post_Preempt_NA,
    ScoreThreadReqInitialize_Post_IntLvl_NA,
    ScoreThreadReqInitialize_Post_TLS_NA,
    ScoreThreadReqInitialize_Post_Stack_NA,
    ScoreThreadReqInitialize_Post_CreateNew_NA,
    ScoreThreadReqInitialize_Post_DeleteNew_NA }
#endif
};

static const uint8_t
ScoreThreadReqInitialize_Map[] = {
  4, 1, 5, 2, 6, 1, 7, 2, 8, 1, 9, 2, 10, 1, 11, 2, 12, 3, 0, 0, 0, 0, 0, 0,
  13, 3, 0, 0, 0, 0, 0, 0
};

/* clang-format on */

static size_t ScoreThreadReqInitialize_Scope( void *arg, char *buf, size_t n )
{
  ScoreThreadReqInitialize_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope(
      ScoreThreadReqInitialize_PreDesc,
      buf,
      n,
      ctx->Map.pcs
    );
  }

  return 0;
}

static T_fixture ScoreThreadReqInitialize_Fixture = {
  .setup = ScoreThreadReqInitialize_Setup_Wrap,
  .stop = NULL,
  .teardown = ScoreThreadReqInitialize_Teardown_Wrap,
  .scope = ScoreThreadReqInitialize_Scope,
  .initial_context = &ScoreThreadReqInitialize_Instance
};

static const uint8_t ScoreThreadReqInitialize_Weights[] = { 16, 8, 4, 2, 1 };

static void ScoreThreadReqInitialize_Skip(
  ScoreThreadReqInitialize_Context *ctx,
  size_t                            index
)
{
  switch ( index + 1 ) {
    case 1:
      ctx->Map.pcs[ 1 ] = ScoreThreadReqInitialize_Pre_FloatingPoint_NA - 1;
      /* Fall through */
    case 2:
      ctx->Map.pcs[ 2 ] = ScoreThreadReqInitialize_Pre_Preempt_NA - 1;
      /* Fall through */
    case 3:
      ctx->Map.pcs[ 3 ] = ScoreThreadReqInitialize_Pre_IntLvl_NA - 1;
      /* Fall through */
    case 4:
      ctx->Map.pcs[ 4 ] = ScoreThreadReqInitialize_Pre_CreateExt_NA - 1;
      break;
  }
}

static inline ScoreThreadReqInitialize_Entry ScoreThreadReqInitialize_PopEntry(
  ScoreThreadReqInitialize_Context *ctx
)
{
  size_t index;

  if ( ctx->Map.skip ) {
    size_t i;

    ctx->Map.skip = false;
    index = 0;

    for ( i = 0; i < 5; ++i ) {
      index += ScoreThreadReqInitialize_Weights[ i ] * ctx->Map.pcs[ i ];
    }
  } else {
    index = ctx->Map.index;
  }

  ctx->Map.index = index + 1;

  return ScoreThreadReqInitialize_Entries
    [ ScoreThreadReqInitialize_Map[ index ] ];
}

static void ScoreThreadReqInitialize_TestVariant(
  ScoreThreadReqInitialize_Context *ctx
)
{
  ScoreThreadReqInitialize_Pre_CPUs_Prepare( ctx, ctx->Map.pcs[ 0 ] );

  if ( ctx->Map.skip ) {
    ScoreThreadReqInitialize_Skip( ctx, 0 );
    return;
  }

  ScoreThreadReqInitialize_Pre_FloatingPoint_Prepare( ctx, ctx->Map.pcs[ 1 ] );

  if ( ctx->Map.skip ) {
    ScoreThreadReqInitialize_Skip( ctx, 1 );
    return;
  }

  ScoreThreadReqInitialize_Pre_Preempt_Prepare( ctx, ctx->Map.pcs[ 2 ] );

  if ( ctx->Map.skip ) {
    ScoreThreadReqInitialize_Skip( ctx, 2 );
    return;
  }

  ScoreThreadReqInitialize_Pre_IntLvl_Prepare( ctx, ctx->Map.pcs[ 3 ] );

  if ( ctx->Map.skip ) {
    ScoreThreadReqInitialize_Skip( ctx, 3 );
    return;
  }

  ScoreThreadReqInitialize_Pre_CreateExt_Prepare( ctx, ctx->Map.pcs[ 4 ] );
  ScoreThreadReqInitialize_Action( ctx );
  ScoreThreadReqInitialize_Post_Status_Check(
    ctx,
    ctx->Map.entry.Post_Status
  );
  ScoreThreadReqInitialize_Post_Priority_Check(
    ctx,
    ctx->Map.entry.Post_Priority
  );
  ScoreThreadReqInitialize_Post_HomeScheduler_Check(
    ctx,
    ctx->Map.entry.Post_HomeScheduler
  );
  ScoreThreadReqInitialize_Post_FloatingPoint_Check(
    ctx->Map.entry.Post_FloatingPoint
  );
  ScoreThreadReqInitialize_Post_Preempt_Check(
    ctx,
    ctx->Map.entry.Post_Preempt
  );
  ScoreThreadReqInitialize_Post_IntLvl_Check(
    ctx,
    ctx->Map.entry.Post_IntLvl
  );
  ScoreThreadReqInitialize_Post_TLS_Check( ctx, ctx->Map.entry.Post_TLS );
  ScoreThreadReqInitialize_Post_Stack_Check( ctx, ctx->Map.entry.Post_Stack );
  ScoreThreadReqInitialize_Post_CreateNew_Check(
    ctx,
    ctx->Map.entry.Post_CreateNew
  );
  ScoreThreadReqInitialize_Post_DeleteNew_Check(
    ctx,
    ctx->Map.entry.Post_DeleteNew
  );
}

static T_fixture_node ScoreThreadReqInitialize_Node;

static T_remark ScoreThreadReqInitialize_Remark = {
  .next = NULL,
  .remark = "ScoreThreadReqInitialize"
};

void ScoreThreadReqInitialize_Run( ThreadCreateContext *tc_ctx )
{
  ScoreThreadReqInitialize_Context *ctx;

  ctx = &ScoreThreadReqInitialize_Instance;
  ctx->tc_ctx = tc_ctx;

  ctx = T_push_fixture(
    &ScoreThreadReqInitialize_Node,
    &ScoreThreadReqInitialize_Fixture
  );
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;
  ctx->Map.skip = false;

  for (
    ctx->Map.pcs[ 0 ] = ScoreThreadReqInitialize_Pre_CPUs_One;
    ctx->Map.pcs[ 0 ] < ScoreThreadReqInitialize_Pre_CPUs_NA;
    ++ctx->Map.pcs[ 0 ]
  ) {
    for (
      ctx->Map.pcs[ 1 ] = ScoreThreadReqInitialize_Pre_FloatingPoint_Yes;
      ctx->Map.pcs[ 1 ] < ScoreThreadReqInitialize_Pre_FloatingPoint_NA;
      ++ctx->Map.pcs[ 1 ]
    ) {
      for (
        ctx->Map.pcs[ 2 ] = ScoreThreadReqInitialize_Pre_Preempt_Yes;
        ctx->Map.pcs[ 2 ] < ScoreThreadReqInitialize_Pre_Preempt_NA;
        ++ctx->Map.pcs[ 2 ]
      ) {
        for (
          ctx->Map.pcs[ 3 ] = ScoreThreadReqInitialize_Pre_IntLvl_Zero;
          ctx->Map.pcs[ 3 ] < ScoreThreadReqInitialize_Pre_IntLvl_NA;
          ++ctx->Map.pcs[ 3 ]
        ) {
          for (
            ctx->Map.pcs[ 4 ] = ScoreThreadReqInitialize_Pre_CreateExt_Ok;
            ctx->Map.pcs[ 4 ] < ScoreThreadReqInitialize_Pre_CreateExt_NA;
            ++ctx->Map.pcs[ 4 ]
          ) {
            ctx->Map.entry = ScoreThreadReqInitialize_PopEntry( ctx );

            if ( ctx->Map.entry.Skip ) {
              continue;
            }

            ScoreThreadReqInitialize_Prepare( ctx );
            ScoreThreadReqInitialize_TestVariant( ctx );
            ScoreThreadReqInitialize_Cleanup( ctx );
          }
        }
      }
    }
  }

  T_add_remark( &ScoreThreadReqInitialize_Remark );
  T_pop_fixture();
}

/** @} */
