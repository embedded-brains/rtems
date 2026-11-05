/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup CPthreadReqGetattrNp
 */

/*
 * Copyright (C) 2026 Critical Software S.A.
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

#include <errno.h>
#include <pthread.h>
#include <rtems.h>
#include <sched.h>
#include <string.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup CPthreadReqGetattrNp spec:/c/pthread/req/getattr-np
 *
 * @ingroup TestsuitesValidationPosixThreads0
 *
 * @brief Tests the action requirement of pthread_getattr_np().
 *
 * @{
 */

typedef enum {
  CPthreadReqGetattrNp_Pre_Attr_Obj,
  CPthreadReqGetattrNp_Pre_Attr_Null,
  CPthreadReqGetattrNp_Pre_Attr_NA
} CPthreadReqGetattrNp_Pre_Attr;

typedef enum {
  CPthreadReqGetattrNp_Pre_Thread_Executing,
  CPthreadReqGetattrNp_Pre_Thread_Other,
  CPthreadReqGetattrNp_Pre_Thread_Invalid,
  CPthreadReqGetattrNp_Pre_Thread_NA
} CPthreadReqGetattrNp_Pre_Thread;

typedef enum {
  CPthreadReqGetattrNp_Pre_DetachState_Joinable,
  CPthreadReqGetattrNp_Pre_DetachState_Detached,
  CPthreadReqGetattrNp_Pre_DetachState_NA
} CPthreadReqGetattrNp_Pre_DetachState;

typedef enum {
  CPthreadReqGetattrNp_Pre_InheritSched_Explicit,
  CPthreadReqGetattrNp_Pre_InheritSched_Inherit,
  CPthreadReqGetattrNp_Pre_InheritSched_NA
} CPthreadReqGetattrNp_Pre_InheritSched;

typedef enum {
  CPthreadReqGetattrNp_Pre_Policy_Fifo,
  CPthreadReqGetattrNp_Pre_Policy_Other,
  CPthreadReqGetattrNp_Pre_Policy_RR,
  CPthreadReqGetattrNp_Pre_Policy_NA
} CPthreadReqGetattrNp_Pre_Policy;

typedef enum {
  CPthreadReqGetattrNp_Pre_Priority_Any,
  CPthreadReqGetattrNp_Pre_Priority_NA
} CPthreadReqGetattrNp_Pre_Priority;

typedef enum {
  CPthreadReqGetattrNp_Pre_CurrentPriority_Real,
  CPthreadReqGetattrNp_Pre_CurrentPriority_Raised,
  CPthreadReqGetattrNp_Pre_CurrentPriority_NA
} CPthreadReqGetattrNp_Pre_CurrentPriority;

typedef enum {
  CPthreadReqGetattrNp_Pre_Stack_Any,
  CPthreadReqGetattrNp_Pre_Stack_NA
} CPthreadReqGetattrNp_Pre_Stack;

typedef enum {
  CPthreadReqGetattrNp_Pre_Affinity_Any,
  CPthreadReqGetattrNp_Pre_Affinity_NA
} CPthreadReqGetattrNp_Pre_Affinity;

typedef enum {
  CPthreadReqGetattrNp_Post_Status_Ok,
  CPthreadReqGetattrNp_Post_Status_Inval,
  CPthreadReqGetattrNp_Post_Status_Srch,
  CPthreadReqGetattrNp_Post_Status_NA
} CPthreadReqGetattrNp_Post_Status;

typedef enum {
  CPthreadReqGetattrNp_Post_Object_Zero,
  CPthreadReqGetattrNp_Post_Object_NA
} CPthreadReqGetattrNp_Post_Object;

typedef enum {
  CPthreadReqGetattrNp_Post_Initialized_Yes,
  CPthreadReqGetattrNp_Post_Initialized_NA
} CPthreadReqGetattrNp_Post_Initialized;

typedef enum {
  CPthreadReqGetattrNp_Post_StackAddr_Begin,
  CPthreadReqGetattrNp_Post_StackAddr_NA
} CPthreadReqGetattrNp_Post_StackAddr;

typedef enum {
  CPthreadReqGetattrNp_Post_StackSize_Size,
  CPthreadReqGetattrNp_Post_StackSize_NA
} CPthreadReqGetattrNp_Post_StackSize;

typedef enum {
  CPthreadReqGetattrNp_Post_DetachState_Joinable,
  CPthreadReqGetattrNp_Post_DetachState_Detached,
  CPthreadReqGetattrNp_Post_DetachState_NA
} CPthreadReqGetattrNp_Post_DetachState;

typedef enum {
  CPthreadReqGetattrNp_Post_InheritSched_Explicit,
  CPthreadReqGetattrNp_Post_InheritSched_Inherit,
  CPthreadReqGetattrNp_Post_InheritSched_NA
} CPthreadReqGetattrNp_Post_InheritSched;

typedef enum {
  CPthreadReqGetattrNp_Post_Policy_Fifo,
  CPthreadReqGetattrNp_Post_Policy_Other,
  CPthreadReqGetattrNp_Post_Policy_RR,
  CPthreadReqGetattrNp_Post_Policy_NA
} CPthreadReqGetattrNp_Post_Policy;

typedef enum {
  CPthreadReqGetattrNp_Post_Priority_Real,
  CPthreadReqGetattrNp_Post_Priority_NA
} CPthreadReqGetattrNp_Post_Priority;

typedef enum {
  CPthreadReqGetattrNp_Post_Scope_Process,
  CPthreadReqGetattrNp_Post_Scope_NA
} CPthreadReqGetattrNp_Post_Scope;

typedef enum {
  CPthreadReqGetattrNp_Post_GuardSize_Zero,
  CPthreadReqGetattrNp_Post_GuardSize_NA
} CPthreadReqGetattrNp_Post_GuardSize;

typedef enum {
  CPthreadReqGetattrNp_Post_Affinity_Thread,
  CPthreadReqGetattrNp_Post_Affinity_NA
} CPthreadReqGetattrNp_Post_Affinity;

typedef struct {
  uint32_t Skip : 1;
  uint32_t Pre_Attr_NA : 1;
  uint32_t Pre_Thread_NA : 1;
  uint32_t Pre_DetachState_NA : 1;
  uint32_t Pre_InheritSched_NA : 1;
  uint32_t Pre_Policy_NA : 1;
  uint32_t Pre_Priority_NA : 1;
  uint32_t Pre_CurrentPriority_NA : 1;
  uint32_t Pre_Stack_NA : 1;
  uint32_t Pre_Affinity_NA : 1;
  uint32_t Post_Status : 2;
  uint32_t Post_Object : 1;
  uint32_t Post_Initialized : 1;
  uint32_t Post_StackAddr : 1;
  uint32_t Post_StackSize : 1;
  uint32_t Post_DetachState : 2;
  uint32_t Post_InheritSched : 2;
  uint32_t Post_Policy : 2;
  uint32_t Post_Priority : 1;
  uint32_t Post_Scope : 1;
  uint32_t Post_GuardSize : 1;
  uint32_t Post_Affinity : 1;
} CPthreadReqGetattrNp_Entry;

typedef enum {
  THREAD_SELF,
  THREAD_ZERO,
  THREAD_OTHER,
  THREAD_INVALID
} ThreadKind;

/**
 * @brief Test context for spec:/c/pthread/req/getattr-np test case.
 */
typedef struct {
  /**
   * @brief This member specifies the `thread` parameter value.
   */
  pthread_t thread;

  /**
   * @brief This member specifies the `attr` parameter value.
   */
  pthread_attr_t *attr;

  /**
   * @brief This member contains the return value of the pthread_getattr_np()
   *   call.
   */
  int status;

  /**
   * @brief This member contains the thread attributes object.
   */
  pthread_attr_t attr_obj;

  /**
   * @brief This member specifies the kind of the `thread` parameter.
   */
  ThreadKind thread_kind;

  /**
   * @brief This member contains the identifier of a deleted task.
   */
  rtems_id deleted_id;

  /**
   * @brief This member is true, if the thread inherit scheduler attribute of
   *   the thread shall be PTHREAD_INHERIT_SCHED.
   */
  bool inherit;

  /**
   * @brief This member specifies the scheduling policy of the thread.
   */
  int policy;

  /**
   * @brief This member is true, if the thread shall be a detached thread.
   */
  bool detached;

  /**
   * @brief This member specifies the task processor affinity of the thread.
   */
  cpu_set_t affinity;

  /**
   * @brief This member specifies the real priority of the thread.
   */
  rtems_task_priority priority;

  /**
   * @brief This member specifies the memory area for the stack, the TLS area,
   *   and the floating-point context of the thread.
   */
  void *storage;

  /**
   * @brief This member specifies the size of the memory area for the stack,
   *   the TLS area, and the floating-point context of the thread.
   */
  size_t storage_size;

  /**
   * @brief This member contains the identifier of the thread.
   */
  rtems_id task_id;

  /**
   * @brief This member contains the maximum priority of the home scheduler of
   *   the thread.
   */
  rtems_task_priority maximum_priority;

  /**
   * @brief This member is true, if the thread shall own the mutex.
   */
  bool raise_priority;

  /**
   * @brief This member contains the identifier of the runner task.
   */
  rtems_id runner_id;

  /**
   * @brief This member contains the identifier of the mutex with the
   *   RTEMS_PRIORITY_CEILING locking protocol.
   */
  rtems_id mutex_id;

  /**
   * @brief This member contains the address of a local variable of the thread.
   */
  uintptr_t stack_object;

  /**
   * @brief This member contains the address of a thread-local object of the
   *   thread.
   */
  uintptr_t tls_object;

  /**
   * @brief This member contains the set of online processors.
   */
  cpu_set_t online;

  struct {
    /**
     * @brief This member defines the pre-condition indices for the next
     *   action.
     */
    size_t pci[ 9 ];

    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 9 ];

    /**
     * @brief This member defines the representative index for the next action.
     */
    size_t rep;

    /**
     * @brief If this member is true, then the current run of the
     *   representatives should be skipped.
     */
    bool skip_rep;

    /**
     * @brief This member records the representatives which ran.
     */
    bool rep_ran[ 32 ];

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
    CPthreadReqGetattrNp_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} CPthreadReqGetattrNp_Context;

static CPthreadReqGetattrNp_Context CPthreadReqGetattrNp_Instance;

static const char *const CPthreadReqGetattrNp_PreDesc_Attr[] =
  { "Obj", "Null", "NA" };

static const char *const CPthreadReqGetattrNp_PreDesc_Thread[] = {
  "ExecutingSelf",
  "ExecutingZero",
  "Other",
  "InvalidNoObj",
  "InvalidOtherClass",
  "InvalidDeleted",
  "NA"
};

static const char *const CPthreadReqGetattrNp_PreDesc_DetachState[] =
  { "Joinable", "Detached", "NA" };

static const char *const CPthreadReqGetattrNp_PreDesc_InheritSched[] =
  { "Explicit", "Inherit", "NA" };

static const char *const CPthreadReqGetattrNp_PreDesc_Policy[] =
  { "Fifo", "Other", "RR", "NA" };

static const char *const CPthreadReqGetattrNp_PreDesc_Priority[] =
  { "AnyHigh", "AnyLow", "NA" };

static const char *const CPthreadReqGetattrNp_PreDesc_CurrentPriority[] =
  { "Real", "Raised", "NA" };

static const char *const CPthreadReqGetattrNp_PreDesc_Stack[] =
  { "AnySmall", "AnyLarge", "NA" };

static const char *const CPthreadReqGetattrNp_PreDesc_Affinity[] =
  { "AnyAll", "AnyOne", "NA" };

static const char *const *const CPthreadReqGetattrNp_PreDesc[] = {
  CPthreadReqGetattrNp_PreDesc_Attr,
  CPthreadReqGetattrNp_PreDesc_Thread,
  CPthreadReqGetattrNp_PreDesc_DetachState,
  CPthreadReqGetattrNp_PreDesc_InheritSched,
  CPthreadReqGetattrNp_PreDesc_Policy,
  CPthreadReqGetattrNp_PreDesc_Priority,
  CPthreadReqGetattrNp_PreDesc_CurrentPriority,
  CPthreadReqGetattrNp_PreDesc_Stack,
  CPthreadReqGetattrNp_PreDesc_Affinity,
  NULL
};

typedef enum {
  CPthreadReqGetattrNp_Pre_Thread_Executing_Self,
  CPthreadReqGetattrNp_Pre_Thread_Executing_Zero
} CPthreadReqGetattrNp_Pre_Thread_Executing_Rep;

typedef enum {
  CPthreadReqGetattrNp_Pre_Thread_Invalid_NoObj,
  CPthreadReqGetattrNp_Pre_Thread_Invalid_OtherClass,
  CPthreadReqGetattrNp_Pre_Thread_Invalid_Deleted
} CPthreadReqGetattrNp_Pre_Thread_Invalid_Rep;

typedef enum {
  CPthreadReqGetattrNp_Pre_Priority_Any_High,
  CPthreadReqGetattrNp_Pre_Priority_Any_Low
} CPthreadReqGetattrNp_Pre_Priority_Any_Rep;

typedef enum {
  CPthreadReqGetattrNp_Pre_Stack_Any_Small,
  CPthreadReqGetattrNp_Pre_Stack_Any_Large
} CPthreadReqGetattrNp_Pre_Stack_Any_Rep;

typedef enum {
  CPthreadReqGetattrNp_Pre_Affinity_Any_All,
  CPthreadReqGetattrNp_Pre_Affinity_Any_One
} CPthreadReqGetattrNp_Pre_Affinity_Any_Rep;

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_Attr[] = { 0, 1, 2, 3 };

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_Thread[] =
  { 0, 2, 3, 6, 7 };

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_DetachState[] =
  { 0, 1, 2, 3 };

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_InheritSched[] =
  { 0, 1, 2, 3 };

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_Policy[] =
  { 0, 1, 2, 3, 4 };

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_Priority[] =
  { 0, 2, 3 };

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_CurrentPriority[] =
  { 0, 1, 2, 3 };

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_Stack[] = { 0, 2, 3 };

static const uint8_t CPthreadReqGetattrNp_PreRepOffset_Affinity[] =
  { 0, 2, 3 };

static const uint8_t *const CPthreadReqGetattrNp_PreRepOffset[] = {
  CPthreadReqGetattrNp_PreRepOffset_Attr,
  CPthreadReqGetattrNp_PreRepOffset_Thread,
  CPthreadReqGetattrNp_PreRepOffset_DetachState,
  CPthreadReqGetattrNp_PreRepOffset_InheritSched,
  CPthreadReqGetattrNp_PreRepOffset_Policy,
  CPthreadReqGetattrNp_PreRepOffset_Priority,
  CPthreadReqGetattrNp_PreRepOffset_CurrentPriority,
  CPthreadReqGetattrNp_PreRepOffset_Stack,
  CPthreadReqGetattrNp_PreRepOffset_Affinity
};

static size_t CPthreadReqGetattrNp_GetRepresentativeCountOf(
  const CPthreadReqGetattrNp_Context *ctx,
  size_t                              index
)
{
  const uint8_t *offsets;
  size_t         state;

  offsets = CPthreadReqGetattrNp_PreRepOffset[ index ];
  state = ctx->Map.pcs[ index ];

  return offsets[ state + 1 ] - offsets[ state ];
}

static size_t CPthreadReqGetattrNp_GetRepresentative(
  const CPthreadReqGetattrNp_Context *ctx,
  size_t                              index
)
{
  size_t count;

  count = CPthreadReqGetattrNp_GetRepresentativeCountOf( ctx, index );

  if ( ctx->Map.rep < count ) {
    return ctx->Map.rep;
  }

  return count - 1;
}

static size_t CPthreadReqGetattrNp_GetRepresentativeCount(
  const CPthreadReqGetattrNp_Context *ctx
)
{
  size_t count;
  size_t i;

  count = 1;

  for ( i = 0; i < 9; ++i ) {
    size_t count_of_condition;

    count_of_condition = CPthreadReqGetattrNp_GetRepresentativeCountOf(
      ctx,
      i
    );

    if ( count_of_condition > count ) {
      count = count_of_condition;
    }
  }

  return count;
}

static CPthreadReqGetattrNp_Pre_Thread_Executing_Rep
CPthreadReqGetattrNp_Pre_Thread_Executing_GetRepresentative(
  const CPthreadReqGetattrNp_Context *ctx
)
{
  return (
    CPthreadReqGetattrNp_Pre_Thread_Executing_Rep
  ) CPthreadReqGetattrNp_GetRepresentative( ctx, 1 );
}

static CPthreadReqGetattrNp_Pre_Thread_Invalid_Rep
CPthreadReqGetattrNp_Pre_Thread_Invalid_GetRepresentative(
  const CPthreadReqGetattrNp_Context *ctx
)
{
  return (
    CPthreadReqGetattrNp_Pre_Thread_Invalid_Rep
  ) CPthreadReqGetattrNp_GetRepresentative( ctx, 1 );
}

static CPthreadReqGetattrNp_Pre_Priority_Any_Rep
CPthreadReqGetattrNp_Pre_Priority_Any_GetRepresentative(
  const CPthreadReqGetattrNp_Context *ctx
)
{
  return (
    CPthreadReqGetattrNp_Pre_Priority_Any_Rep
  ) CPthreadReqGetattrNp_GetRepresentative( ctx, 5 );
}

static CPthreadReqGetattrNp_Pre_Stack_Any_Rep
CPthreadReqGetattrNp_Pre_Stack_Any_GetRepresentative(
  const CPthreadReqGetattrNp_Context *ctx
)
{
  return (
    CPthreadReqGetattrNp_Pre_Stack_Any_Rep
  ) CPthreadReqGetattrNp_GetRepresentative( ctx, 7 );
}

static CPthreadReqGetattrNp_Pre_Affinity_Any_Rep
CPthreadReqGetattrNp_Pre_Affinity_Any_GetRepresentative(
  const CPthreadReqGetattrNp_Context *ctx
)
{
  return (
    CPthreadReqGetattrNp_Pre_Affinity_Any_Rep
  ) CPthreadReqGetattrNp_GetRepresentative( ctx, 8 );
}

static const uint8_t CPthreadReqGetattrNp_PreRepBase[] =
  { 0, 3, 10, 13, 16, 20, 23, 26, 29 };

static const uint8_t CPthreadReqGetattrNp_PreRepStates[] =
  { 2, 3, 2, 2, 3, 1, 2, 1, 1 };

static void CPthreadReqGetattrNp_ResetRepresentatives(
  CPthreadReqGetattrNp_Context *ctx
)
{
  size_t i;

  for ( i = 0; i < 32; ++i ) {
    ctx->Map.rep_ran[ i ] = false;
  }
}

static void CPthreadReqGetattrNp_MarkRepresentatives(
  CPthreadReqGetattrNp_Context *ctx
)
{
  size_t i;

  if ( ctx->Map.skip_rep ) {
    return;
  }

  for ( i = 0; i < 9; ++i ) {
    size_t rep;

    rep = CPthreadReqGetattrNp_PreRepBase[ i ] +
          CPthreadReqGetattrNp_PreRepOffset[ i ][ ctx->Map.pcs[ i ] ] +
          CPthreadReqGetattrNp_GetRepresentative( ctx, i );
    ctx->Map.rep_ran[ rep ] = true;
  }
}

static void CPthreadReqGetattrNp_CheckRepresentatives(
  const CPthreadReqGetattrNp_Context *ctx
)
{
  size_t i;

  for ( i = 0; i < 9; ++i ) {
    const uint8_t *offsets;
    const bool    *ran;
    size_t         state;

    offsets = CPthreadReqGetattrNp_PreRepOffset[ i ];
    ran = &ctx->Map.rep_ran[ CPthreadReqGetattrNp_PreRepBase[ i ] ];

    for (
      state = 0; state < CPthreadReqGetattrNp_PreRepStates[ i ]; ++state
    ) {
      size_t k;
      bool   any;

      any = false;

      for ( k = offsets[ state ]; k < offsets[ state + 1 ]; ++k ) {
        any = any || ran[ k ];
      }

      if ( any ) {
        for ( k = offsets[ state ]; k < offsets[ state + 1 ]; ++k ) {
          T_quiet_true(
            ran[ k ],
            "representative %s did not run",
            CPthreadReqGetattrNp_PreDesc[ i ][ k ]
          );
        }
      }
    }
  }
}

#define TASK_ATTRIBUTES RTEMS_FLOATING_POINT

#define STORAGE_SIZE_SMALL                             \
  RTEMS_ALIGN_UP(                                      \
    RTEMS_TASK_STORAGE_SIZE(                           \
      TEST_MAXIMUM_TLS_SIZE + TEST_MINIMUM_STACK_SIZE, \
      TASK_ATTRIBUTES                                  \
    ),                                                 \
    RTEMS_TASK_STORAGE_ALIGNMENT                       \
  )

#define STORAGE_SIZE_LARGE ( STORAGE_SIZE_SMALL + 1024 )

#define EVENT_READY RTEMS_EVENT_0

#define EVENT_RELEASE RTEMS_EVENT_1

#define EVENT_CREATOR_DONE RTEMS_EVENT_2

#define EVENT_CALL RTEMS_EVENT_3

RTEMS_ALIGNED( RTEMS_TASK_STORAGE_ALIGNMENT )
static char storage_small[ STORAGE_SIZE_SMALL ];

RTEMS_ALIGNED( RTEMS_TASK_STORAGE_ALIGNMENT )
static char storage_large[ STORAGE_SIZE_LARGE ];

typedef CPthreadReqGetattrNp_Context Context;

static _Thread_local volatile int tls_object;

static void Worker( rtems_task_argument arg )
{
  Context     *ctx;
  volatile int stack_object;

  ctx = (Context *) arg;
  ctx->stack_object = (uintptr_t) &stack_object;
  ctx->tls_object = (uintptr_t) &tls_object;

  if ( ctx->raise_priority ) {
    ObtainMutex( ctx->mutex_id );
  }

  SendEvents( ctx->runner_id, EVENT_READY );

  if ( ( ReceiveAnyEvents() & EVENT_CALL ) != 0 ) {
    pthread_t thread;

    if ( ctx->thread_kind == THREAD_ZERO ) {
      thread = 0;
    } else {
      thread = pthread_self();
    }

    ctx->thread = thread;
    ctx->status = pthread_getattr_np( thread, ctx->attr );
    SendEvents( ctx->runner_id, EVENT_READY );
    (void) ReceiveAllEvents( EVENT_RELEASE );
  }

  if ( ctx->raise_priority ) {
    ReleaseMutex( ctx->mutex_id );
  }

  SendEvents( ctx->runner_id, EVENT_READY );
  SuspendSelf();
}

static void *PthreadWorker( void *arg )
{
  int oldtype;

  /*
   * The system creates the thread with the deferred cancel type.  Use the
   * asynchronous cancel type, so that rtems_task_delete() terminates the
   * suspended thread.
   */
  T_eq_int(
    pthread_setcanceltype( PTHREAD_CANCEL_ASYNCHRONOUS, &oldtype ),
    0
  );
  Worker( (rtems_task_argument) arg );

  return NULL;
}

static void CreatePthread(
  Context *ctx,
  void *( *routine )(void *),
  char      *storage,
  size_t     storage_size,
  int        inheritsched,
  int        policy,
  pthread_t *thread
)
{
  pthread_attr_t     attr;
  struct sched_param param;

  T_eq_int( pthread_attr_init( &attr ), 0 );

  if ( storage != NULL ) {
    T_eq_int( pthread_attr_setstack( &attr, storage, storage_size ), 0 );
  }

  T_eq_int( pthread_attr_setinheritsched( &attr, inheritsched ), 0 );
  T_eq_int( pthread_attr_setschedpolicy( &attr, policy ), 0 );
  memset( &param, 0, sizeof( param ) );
  param.sched_priority = (int) ( ctx->maximum_priority - PRIO_HIGH );
  T_eq_int( pthread_attr_setschedparam( &attr, &param ), 0 );
  T_assert_eq_int( pthread_create( thread, &attr, routine, ctx ), 0 );
  T_eq_int( pthread_attr_destroy( &attr ), 0 );
}

static void *RoundRobinCreator( void *arg )
{
  Context  *ctx;
  pthread_t thread;

  ctx = arg;
  CreatePthread(
    ctx,
    PthreadWorker,
    ctx->storage,
    ctx->storage_size,
    PTHREAD_INHERIT_SCHED,
    SCHED_FIFO,
    &thread
  );
  ctx->task_id = (rtems_id) thread;
  SendEvents( ctx->runner_id, EVENT_CREATOR_DONE );

  return NULL;
}

static void CreateThread( Context *ctx )
{
  pthread_t thread;

  if ( !ctx->inherit && ctx->policy != SCHED_RR ) {
    rtems_task_config config;

    memset( &config, 0, sizeof( config ) );
    config.name = rtems_build_name( 'A', 'T', 'T', 'R' );
    config.initial_priority = PRIO_HIGH;
    config.storage_area = ctx->storage;
    config.storage_size = ctx->storage_size;
    config.maximum_thread_local_storage_size = TEST_MAXIMUM_TLS_SIZE;

    if ( ctx->policy == SCHED_FIFO ) {
      config.initial_modes = RTEMS_NO_TIMESLICE;
    } else {
      config.initial_modes = RTEMS_TIMESLICE;
    }

    config.attributes = TASK_ATTRIBUTES;
    T_rsc_success( rtems_task_construct( &config, &ctx->task_id ) );
    StartTask( ctx->task_id, Worker, ctx );
  } else if ( !ctx->inherit ) {
    CreatePthread(
      ctx,
      PthreadWorker,
      ctx->storage,
      ctx->storage_size,
      PTHREAD_EXPLICIT_SCHED,
      SCHED_RR,
      &thread
    );
    ctx->task_id = (rtems_id) thread;
  } else if ( ctx->policy == SCHED_RR ) {
    pthread_t creator;

    CreatePthread(
      ctx,
      RoundRobinCreator,
      NULL,
      0,
      PTHREAD_EXPLICIT_SCHED,
      SCHED_RR,
      &creator
    );
    (void) ReceiveAllEvents( EVENT_CREATOR_DONE );
    T_eq_int( pthread_join( creator, NULL ), 0 );
  } else {
    if ( ctx->policy == SCHED_FIFO ) {
      (void) SetMode( RTEMS_NO_TIMESLICE, RTEMS_TIMESLICE_MASK );
    } else {
      (void) SetMode( RTEMS_TIMESLICE, RTEMS_TIMESLICE_MASK );
    }

    CreatePthread(
      ctx,
      PthreadWorker,
      ctx->storage,
      ctx->storage_size,
      PTHREAD_INHERIT_SCHED,
      SCHED_FIFO,
      &thread
    );
    RestoreRunnerMode();
    ctx->task_id = (rtems_id) thread;
  }

  (void) ReceiveAllEvents( EVENT_READY );
}

static void CheckAffinity(
  const pthread_attr_t *attr,
  const cpu_set_t      *expected
)
{
  T_assert_eq_ptr( attr->affinityset, &attr->affinitysetpreallocated );
  T_eq_sz( attr->affinitysetsize, sizeof( attr->affinitysetpreallocated ) );
  T_true( CPU_EQUAL( attr->affinityset, expected ) );
}

static void CheckStackSize( const Context *ctx )
{
  uintptr_t begin;
  uintptr_t end;

  begin = (uintptr_t) ctx->attr_obj.stackaddr;
  end = begin + ctx->attr_obj.stacksize;
  T_ge_uptr( ctx->stack_object, begin );
  T_lt_uptr( ctx->stack_object, end );
  T_ge_uptr( ctx->tls_object, end );
  T_lt_uptr( ctx->tls_object, (uintptr_t) ctx->storage + ctx->storage_size );
}

static void CPthreadReqGetattrNp_Pre_Attr_Prepare(
  CPthreadReqGetattrNp_Context *ctx,
  CPthreadReqGetattrNp_Pre_Attr state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_Attr_Obj: {
      /*
       * While the `attr` parameter references an object of type
       * pthread_attr_t.
       */
      memset( &ctx->attr_obj, 0xff, sizeof( ctx->attr_obj ) );
      ctx->attr = &ctx->attr_obj;
      break;
    }

    case CPthreadReqGetattrNp_Pre_Attr_Null: {
      /*
       * While the `attr` parameter is NULL.
       */
      ctx->attr = NULL;
      break;
    }

    case CPthreadReqGetattrNp_Pre_Attr_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Pre_Thread_Prepare(
  CPthreadReqGetattrNp_Context   *ctx,
  CPthreadReqGetattrNp_Pre_Thread state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_Thread_Executing: {
      /*
       * While the `thread` parameter is associated with the calling thread.
       */
      switch (
        CPthreadReqGetattrNp_Pre_Thread_Executing_GetRepresentative( ctx )
      ) {
        case CPthreadReqGetattrNp_Pre_Thread_Executing_Self: {
          ctx->thread_kind = THREAD_SELF;
          break;
        }

        case CPthreadReqGetattrNp_Pre_Thread_Executing_Zero: {
          ctx->thread_kind = THREAD_ZERO;
          break;
        }
      }
      break;
    }

    case CPthreadReqGetattrNp_Pre_Thread_Other: {
      /*
       * While the `thread` parameter is associated with a thread other than
       * the calling thread.
       */
      ctx->thread_kind = THREAD_OTHER;
      break;
    }

    case CPthreadReqGetattrNp_Pre_Thread_Invalid: {
      /*
       * While the `thread` parameter is associated with no thread.
       */
      switch (
        CPthreadReqGetattrNp_Pre_Thread_Invalid_GetRepresentative( ctx )
      ) {
        case CPthreadReqGetattrNp_Pre_Thread_Invalid_NoObj: {
          ctx->thread_kind = THREAD_INVALID;
          ctx->thread = INVALID_ID;
          break;
        }

        case CPthreadReqGetattrNp_Pre_Thread_Invalid_OtherClass: {
          ctx->thread_kind = THREAD_INVALID;
          ctx->thread = ctx->mutex_id;
          break;
        }

        case CPthreadReqGetattrNp_Pre_Thread_Invalid_Deleted: {
          ctx->thread_kind = THREAD_INVALID;
          ctx->thread = ctx->deleted_id;
          break;
        }
      }
      break;
    }

    case CPthreadReqGetattrNp_Pre_Thread_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Pre_DetachState_Prepare(
  CPthreadReqGetattrNp_Context        *ctx,
  CPthreadReqGetattrNp_Pre_DetachState state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_DetachState_Joinable: {
      /*
       * While the thread associated with the `thread` parameter is a joinable
       * thread.
       */
      ctx->detached = false;
      break;
    }

    case CPthreadReqGetattrNp_Pre_DetachState_Detached: {
      /*
       * While the thread associated with the `thread` parameter is a detached
       * thread.
       */
      ctx->detached = true;
      break;
    }

    case CPthreadReqGetattrNp_Pre_DetachState_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Pre_InheritSched_Prepare(
  CPthreadReqGetattrNp_Context         *ctx,
  CPthreadReqGetattrNp_Pre_InheritSched state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_InheritSched_Explicit: {
      /*
       * While the thread inherit scheduler attribute of the thread associated
       * with the `thread` parameter is PTHREAD_EXPLICIT_SCHED.
       */
      ctx->inherit = false;
      break;
    }

    case CPthreadReqGetattrNp_Pre_InheritSched_Inherit: {
      /*
       * While the thread inherit scheduler attribute of the thread associated
       * with the `thread` parameter is PTHREAD_INHERIT_SCHED.
       */
      ctx->inherit = true;
      break;
    }

    case CPthreadReqGetattrNp_Pre_InheritSched_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Pre_Policy_Prepare(
  CPthreadReqGetattrNp_Context   *ctx,
  CPthreadReqGetattrNp_Pre_Policy state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_Policy_Fifo: {
      /*
       * While the scheduling policy of the started thread associated with the
       * `thread` parameter is SCHED_FIFO.
       */
      ctx->policy = SCHED_FIFO;
      break;
    }

    case CPthreadReqGetattrNp_Pre_Policy_Other: {
      /*
       * While the scheduling policy of the started thread associated with the
       * `thread` parameter is SCHED_OTHER.
       */
      ctx->policy = SCHED_OTHER;
      break;
    }

    case CPthreadReqGetattrNp_Pre_Policy_RR: {
      /*
       * While the scheduling policy of the started thread associated with the
       * `thread` parameter is SCHED_RR.
       */
      ctx->policy = SCHED_RR;
      break;
    }

    case CPthreadReqGetattrNp_Pre_Policy_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Pre_Priority_Prepare(
  CPthreadReqGetattrNp_Context     *ctx,
  CPthreadReqGetattrNp_Pre_Priority state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_Priority_Any: {
      /*
       * While the real priority of the thread associated with the `thread`
       * parameter is any priority of its home scheduler.
       */
      switch (
        CPthreadReqGetattrNp_Pre_Priority_Any_GetRepresentative( ctx )
      ) {
        case CPthreadReqGetattrNp_Pre_Priority_Any_High: {
          ctx->priority = PRIO_HIGH;
          break;
        }

        case CPthreadReqGetattrNp_Pre_Priority_Any_Low: {
          ctx->priority = PRIO_LOW;
          break;
        }
      }
      break;
    }

    case CPthreadReqGetattrNp_Pre_Priority_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Pre_CurrentPriority_Prepare(
  CPthreadReqGetattrNp_Context            *ctx,
  CPthreadReqGetattrNp_Pre_CurrentPriority state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_CurrentPriority_Real: {
      /*
       * While the current priority of the thread associated with the `thread`
       * parameter is equal to its real priority.
       */
      ctx->raise_priority = false;
      break;
    }

    case CPthreadReqGetattrNp_Pre_CurrentPriority_Raised: {
      /*
       * While the thread associated with the `thread` parameter owns a mutex
       * with the RTEMS_PRIORITY_CEILING locking protocol and a ceiling
       * priority which is higher than the real priority of the thread, so that
       * its current priority is higher than its real priority.
       */
      ctx->raise_priority = true;
      break;
    }

    case CPthreadReqGetattrNp_Pre_CurrentPriority_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Pre_Stack_Prepare(
  CPthreadReqGetattrNp_Context  *ctx,
  CPthreadReqGetattrNp_Pre_Stack state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_Stack_Any: {
      /*
       * While the thread associated with the `thread` parameter uses any
       * memory area which the system accepts for its stack, its TLS area, and
       * its floating-point context.
       */
      switch ( CPthreadReqGetattrNp_Pre_Stack_Any_GetRepresentative( ctx ) ) {
        case CPthreadReqGetattrNp_Pre_Stack_Any_Small: {
          ctx->storage = storage_small;
          ctx->storage_size = sizeof( storage_small );
          break;
        }

        case CPthreadReqGetattrNp_Pre_Stack_Any_Large: {
          ctx->storage = storage_large;
          ctx->storage_size = sizeof( storage_large );
          break;
        }
      }
      break;
    }

    case CPthreadReqGetattrNp_Pre_Stack_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Pre_Affinity_Prepare(
  CPthreadReqGetattrNp_Context     *ctx,
  CPthreadReqGetattrNp_Pre_Affinity state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Pre_Affinity_Any: {
      /*
       * While the thread associated with the `thread` parameter has any task
       * processor affinity which the system accepts.
       */
      switch (
        CPthreadReqGetattrNp_Pre_Affinity_Any_GetRepresentative( ctx )
      ) {
        case CPthreadReqGetattrNp_Pre_Affinity_Any_All: {
          ctx->affinity = ctx->online;
          break;
        }

        case CPthreadReqGetattrNp_Pre_Affinity_Any_One: {
          CPU_ZERO( &ctx->affinity );
          CPU_SET( 0, &ctx->affinity );
          break;
        }
      }
      break;
    }

    case CPthreadReqGetattrNp_Pre_Affinity_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_Status_Check(
  CPthreadReqGetattrNp_Context    *ctx,
  CPthreadReqGetattrNp_Post_Status state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_Status_Ok: {
      /*
       * The return value of pthread_getattr_np() shall be zero.
       */
      T_eq_int( ctx->status, 0 );
      break;
    }

    case CPthreadReqGetattrNp_Post_Status_Inval: {
      /*
       * The return value of pthread_getattr_np() shall be EINVAL.
       */
      T_eq_int( ctx->status, EINVAL );
      break;
    }

    case CPthreadReqGetattrNp_Post_Status_Srch: {
      /*
       * The return value of pthread_getattr_np() shall be ESRCH.
       */
      T_eq_int( ctx->status, ESRCH );
      break;
    }

    case CPthreadReqGetattrNp_Post_Status_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_Object_Check(
  CPthreadReqGetattrNp_Context    *ctx,
  CPthreadReqGetattrNp_Post_Object state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_Object_Zero: {
      /*
       * Each byte of the object referenced by the `attr` parameter shall be
       * zero.
       */
      pthread_attr_t zero;

      memset( &zero, 0, sizeof( zero ) );
      T_eq_mem( &ctx->attr_obj, &zero, sizeof( zero ) );
      break;
    }

    case CPthreadReqGetattrNp_Post_Object_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_Initialized_Check(
  CPthreadReqGetattrNp_Context         *ctx,
  CPthreadReqGetattrNp_Post_Initialized state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_Initialized_Yes: {
      /*
       * The object referenced by the `attr` parameter shall be an initialized
       * thread attributes object.
       */
      T_eq_int( ctx->attr_obj.is_initialized, 1 );
      break;
    }

    case CPthreadReqGetattrNp_Post_Initialized_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_StackAddr_Check(
  CPthreadReqGetattrNp_Context       *ctx,
  CPthreadReqGetattrNp_Post_StackAddr state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_StackAddr_Begin: {
      /*
       * The thread stack address attribute of the thread attributes object
       * referenced by the `attr` parameter shall be the begin of the stack of
       * the thread.
       */
      T_eq_ptr( ctx->attr_obj.stackaddr, ctx->storage );
      break;
    }

    case CPthreadReqGetattrNp_Post_StackAddr_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_StackSize_Check(
  CPthreadReqGetattrNp_Context       *ctx,
  CPthreadReqGetattrNp_Post_StackSize state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_StackSize_Size: {
      /*
       * The thread stack size attribute of the thread attributes object
       * referenced by the `attr` parameter shall be the size of the stack of
       * the thread.
       */
      CheckStackSize( ctx );
      break;
    }

    case CPthreadReqGetattrNp_Post_StackSize_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_DetachState_Check(
  CPthreadReqGetattrNp_Context         *ctx,
  CPthreadReqGetattrNp_Post_DetachState state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_DetachState_Joinable: {
      /*
       * The thread detach state attribute of the thread attributes object
       * referenced by the `attr` parameter shall be PTHREAD_CREATE_JOINABLE.
       */
      T_eq_int( ctx->attr_obj.detachstate, PTHREAD_CREATE_JOINABLE );
      break;
    }

    case CPthreadReqGetattrNp_Post_DetachState_Detached: {
      /*
       * The thread detach state attribute of the thread attributes object
       * referenced by the `attr` parameter shall be PTHREAD_CREATE_DETACHED.
       */
      T_eq_int( ctx->attr_obj.detachstate, PTHREAD_CREATE_DETACHED );
      break;
    }

    case CPthreadReqGetattrNp_Post_DetachState_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_InheritSched_Check(
  CPthreadReqGetattrNp_Context          *ctx,
  CPthreadReqGetattrNp_Post_InheritSched state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_InheritSched_Explicit: {
      /*
       * The thread inherit scheduler attribute of the thread attributes object
       * referenced by the `attr` parameter shall be PTHREAD_EXPLICIT_SCHED.
       */
      T_eq_int( ctx->attr_obj.inheritsched, PTHREAD_EXPLICIT_SCHED );
      break;
    }

    case CPthreadReqGetattrNp_Post_InheritSched_Inherit: {
      /*
       * The thread inherit scheduler attribute of the thread attributes object
       * referenced by the `attr` parameter shall be PTHREAD_INHERIT_SCHED.
       */
      T_eq_int( ctx->attr_obj.inheritsched, PTHREAD_INHERIT_SCHED );
      break;
    }

    case CPthreadReqGetattrNp_Post_InheritSched_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_Policy_Check(
  CPthreadReqGetattrNp_Context    *ctx,
  CPthreadReqGetattrNp_Post_Policy state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_Policy_Fifo: {
      /*
       * The scheduling policy of the thread attributes object referenced by
       * the `attr` parameter shall be SCHED_FIFO.
       */
      T_eq_int( ctx->attr_obj.schedpolicy, SCHED_FIFO );
      break;
    }

    case CPthreadReqGetattrNp_Post_Policy_Other: {
      /*
       * The scheduling policy of the thread attributes object referenced by
       * the `attr` parameter shall be SCHED_OTHER.
       */
      T_eq_int( ctx->attr_obj.schedpolicy, SCHED_OTHER );
      break;
    }

    case CPthreadReqGetattrNp_Post_Policy_RR: {
      /*
       * The scheduling policy of the thread attributes object referenced by
       * the `attr` parameter shall be SCHED_RR.
       */
      T_eq_int( ctx->attr_obj.schedpolicy, SCHED_RR );
      break;
    }

    case CPthreadReqGetattrNp_Post_Policy_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_Priority_Check(
  CPthreadReqGetattrNp_Context      *ctx,
  CPthreadReqGetattrNp_Post_Priority state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_Priority_Real: {
      /*
       * The priority of the scheduling parameters of the thread attributes
       * object referenced by the `attr` parameter shall be the maximum
       * priority of the home scheduler of the thread minus its real priority.
       */
      T_eq_int(
        ctx->attr_obj.schedparam.sched_priority,
        (int) ( ctx->maximum_priority - ctx->priority )
      );
      break;
    }

    case CPthreadReqGetattrNp_Post_Priority_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_Scope_Check(
  CPthreadReqGetattrNp_Context   *ctx,
  CPthreadReqGetattrNp_Post_Scope state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_Scope_Process: {
      /*
       * The thread contention scope attribute of the thread attributes object
       * referenced by the `attr` parameter shall be PTHREAD_SCOPE_PROCESS.
       */
      T_eq_int( ctx->attr_obj.contentionscope, PTHREAD_SCOPE_PROCESS );
      break;
    }

    case CPthreadReqGetattrNp_Post_Scope_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_GuardSize_Check(
  CPthreadReqGetattrNp_Context       *ctx,
  CPthreadReqGetattrNp_Post_GuardSize state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_GuardSize_Zero: {
      /*
       * The thread guard size attribute of the thread attributes object
       * referenced by the `attr` parameter shall be zero.
       */
      T_eq_sz( ctx->attr_obj.guardsize, 0 );
      break;
    }

    case CPthreadReqGetattrNp_Post_GuardSize_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Post_Affinity_Check(
  CPthreadReqGetattrNp_Context      *ctx,
  CPthreadReqGetattrNp_Post_Affinity state
)
{
  switch ( state ) {
    case CPthreadReqGetattrNp_Post_Affinity_Thread: {
      /*
       * The processor affinity set of the thread attributes object referenced
       * by the `attr` parameter shall be a cpu_set_t object which contains
       * each processor of the task processor affinity of the thread and no
       * other processor.
       */
      CheckAffinity( &ctx->attr_obj, &ctx->affinity );
      break;
    }

    case CPthreadReqGetattrNp_Post_Affinity_NA:
      break;
  }
}

static void CPthreadReqGetattrNp_Setup( CPthreadReqGetattrNp_Context *ctx )
{
  uint32_t cpu_index;

  ctx->runner_id = rtems_task_self();
  SetSelfPriority( PRIO_NORMAL );
  ctx->deleted_id = CreateTask( "DELE", PRIO_LOW );
  DeleteTask( ctx->deleted_id );
  T_rsc_success( rtems_scheduler_get_maximum_priority(
    GetSelfScheduler(),
    &ctx->maximum_priority
  ) );
  T_rsc_success( rtems_semaphore_create(
    rtems_build_name( 'M', 'U', 'T', 'X' ),
    1,
    RTEMS_BINARY_SEMAPHORE | RTEMS_PRIORITY | RTEMS_PRIORITY_CEILING,
    PRIO_VERY_HIGH,
    &ctx->mutex_id
  ) );
  CPU_ZERO( &ctx->online );

  for (
    cpu_index = 0; cpu_index < rtems_scheduler_get_processor_maximum();
    ++cpu_index
  ) {
    rtems_id id;

    if (
      rtems_scheduler_ident_by_processor( cpu_index, &id ) == RTEMS_SUCCESSFUL
    ) {
      CPU_SET( (int) cpu_index, &ctx->online );
    }
  }
}

static void CPthreadReqGetattrNp_Setup_Wrap( void *arg )
{
  CPthreadReqGetattrNp_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CPthreadReqGetattrNp_Setup( ctx );
}

static void CPthreadReqGetattrNp_Teardown( CPthreadReqGetattrNp_Context *ctx )
{
  DeleteMutex( ctx->mutex_id );
  RestoreRunnerPriority();
}

static void CPthreadReqGetattrNp_Teardown_Wrap( void *arg )
{
  CPthreadReqGetattrNp_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CPthreadReqGetattrNp_Teardown( ctx );
}

static void CPthreadReqGetattrNp_Prepare( CPthreadReqGetattrNp_Context *ctx )
{
  ctx->detached = false;
  ctx->raise_priority = false;
  ctx->inherit = false;
  ctx->policy = SCHED_FIFO;
  ctx->priority = PRIO_HIGH;
  ctx->storage = storage_small;
  ctx->storage_size = sizeof( storage_small );
  ctx->task_id = 0;
  ctx->status = -1;
}

static void CPthreadReqGetattrNp_Action( CPthreadReqGetattrNp_Context *ctx )
{
  if ( ctx->thread_kind != THREAD_INVALID ) {
    CreateThread( ctx );

    T_rsc_success( rtems_task_set_affinity(
      ctx->task_id,
      sizeof( ctx->affinity ),
      &ctx->affinity
    ) );

    SetPriority( ctx->task_id, ctx->priority );

    if ( ctx->detached ) {
      T_eno_success( pthread_detach( (pthread_t) ctx->task_id ) );
    }

    if ( ctx->thread_kind == THREAD_OTHER ) {
      ctx->thread = (pthread_t) ctx->task_id;
      ctx->status = pthread_getattr_np( ctx->thread, ctx->attr );
    } else {
      SendEvents( ctx->task_id, EVENT_CALL );
      (void) ReceiveAllEvents( EVENT_READY );
    }
  } else {
    ctx->status = pthread_getattr_np( ctx->thread, ctx->attr );
  }
}

static void CPthreadReqGetattrNp_Cleanup( CPthreadReqGetattrNp_Context *ctx )
{
  if ( ctx->task_id != 0 ) {
    SendEvents( ctx->task_id, EVENT_RELEASE );
    (void) ReceiveAllEvents( EVENT_READY );
    DeleteTask( ctx->task_id );
  }
}

/* clang-format off */

static const CPthreadReqGetattrNp_Entry
CPthreadReqGetattrNp_Entries[] = {
  { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_NA,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_NA,
    CPthreadReqGetattrNp_Post_StackAddr_NA,
    CPthreadReqGetattrNp_Post_StackSize_NA,
    CPthreadReqGetattrNp_Post_DetachState_NA,
    CPthreadReqGetattrNp_Post_InheritSched_NA,
    CPthreadReqGetattrNp_Post_Policy_NA, CPthreadReqGetattrNp_Post_Priority_NA,
    CPthreadReqGetattrNp_Post_Scope_NA, CPthreadReqGetattrNp_Post_GuardSize_NA,
    CPthreadReqGetattrNp_Post_Affinity_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Joinable,
    CPthreadReqGetattrNp_Post_InheritSched_Explicit,
    CPthreadReqGetattrNp_Post_Policy_Fifo,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Joinable,
    CPthreadReqGetattrNp_Post_InheritSched_Explicit,
    CPthreadReqGetattrNp_Post_Policy_Other,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Joinable,
    CPthreadReqGetattrNp_Post_InheritSched_Explicit,
    CPthreadReqGetattrNp_Post_Policy_RR,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Joinable,
    CPthreadReqGetattrNp_Post_InheritSched_Inherit,
    CPthreadReqGetattrNp_Post_Policy_Fifo,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Joinable,
    CPthreadReqGetattrNp_Post_InheritSched_Inherit,
    CPthreadReqGetattrNp_Post_Policy_Other,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Joinable,
    CPthreadReqGetattrNp_Post_InheritSched_Inherit,
    CPthreadReqGetattrNp_Post_Policy_RR,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Detached,
    CPthreadReqGetattrNp_Post_InheritSched_Explicit,
    CPthreadReqGetattrNp_Post_Policy_Fifo,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Detached,
    CPthreadReqGetattrNp_Post_InheritSched_Explicit,
    CPthreadReqGetattrNp_Post_Policy_Other,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Detached,
    CPthreadReqGetattrNp_Post_InheritSched_Explicit,
    CPthreadReqGetattrNp_Post_Policy_RR,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Detached,
    CPthreadReqGetattrNp_Post_InheritSched_Inherit,
    CPthreadReqGetattrNp_Post_Policy_Fifo,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Detached,
    CPthreadReqGetattrNp_Post_InheritSched_Inherit,
    CPthreadReqGetattrNp_Post_Policy_Other,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CPthreadReqGetattrNp_Post_Status_Ok,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_Yes,
    CPthreadReqGetattrNp_Post_StackAddr_Begin,
    CPthreadReqGetattrNp_Post_StackSize_Size,
    CPthreadReqGetattrNp_Post_DetachState_Detached,
    CPthreadReqGetattrNp_Post_InheritSched_Inherit,
    CPthreadReqGetattrNp_Post_Policy_RR,
    CPthreadReqGetattrNp_Post_Priority_Real,
    CPthreadReqGetattrNp_Post_Scope_Process,
    CPthreadReqGetattrNp_Post_GuardSize_Zero,
    CPthreadReqGetattrNp_Post_Affinity_Thread },
  { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, CPthreadReqGetattrNp_Post_Status_Inval,
    CPthreadReqGetattrNp_Post_Object_NA,
    CPthreadReqGetattrNp_Post_Initialized_NA,
    CPthreadReqGetattrNp_Post_StackAddr_NA,
    CPthreadReqGetattrNp_Post_StackSize_NA,
    CPthreadReqGetattrNp_Post_DetachState_NA,
    CPthreadReqGetattrNp_Post_InheritSched_NA,
    CPthreadReqGetattrNp_Post_Policy_NA, CPthreadReqGetattrNp_Post_Priority_NA,
    CPthreadReqGetattrNp_Post_Scope_NA, CPthreadReqGetattrNp_Post_GuardSize_NA,
    CPthreadReqGetattrNp_Post_Affinity_NA },
  { 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, CPthreadReqGetattrNp_Post_Status_Srch,
    CPthreadReqGetattrNp_Post_Object_Zero,
    CPthreadReqGetattrNp_Post_Initialized_NA,
    CPthreadReqGetattrNp_Post_StackAddr_NA,
    CPthreadReqGetattrNp_Post_StackSize_NA,
    CPthreadReqGetattrNp_Post_DetachState_NA,
    CPthreadReqGetattrNp_Post_InheritSched_NA,
    CPthreadReqGetattrNp_Post_Policy_NA, CPthreadReqGetattrNp_Post_Priority_NA,
    CPthreadReqGetattrNp_Post_Scope_NA, CPthreadReqGetattrNp_Post_GuardSize_NA,
    CPthreadReqGetattrNp_Post_Affinity_NA }
};

static const uint8_t
CPthreadReqGetattrNp_Map[] = {
  1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12,
  1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7, 8, 8, 9, 9, 10, 10, 11, 11, 12, 12,
  14, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 13, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/* clang-format on */

static size_t CPthreadReqGetattrNp_Scope( void *arg, char *buf, size_t n )
{
  CPthreadReqGetattrNp_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    size_t pcd[ 9 ];
    size_t i;

    for ( i = 0; i < 9; ++i ) {
      pcd[ i ] = CPthreadReqGetattrNp_PreRepOffset[ i ][ ctx->Map.pcs[ i ] ] +
                 CPthreadReqGetattrNp_GetRepresentative( ctx, i );
    }

    return T_get_scope( CPthreadReqGetattrNp_PreDesc, buf, n, pcd );
  }

  return 0;
}

static T_fixture CPthreadReqGetattrNp_Fixture = {
  .setup = CPthreadReqGetattrNp_Setup_Wrap,
  .stop = NULL,
  .teardown = CPthreadReqGetattrNp_Teardown_Wrap,
  .scope = CPthreadReqGetattrNp_Scope,
  .initial_context = &CPthreadReqGetattrNp_Instance
};

static inline CPthreadReqGetattrNp_Entry CPthreadReqGetattrNp_PopEntry(
  CPthreadReqGetattrNp_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return CPthreadReqGetattrNp_Entries[ CPthreadReqGetattrNp_Map[ index ] ];
}

static void CPthreadReqGetattrNp_SetPreConditionStates(
  CPthreadReqGetattrNp_Context *ctx
)
{
  ctx->Map.pcs[ 0 ] = ctx->Map.pci[ 0 ];
  ctx->Map.pcs[ 1 ] = ctx->Map.pci[ 1 ];

  if ( ctx->Map.entry.Pre_DetachState_NA ) {
    ctx->Map.pcs[ 2 ] = CPthreadReqGetattrNp_Pre_DetachState_NA;
  } else {
    ctx->Map.pcs[ 2 ] = ctx->Map.pci[ 2 ];
  }

  if ( ctx->Map.entry.Pre_InheritSched_NA ) {
    ctx->Map.pcs[ 3 ] = CPthreadReqGetattrNp_Pre_InheritSched_NA;
  } else {
    ctx->Map.pcs[ 3 ] = ctx->Map.pci[ 3 ];
  }

  if ( ctx->Map.entry.Pre_Policy_NA ) {
    ctx->Map.pcs[ 4 ] = CPthreadReqGetattrNp_Pre_Policy_NA;
  } else {
    ctx->Map.pcs[ 4 ] = ctx->Map.pci[ 4 ];
  }

  if ( ctx->Map.entry.Pre_Priority_NA ) {
    ctx->Map.pcs[ 5 ] = CPthreadReqGetattrNp_Pre_Priority_NA;
  } else {
    ctx->Map.pcs[ 5 ] = ctx->Map.pci[ 5 ];
  }

  if ( ctx->Map.entry.Pre_CurrentPriority_NA ) {
    ctx->Map.pcs[ 6 ] = CPthreadReqGetattrNp_Pre_CurrentPriority_NA;
  } else {
    ctx->Map.pcs[ 6 ] = ctx->Map.pci[ 6 ];
  }

  if ( ctx->Map.entry.Pre_Stack_NA ) {
    ctx->Map.pcs[ 7 ] = CPthreadReqGetattrNp_Pre_Stack_NA;
  } else {
    ctx->Map.pcs[ 7 ] = ctx->Map.pci[ 7 ];
  }

  if ( ctx->Map.entry.Pre_Affinity_NA ) {
    ctx->Map.pcs[ 8 ] = CPthreadReqGetattrNp_Pre_Affinity_NA;
  } else {
    ctx->Map.pcs[ 8 ] = ctx->Map.pci[ 8 ];
  }
}

static void CPthreadReqGetattrNp_TestVariant(
  CPthreadReqGetattrNp_Context *ctx
)
{
  CPthreadReqGetattrNp_Pre_Attr_Prepare( ctx, ctx->Map.pcs[ 0 ] );
  CPthreadReqGetattrNp_Pre_Thread_Prepare( ctx, ctx->Map.pcs[ 1 ] );
  CPthreadReqGetattrNp_Pre_DetachState_Prepare( ctx, ctx->Map.pcs[ 2 ] );
  CPthreadReqGetattrNp_Pre_InheritSched_Prepare( ctx, ctx->Map.pcs[ 3 ] );
  CPthreadReqGetattrNp_Pre_Policy_Prepare( ctx, ctx->Map.pcs[ 4 ] );
  CPthreadReqGetattrNp_Pre_Priority_Prepare( ctx, ctx->Map.pcs[ 5 ] );
  CPthreadReqGetattrNp_Pre_CurrentPriority_Prepare( ctx, ctx->Map.pcs[ 6 ] );
  CPthreadReqGetattrNp_Pre_Stack_Prepare( ctx, ctx->Map.pcs[ 7 ] );
  CPthreadReqGetattrNp_Pre_Affinity_Prepare( ctx, ctx->Map.pcs[ 8 ] );

  if ( ctx->Map.skip_rep ) {
    return;
  }

  CPthreadReqGetattrNp_Action( ctx );
  CPthreadReqGetattrNp_Post_Status_Check( ctx, ctx->Map.entry.Post_Status );
  CPthreadReqGetattrNp_Post_Object_Check( ctx, ctx->Map.entry.Post_Object );
  CPthreadReqGetattrNp_Post_Initialized_Check(
    ctx,
    ctx->Map.entry.Post_Initialized
  );
  CPthreadReqGetattrNp_Post_StackAddr_Check(
    ctx,
    ctx->Map.entry.Post_StackAddr
  );
  CPthreadReqGetattrNp_Post_StackSize_Check(
    ctx,
    ctx->Map.entry.Post_StackSize
  );
  CPthreadReqGetattrNp_Post_DetachState_Check(
    ctx,
    ctx->Map.entry.Post_DetachState
  );
  CPthreadReqGetattrNp_Post_InheritSched_Check(
    ctx,
    ctx->Map.entry.Post_InheritSched
  );
  CPthreadReqGetattrNp_Post_Policy_Check( ctx, ctx->Map.entry.Post_Policy );
  CPthreadReqGetattrNp_Post_Priority_Check(
    ctx,
    ctx->Map.entry.Post_Priority
  );
  CPthreadReqGetattrNp_Post_Scope_Check( ctx, ctx->Map.entry.Post_Scope );
  CPthreadReqGetattrNp_Post_GuardSize_Check(
    ctx,
    ctx->Map.entry.Post_GuardSize
  );
  CPthreadReqGetattrNp_Post_Affinity_Check(
    ctx,
    ctx->Map.entry.Post_Affinity
  );
}

/**
 * @fn void T_case_body_CPthreadReqGetattrNp( void )
 */
T_TEST_CASE_FIXTURE( CPthreadReqGetattrNp, &CPthreadReqGetattrNp_Fixture )
{
  CPthreadReqGetattrNp_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;
  CPthreadReqGetattrNp_ResetRepresentatives( ctx );

  for (
    ctx->Map.pci[ 0 ] = CPthreadReqGetattrNp_Pre_Attr_Obj;
    ctx->Map.pci[ 0 ] < CPthreadReqGetattrNp_Pre_Attr_NA;
    ++ctx->Map.pci[ 0 ]
  ) {
    for (
      ctx->Map.pci[ 1 ] = CPthreadReqGetattrNp_Pre_Thread_Executing;
      ctx->Map.pci[ 1 ] < CPthreadReqGetattrNp_Pre_Thread_NA;
      ++ctx->Map.pci[ 1 ]
    ) {
      for (
        ctx->Map.pci[ 2 ] = CPthreadReqGetattrNp_Pre_DetachState_Joinable;
        ctx->Map.pci[ 2 ] < CPthreadReqGetattrNp_Pre_DetachState_NA;
        ++ctx->Map.pci[ 2 ]
      ) {
        for (
          ctx->Map.pci[ 3 ] = CPthreadReqGetattrNp_Pre_InheritSched_Explicit;
          ctx->Map.pci[ 3 ] < CPthreadReqGetattrNp_Pre_InheritSched_NA;
          ++ctx->Map.pci[ 3 ]
        ) {
          for (
            ctx->Map.pci[ 4 ] = CPthreadReqGetattrNp_Pre_Policy_Fifo;
            ctx->Map.pci[ 4 ] < CPthreadReqGetattrNp_Pre_Policy_NA;
            ++ctx->Map.pci[ 4 ]
          ) {
            for (
              ctx->Map.pci[ 5 ] = CPthreadReqGetattrNp_Pre_Priority_Any;
              ctx->Map.pci[ 5 ] < CPthreadReqGetattrNp_Pre_Priority_NA;
              ++ctx->Map.pci[ 5 ]
            ) {
              for (
                ctx->Map.pci[ 6 ] =
                  CPthreadReqGetattrNp_Pre_CurrentPriority_Real;
                ctx->Map.pci[ 6 ] <
                CPthreadReqGetattrNp_Pre_CurrentPriority_NA;
                ++ctx->Map.pci[ 6 ]
              ) {
                for (
                  ctx->Map.pci[ 7 ] = CPthreadReqGetattrNp_Pre_Stack_Any;
                  ctx->Map.pci[ 7 ] < CPthreadReqGetattrNp_Pre_Stack_NA;
                  ++ctx->Map.pci[ 7 ]
                ) {
                  for (
                    ctx->Map.pci[ 8 ] = CPthreadReqGetattrNp_Pre_Affinity_Any;
                    ctx->Map.pci[ 8 ] < CPthreadReqGetattrNp_Pre_Affinity_NA;
                    ++ctx->Map.pci[ 8 ]
                  ) {
                    ctx->Map.entry = CPthreadReqGetattrNp_PopEntry( ctx );

                    if ( ctx->Map.entry.Skip ) {
                      continue;
                    }

                    CPthreadReqGetattrNp_SetPreConditionStates( ctx );

                    for (
                      ctx->Map.rep = 0;
                      ctx->Map.rep <
                      CPthreadReqGetattrNp_GetRepresentativeCount( ctx );
                      ++ctx->Map.rep
                    ) {
                      ctx->Map.skip_rep = false;
                      CPthreadReqGetattrNp_Prepare( ctx );
                      CPthreadReqGetattrNp_TestVariant( ctx );
                      CPthreadReqGetattrNp_Cleanup( ctx );

                      CPthreadReqGetattrNp_MarkRepresentatives( ctx );
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }

  CPthreadReqGetattrNp_CheckRepresentatives( ctx );
}

/** @} */
