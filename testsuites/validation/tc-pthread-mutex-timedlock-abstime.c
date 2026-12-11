/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup CPthreadReqMutexTimedlockAbstime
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

#include <errno.h>
#include <pthread.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <rtems/posix/muteximpl.h>
#include <rtems/score/threadimpl.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup CPthreadReqMutexTimedlockAbstime \
 *   spec:/c/pthread/req/mutex-timedlock-abstime
 *
 * @ingroup TestsuitesValidationNoClock2
 *
 * @brief Tests the action requirement of pthread_mutex_timedlock().
 *
 * @{
 */

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Pre_Owner_None,
  CPthreadReqMutexTimedlockAbstime_Pre_Owner_Other,
  CPthreadReqMutexTimedlockAbstime_Pre_Owner_NA
} CPthreadReqMutexTimedlockAbstime_Pre_Owner;

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Pre_Abstime_Valid,
  CPthreadReqMutexTimedlockAbstime_Pre_Abstime_Null,
  CPthreadReqMutexTimedlockAbstime_Pre_Abstime_NA
} CPthreadReqMutexTimedlockAbstime_Pre_Abstime;

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Zero,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Max,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Negative,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_TooLarge,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_NA
} CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec;

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Negative,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Past,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Future,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_FarFuture,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_NA
} CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec;

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Post_Status_Ok,
  CPthreadReqMutexTimedlockAbstime_Post_Status_Inval,
  CPthreadReqMutexTimedlockAbstime_Post_Status_TimedOut,
  CPthreadReqMutexTimedlockAbstime_Post_Status_NA
} CPthreadReqMutexTimedlockAbstime_Post_Status;

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Post_Owner_Caller,
  CPthreadReqMutexTimedlockAbstime_Post_Owner_Other,
  CPthreadReqMutexTimedlockAbstime_Post_Owner_NA
} CPthreadReqMutexTimedlockAbstime_Post_Owner;

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Post_Wait_Yes,
  CPthreadReqMutexTimedlockAbstime_Post_Wait_No,
  CPthreadReqMutexTimedlockAbstime_Post_Wait_NA
} CPthreadReqMutexTimedlockAbstime_Post_Wait;

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Post_Timer_Realtime,
  CPthreadReqMutexTimedlockAbstime_Post_Timer_Inactive,
  CPthreadReqMutexTimedlockAbstime_Post_Timer_NA
} CPthreadReqMutexTimedlockAbstime_Post_Timer;

typedef enum {
  CPthreadReqMutexTimedlockAbstime_Post_Expire_Last,
  CPthreadReqMutexTimedlockAbstime_Post_Expire_Absolute,
  CPthreadReqMutexTimedlockAbstime_Post_Expire_NA
} CPthreadReqMutexTimedlockAbstime_Post_Expire;

typedef struct {
  uint16_t Skip : 1;
  uint16_t Pre_Owner_NA : 1;
  uint16_t Pre_Abstime_NA : 1;
  uint16_t Pre_AbstimeNsec_NA : 1;
  uint16_t Pre_AbstimeSec_NA : 1;
  uint16_t Post_Status : 2;
  uint16_t Post_Owner : 2;
  uint16_t Post_Wait : 2;
  uint16_t Post_Timer : 2;
  uint16_t Post_Expire : 2;
} CPthreadReqMutexTimedlockAbstime_Entry;

/**
 * @brief Test context for spec:/c/pthread/req/mutex-timedlock-abstime test
 *   case.
 */
typedef struct {
  /**
   * @brief This member contains the mutex object.
   */
  pthread_mutex_t mutex_obj;

  /**
   * @brief This member contains the identifier of the worker task which calls
   *   pthread_mutex_timedlock().
   */
  rtems_id worker_id;

  /**
   * @brief This member provides the object referenced by the `abstime`
   *   parameter.
   */
  struct timespec abstime_obj;

  /**
   * @brief This member specifies the `abstime` parameter of the call.
   */
  const struct timespec *abstime;

  /**
   * @brief This member contains the return value of the call.
   */
  int status;

  /**
   * @brief If this member is true, then the pthread_mutex_timedlock() call
   *   returned.
   */
  bool done;

  /**
   * @brief This member is true, if the runner owns the mutex.
   */
  bool owner_other;

  /**
   * @brief If this member is true, then the worker task unlocks the mutex at
   *   its next resume.
   */
  bool release;

  /**
   * @brief This member contains the timer information of the worker task.
   */
  TaskTimerInfo timer_info;

  /**
   * @brief This member contains the thread control block of the runner.
   */
  const rtems_tcb *runner;

  struct {
    /**
     * @brief This member defines the pre-condition indices for the next
     *   action.
     */
    size_t pci[ 4 ];

    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 4 ];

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
    CPthreadReqMutexTimedlockAbstime_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} CPthreadReqMutexTimedlockAbstime_Context;

static CPthreadReqMutexTimedlockAbstime_Context
  CPthreadReqMutexTimedlockAbstime_Instance;

static const char *const CPthreadReqMutexTimedlockAbstime_PreDesc_Owner[] =
  { "None", "Other", "NA" };

static const char *const CPthreadReqMutexTimedlockAbstime_PreDesc_Abstime[] =
  { "Valid", "Null", "NA" };

static const char *const
  CPthreadReqMutexTimedlockAbstime_PreDesc_AbstimeNsec[] =
    { "Zero", "Max", "Negative", "TooLarge", "NA" };

static const char *const
  CPthreadReqMutexTimedlockAbstime_PreDesc_AbstimeSec[] =
    { "Negative", "Past", "Future", "FarFuture", "NA" };

static const char *const *const CPthreadReqMutexTimedlockAbstime_PreDesc[] = {
  CPthreadReqMutexTimedlockAbstime_PreDesc_Owner,
  CPthreadReqMutexTimedlockAbstime_PreDesc_Abstime,
  CPthreadReqMutexTimedlockAbstime_PreDesc_AbstimeNsec,
  CPthreadReqMutexTimedlockAbstime_PreDesc_AbstimeSec,
  NULL
};

typedef CPthreadReqMutexTimedlockAbstime_Context Context;

static const rtems_tcb *GetOwner( const Context *ctx )
{
  /* The POSIX mutex control is the implementation of pthread_mutex_t */
  return _POSIX_Mutex_Get_owner(
    (const POSIX_Mutex_Control *) &ctx->mutex_obj
  );
}

static void Worker( rtems_task_argument arg )
{
  Context *ctx;

  ctx = (Context *) arg;

  while ( true ) {
    SuspendSelf();

    if ( ctx->release ) {
      ctx->release = false;
      T_eq_int( pthread_mutex_unlock( &ctx->mutex_obj ), 0 );
    } else {
      ctx->status = pthread_mutex_timedlock( &ctx->mutex_obj, ctx->abstime );
      ctx->done = true;
    }
  }
}

static void CPthreadReqMutexTimedlockAbstime_Pre_Owner_Prepare(
  CPthreadReqMutexTimedlockAbstime_Context  *ctx,
  CPthreadReqMutexTimedlockAbstime_Pre_Owner state
)
{
  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Pre_Owner_None: {
      /*
       * While the mutex has no owner.
       */
      ctx->owner_other = false;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_Owner_Other: {
      /*
       * While the owner of the mutex is a thread other than the calling
       * thread.
       */
      ctx->owner_other = true;
      T_eq_int( pthread_mutex_lock( &ctx->mutex_obj ), 0 );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_Owner_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Pre_Abstime_Prepare(
  CPthreadReqMutexTimedlockAbstime_Context    *ctx,
  CPthreadReqMutexTimedlockAbstime_Pre_Abstime state
)
{
  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Pre_Abstime_Valid: {
      /*
       * While the `abstime` parameter references an object of type struct
       * timespec.
       */
      ctx->abstime = &ctx->abstime_obj;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_Abstime_Null: {
      /*
       * While the `abstime` parameter is NULL.
       */
      ctx->abstime = NULL;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_Abstime_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Prepare(
  CPthreadReqMutexTimedlockAbstime_Context        *ctx,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec state
)
{
  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Zero: {
      /*
       * While the `tv_nsec` member of the object referenced by the `abstime`
       * parameter is zero.
       */
      ctx->abstime_obj.tv_nsec = 0;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Max: {
      /*
       * While the `tv_nsec` member of the object referenced by the `abstime`
       * parameter is 999999999.
       */
      ctx->abstime_obj.tv_nsec = 999999999;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Negative: {
      /*
       * While the `tv_nsec` member of the object referenced by the `abstime`
       * parameter is minus one.
       */
      ctx->abstime_obj.tv_nsec = -1;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_TooLarge: {
      /*
       * While the `tv_nsec` member of the object referenced by the `abstime`
       * parameter is 1000000000.
       */
      ctx->abstime_obj.tv_nsec = 1000000000;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Prepare(
  CPthreadReqMutexTimedlockAbstime_Context       *ctx,
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec state
)
{
  struct timespec now;

  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Negative: {
      /*
       * While the `tv_sec` member of the object referenced by the `abstime`
       * parameter is negative.
       */
      ctx->abstime_obj.tv_sec = -1;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Past: {
      /*
       * While the `tv_sec` member of the object referenced by the `abstime`
       * parameter is greater than or equal to zero and less than the current
       * time of the CLOCK_REALTIME in seconds.
       */
      ctx->abstime_obj.tv_sec = 0;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Future: {
      /*
       * While the `tv_sec` member of the object referenced by the `abstime`
       * parameter is greater than the current time of the CLOCK_REALTIME in
       * seconds and specifies a time point which is within the implementation
       * limits.
       */
      T_eq_int( clock_gettime( CLOCK_REALTIME, &now ), 0 );
      ctx->abstime_obj.tv_sec = now.tv_sec + 1;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_FarFuture: {
      /*
       * While the `tv_sec` member of the object referenced by the `abstime`
       * parameter specifies a time point which is past the implementation
       * limit.
       */
      ctx->abstime_obj.tv_sec = INT64_MAX;
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Post_Status_Check(
  CPthreadReqMutexTimedlockAbstime_Context    *ctx,
  CPthreadReqMutexTimedlockAbstime_Post_Status state
)
{
  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Post_Status_Ok: {
      /*
       * The return value of pthread_mutex_timedlock() shall be zero.
       */
      T_eq_int( ctx->status, 0 );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Status_Inval: {
      /*
       * The return value of pthread_mutex_timedlock() shall be EINVAL.
       */
      T_eq_int( ctx->status, EINVAL );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Status_TimedOut: {
      /*
       * The return value of pthread_mutex_timedlock() shall be ETIMEDOUT.
       */
      T_eq_int( ctx->status, ETIMEDOUT );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Status_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Post_Owner_Check(
  CPthreadReqMutexTimedlockAbstime_Context   *ctx,
  CPthreadReqMutexTimedlockAbstime_Post_Owner state
)
{
  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Post_Owner_Caller: {
      /*
       * The owner of the mutex shall be the calling thread.
       */
      T_eq_ptr( GetOwner( ctx ), GetThread( ctx->worker_id ) );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Owner_Other: {
      /*
       * The owner of the mutex shall be the other thread.
       */
      T_eq_ptr( GetOwner( ctx ), ctx->runner );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Owner_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Post_Wait_Check(
  CPthreadReqMutexTimedlockAbstime_Context  *ctx,
  CPthreadReqMutexTimedlockAbstime_Post_Wait state
)
{
  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Post_Wait_Yes: {
      /*
       * The calling thread shall wait to seize the mutex.
       */
      T_false( ctx->done );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Wait_No: {
      /*
       * The pthread_mutex_timedlock() call shall return.
       */
      T_true( ctx->done );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Wait_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Post_Timer_Check(
  CPthreadReqMutexTimedlockAbstime_Context   *ctx,
  CPthreadReqMutexTimedlockAbstime_Post_Timer state
)
{
  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Post_Timer_Realtime: {
      /*
       * The timer of the calling thread shall be active using the
       * CLOCK_REALTIME.
       */
      T_eq_int( ctx->timer_info.state, TASK_TIMER_REALTIME );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Timer_Inactive: {
      /*
       * The timer of the calling thread shall be inactive.
       */
      T_eq_int( ctx->timer_info.state, TASK_TIMER_INACTIVE );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Timer_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Post_Expire_Check(
  CPthreadReqMutexTimedlockAbstime_Context    *ctx,
  CPthreadReqMutexTimedlockAbstime_Post_Expire state
)
{
  switch ( state ) {
    case CPthreadReqMutexTimedlockAbstime_Post_Expire_Last: {
      /*
       * The timer of the calling thread shall expire at the last valid time
       * point of the CLOCK_REALTIME.
       */
      T_eq_u64( ctx->timer_info.expire_ticks, 0xffffffffffffffff );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Expire_Absolute: {
      /*
       * The timer of the calling thread shall expire at the time point
       * specified by the `abstime` parameter.
       */
      T_eq_i64(
        ctx->timer_info.expire_timespec.tv_sec,
        ctx->abstime_obj.tv_sec
      );
      T_eq_long(
        ctx->timer_info.expire_timespec.tv_nsec,
        ctx->abstime_obj.tv_nsec
      );
      break;
    }

    case CPthreadReqMutexTimedlockAbstime_Post_Expire_NA:
      break;
  }
}

static void CPthreadReqMutexTimedlockAbstime_Setup(
  CPthreadReqMutexTimedlockAbstime_Context *ctx
)
{
  memset( ctx, 0, sizeof( *ctx ) );
  SetSelfPriority( PRIO_NORMAL );
  ctx->runner = _Thread_Get_executing();
  ctx->worker_id = CreateTask( "WORK", PRIO_HIGH );
  StartTask( ctx->worker_id, Worker, ctx );
  WaitForExecutionStop( ctx->worker_id );
}

static void CPthreadReqMutexTimedlockAbstime_Setup_Wrap( void *arg )
{
  CPthreadReqMutexTimedlockAbstime_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CPthreadReqMutexTimedlockAbstime_Setup( ctx );
}

static void CPthreadReqMutexTimedlockAbstime_Teardown(
  CPthreadReqMutexTimedlockAbstime_Context *ctx
)
{
  DeleteTask( ctx->worker_id );
  RestoreRunnerPriority();
}

static void CPthreadReqMutexTimedlockAbstime_Teardown_Wrap( void *arg )
{
  CPthreadReqMutexTimedlockAbstime_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CPthreadReqMutexTimedlockAbstime_Teardown( ctx );
}

static void CPthreadReqMutexTimedlockAbstime_Prepare(
  CPthreadReqMutexTimedlockAbstime_Context *ctx
)
{
  ctx->abstime = NULL;
  ctx->done = false;
  ctx->release = false;
  ctx->status = -1;
  T_eq_int( pthread_mutex_init( &ctx->mutex_obj, NULL ), 0 );
}

static void CPthreadReqMutexTimedlockAbstime_Action(
  CPthreadReqMutexTimedlockAbstime_Context *ctx
)
{
  ResumeTask( ctx->worker_id );
  WaitForExecutionStop( ctx->worker_id );
  GetTaskTimerInfo( ctx->worker_id, &ctx->timer_info );
}

static void CPthreadReqMutexTimedlockAbstime_Cleanup(
  CPthreadReqMutexTimedlockAbstime_Context *ctx
)
{
  if ( ctx->owner_other ) {
    /* The unlock ends a wait of the worker */
    T_eq_int( pthread_mutex_unlock( &ctx->mutex_obj ), 0 );
    WaitForExecutionStop( ctx->worker_id );
  }

  T_true( ctx->done );

  if ( ctx->status == 0 ) {
    ctx->release = true;
    ResumeTask( ctx->worker_id );
    WaitForExecutionStop( ctx->worker_id );
    T_false( ctx->release );
  }

  T_eq_int( pthread_mutex_destroy( &ctx->mutex_obj ), 0 );
}

/* clang-format off */

static const CPthreadReqMutexTimedlockAbstime_Entry
CPthreadReqMutexTimedlockAbstime_Entries[] = {
  { 1, 0, 0, 0, 0, CPthreadReqMutexTimedlockAbstime_Post_Status_NA,
    CPthreadReqMutexTimedlockAbstime_Post_Owner_NA,
    CPthreadReqMutexTimedlockAbstime_Post_Wait_NA,
    CPthreadReqMutexTimedlockAbstime_Post_Timer_NA,
    CPthreadReqMutexTimedlockAbstime_Post_Expire_NA },
  { 0, 0, 0, 0, 0, CPthreadReqMutexTimedlockAbstime_Post_Status_Ok,
    CPthreadReqMutexTimedlockAbstime_Post_Owner_Caller,
    CPthreadReqMutexTimedlockAbstime_Post_Wait_No,
    CPthreadReqMutexTimedlockAbstime_Post_Timer_Inactive,
    CPthreadReqMutexTimedlockAbstime_Post_Expire_NA },
  { 0, 0, 0, 0, 0, CPthreadReqMutexTimedlockAbstime_Post_Status_Inval,
    CPthreadReqMutexTimedlockAbstime_Post_Owner_Other,
    CPthreadReqMutexTimedlockAbstime_Post_Wait_No,
    CPthreadReqMutexTimedlockAbstime_Post_Timer_Inactive,
    CPthreadReqMutexTimedlockAbstime_Post_Expire_NA },
  { 0, 0, 0, 0, 0, CPthreadReqMutexTimedlockAbstime_Post_Status_TimedOut,
    CPthreadReqMutexTimedlockAbstime_Post_Owner_Other,
    CPthreadReqMutexTimedlockAbstime_Post_Wait_No,
    CPthreadReqMutexTimedlockAbstime_Post_Timer_Inactive,
    CPthreadReqMutexTimedlockAbstime_Post_Expire_NA },
  { 0, 0, 0, 0, 0, CPthreadReqMutexTimedlockAbstime_Post_Status_NA,
    CPthreadReqMutexTimedlockAbstime_Post_Owner_Other,
    CPthreadReqMutexTimedlockAbstime_Post_Wait_Yes,
    CPthreadReqMutexTimedlockAbstime_Post_Timer_Realtime,
    CPthreadReqMutexTimedlockAbstime_Post_Expire_Absolute },
  { 0, 0, 0, 0, 0, CPthreadReqMutexTimedlockAbstime_Post_Status_NA,
    CPthreadReqMutexTimedlockAbstime_Post_Owner_Other,
    CPthreadReqMutexTimedlockAbstime_Post_Wait_Yes,
    CPthreadReqMutexTimedlockAbstime_Post_Timer_Realtime,
    CPthreadReqMutexTimedlockAbstime_Post_Expire_Last },
  { 0, 0, 0, 1, 1, CPthreadReqMutexTimedlockAbstime_Post_Status_Ok,
    CPthreadReqMutexTimedlockAbstime_Post_Owner_Caller,
    CPthreadReqMutexTimedlockAbstime_Post_Wait_No,
    CPthreadReqMutexTimedlockAbstime_Post_Timer_Inactive,
    CPthreadReqMutexTimedlockAbstime_Post_Expire_NA },
  { 0, 0, 0, 1, 1, CPthreadReqMutexTimedlockAbstime_Post_Status_Inval,
    CPthreadReqMutexTimedlockAbstime_Post_Owner_Other,
    CPthreadReqMutexTimedlockAbstime_Post_Wait_No,
    CPthreadReqMutexTimedlockAbstime_Post_Timer_Inactive,
    CPthreadReqMutexTimedlockAbstime_Post_Expire_NA }
};

static const uint8_t
CPthreadReqMutexTimedlockAbstime_Map[] = {
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 3, 3, 4, 5, 3, 3, 4, 5, 2, 2, 2, 2, 2, 2, 2, 2, 7, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/* clang-format on */

static size_t CPthreadReqMutexTimedlockAbstime_Scope(
  void  *arg,
  char  *buf,
  size_t n
)
{
  CPthreadReqMutexTimedlockAbstime_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope(
      CPthreadReqMutexTimedlockAbstime_PreDesc,
      buf,
      n,
      ctx->Map.pcs
    );
  }

  return 0;
}

static T_fixture CPthreadReqMutexTimedlockAbstime_Fixture = {
  .setup = CPthreadReqMutexTimedlockAbstime_Setup_Wrap,
  .stop = NULL,
  .teardown = CPthreadReqMutexTimedlockAbstime_Teardown_Wrap,
  .scope = CPthreadReqMutexTimedlockAbstime_Scope,
  .initial_context = &CPthreadReqMutexTimedlockAbstime_Instance
};

static inline CPthreadReqMutexTimedlockAbstime_Entry
CPthreadReqMutexTimedlockAbstime_PopEntry(
  CPthreadReqMutexTimedlockAbstime_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return CPthreadReqMutexTimedlockAbstime_Entries
    [ CPthreadReqMutexTimedlockAbstime_Map[ index ] ];
}

static void CPthreadReqMutexTimedlockAbstime_SetPreConditionStates(
  CPthreadReqMutexTimedlockAbstime_Context *ctx
)
{
  ctx->Map.pcs[ 0 ] = ctx->Map.pci[ 0 ];
  ctx->Map.pcs[ 1 ] = ctx->Map.pci[ 1 ];

  if ( ctx->Map.entry.Pre_AbstimeNsec_NA ) {
    ctx->Map.pcs[ 2 ] = CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_NA;
  } else {
    ctx->Map.pcs[ 2 ] = ctx->Map.pci[ 2 ];
  }

  if ( ctx->Map.entry.Pre_AbstimeSec_NA ) {
    ctx->Map.pcs[ 3 ] = CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_NA;
  } else {
    ctx->Map.pcs[ 3 ] = ctx->Map.pci[ 3 ];
  }
}

static void CPthreadReqMutexTimedlockAbstime_TestVariant(
  CPthreadReqMutexTimedlockAbstime_Context *ctx
)
{
  CPthreadReqMutexTimedlockAbstime_Pre_Owner_Prepare( ctx, ctx->Map.pcs[ 0 ] );
  CPthreadReqMutexTimedlockAbstime_Pre_Abstime_Prepare(
    ctx,
    ctx->Map.pcs[ 1 ]
  );
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Prepare(
    ctx,
    ctx->Map.pcs[ 2 ]
  );
  CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Prepare(
    ctx,
    ctx->Map.pcs[ 3 ]
  );
  CPthreadReqMutexTimedlockAbstime_Action( ctx );
  CPthreadReqMutexTimedlockAbstime_Post_Status_Check(
    ctx,
    ctx->Map.entry.Post_Status
  );
  CPthreadReqMutexTimedlockAbstime_Post_Owner_Check(
    ctx,
    ctx->Map.entry.Post_Owner
  );
  CPthreadReqMutexTimedlockAbstime_Post_Wait_Check(
    ctx,
    ctx->Map.entry.Post_Wait
  );
  CPthreadReqMutexTimedlockAbstime_Post_Timer_Check(
    ctx,
    ctx->Map.entry.Post_Timer
  );
  CPthreadReqMutexTimedlockAbstime_Post_Expire_Check(
    ctx,
    ctx->Map.entry.Post_Expire
  );
}

/**
 * @fn void T_case_body_CPthreadReqMutexTimedlockAbstime( void )
 */
T_TEST_CASE_FIXTURE(
  CPthreadReqMutexTimedlockAbstime,
  &CPthreadReqMutexTimedlockAbstime_Fixture
)
{
  CPthreadReqMutexTimedlockAbstime_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pci[ 0 ] = CPthreadReqMutexTimedlockAbstime_Pre_Owner_None;
    ctx->Map.pci[ 0 ] < CPthreadReqMutexTimedlockAbstime_Pre_Owner_NA;
    ++ctx->Map.pci[ 0 ]
  ) {
    for (
      ctx->Map.pci[ 1 ] = CPthreadReqMutexTimedlockAbstime_Pre_Abstime_Valid;
      ctx->Map.pci[ 1 ] < CPthreadReqMutexTimedlockAbstime_Pre_Abstime_NA;
      ++ctx->Map.pci[ 1 ]
    ) {
      for (
        ctx->Map.pci[ 2 ] =
          CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_Zero;
        ctx->Map.pci[ 2 ] <
        CPthreadReqMutexTimedlockAbstime_Pre_AbstimeNsec_NA;
        ++ctx->Map.pci[ 2 ]
      ) {
        for (
          ctx->Map.pci[ 3 ] =
            CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_Negative;
          ctx->Map.pci[ 3 ] <
          CPthreadReqMutexTimedlockAbstime_Pre_AbstimeSec_NA;
          ++ctx->Map.pci[ 3 ]
        ) {
          ctx->Map.entry = CPthreadReqMutexTimedlockAbstime_PopEntry( ctx );

          if ( ctx->Map.entry.Skip ) {
            continue;
          }

          CPthreadReqMutexTimedlockAbstime_SetPreConditionStates( ctx );
          CPthreadReqMutexTimedlockAbstime_Prepare( ctx );
          CPthreadReqMutexTimedlockAbstime_TestVariant( ctx );
          CPthreadReqMutexTimedlockAbstime_Cleanup( ctx );
        }
      }
    }
  }
}

/** @} */
