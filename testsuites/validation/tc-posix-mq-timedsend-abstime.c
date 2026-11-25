/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup CMqueueReqTimedsendAbstime
 */

/*
 * Copyright (C) 2026 Critical Software S.A.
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
#include <fcntl.h>
#include <mqueue.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup CMqueueReqTimedsendAbstime spec:/c/mqueue/req/timedsend-abstime
 *
 * @ingroup TestsuitesValidationMqueue
 *
 * @brief Tests the action requirement of mq_timedsend().
 *
 * @{
 */

typedef enum {
  CMqueueReqTimedsendAbstime_Pre_Abstime_Valid,
  CMqueueReqTimedsendAbstime_Pre_Abstime_Null,
  CMqueueReqTimedsendAbstime_Pre_Abstime_NA
} CMqueueReqTimedsendAbstime_Pre_Abstime;

typedef enum {
  CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Zero,
  CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Max,
  CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Negative,
  CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_TooLarge,
  CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_NA
} CMqueueReqTimedsendAbstime_Pre_AbstimeNsec;

typedef enum {
  CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Negative,
  CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Past,
  CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Future,
  CMqueueReqTimedsendAbstime_Pre_AbstimeSec_FarFuture,
  CMqueueReqTimedsendAbstime_Pre_AbstimeSec_NA
} CMqueueReqTimedsendAbstime_Pre_AbstimeSec;

typedef enum {
  CMqueueReqTimedsendAbstime_Post_Status_MinusOne,
  CMqueueReqTimedsendAbstime_Post_Status_NA
} CMqueueReqTimedsendAbstime_Post_Status;

typedef enum {
  CMqueueReqTimedsendAbstime_Post_Errno_Inval,
  CMqueueReqTimedsendAbstime_Post_Errno_TimedOut,
  CMqueueReqTimedsendAbstime_Post_Errno_NA
} CMqueueReqTimedsendAbstime_Post_Errno;

typedef enum {
  CMqueueReqTimedsendAbstime_Post_Wait_Yes,
  CMqueueReqTimedsendAbstime_Post_Wait_No,
  CMqueueReqTimedsendAbstime_Post_Wait_NA
} CMqueueReqTimedsendAbstime_Post_Wait;

typedef enum {
  CMqueueReqTimedsendAbstime_Post_Timer_Realtime,
  CMqueueReqTimedsendAbstime_Post_Timer_Inactive,
  CMqueueReqTimedsendAbstime_Post_Timer_NA
} CMqueueReqTimedsendAbstime_Post_Timer;

typedef enum {
  CMqueueReqTimedsendAbstime_Post_Expire_Last,
  CMqueueReqTimedsendAbstime_Post_Expire_Absolute,
  CMqueueReqTimedsendAbstime_Post_Expire_NA
} CMqueueReqTimedsendAbstime_Post_Expire;

typedef struct {
  uint16_t Skip : 1;
  uint16_t Pre_Abstime_NA : 1;
  uint16_t Pre_AbstimeNsec_NA : 1;
  uint16_t Pre_AbstimeSec_NA : 1;
  uint16_t Post_Status : 1;
  uint16_t Post_Errno : 2;
  uint16_t Post_Wait : 2;
  uint16_t Post_Timer : 2;
  uint16_t Post_Expire : 2;
} CMqueueReqTimedsendAbstime_Entry;

/**
 * @brief Test context for spec:/c/mqueue/req/timedsend-abstime test case.
 */
typedef struct {
  /**
   * @brief This member contains the message queue descriptor of the message
   *   queue created for the test.
   */
  mqd_t queue_id;

  /**
   * @brief This member contains the identifier of the worker task which calls
   *   mq_timedsend().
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
   * @brief This member contains the value of errno after the call.
   */
  int errno_value;

  /**
   * @brief If this member is true, then the mq_timedsend() call returned.
   */
  bool done;

  /**
   * @brief This member contains the timer information of the worker task.
   */
  TaskTimerInfo timer_info;

  struct {
    /**
     * @brief This member defines the pre-condition indices for the next
     *   action.
     */
    size_t pci[ 3 ];

    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 3 ];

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
    CMqueueReqTimedsendAbstime_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} CMqueueReqTimedsendAbstime_Context;

static CMqueueReqTimedsendAbstime_Context CMqueueReqTimedsendAbstime_Instance;

static const char *const CMqueueReqTimedsendAbstime_PreDesc_Abstime[] =
  { "Valid", "Null", "NA" };

static const char *const CMqueueReqTimedsendAbstime_PreDesc_AbstimeNsec[] =
  { "Zero", "Max", "Negative", "TooLarge", "NA" };

static const char *const CMqueueReqTimedsendAbstime_PreDesc_AbstimeSec[] =
  { "Negative", "Past", "Future", "FarFuture", "NA" };

static const char *const *const CMqueueReqTimedsendAbstime_PreDesc[] = {
  CMqueueReqTimedsendAbstime_PreDesc_Abstime,
  CMqueueReqTimedsendAbstime_PreDesc_AbstimeNsec,
  CMqueueReqTimedsendAbstime_PreDesc_AbstimeSec,
  NULL
};

typedef CMqueueReqTimedsendAbstime_Context Context;

#define NAME "/mq-timedsend-abstime"

#define ERRNO_POISON -1

#define MAX_MSG 2

#define MSG_SIZE 4

static void Send( Context *ctx )
{
  char buf[ MSG_SIZE ];

  /* The message queue has space for the message */
  memset( buf, 0, sizeof( buf ) );
  T_eq_int( mq_send( ctx->queue_id, buf, sizeof( buf ), 0 ), 0 );
}

static void Worker( rtems_task_argument arg )
{
  Context *ctx;

  ctx = (Context *) arg;

  while ( true ) {
    char buf[ MSG_SIZE ];

    SuspendSelf();
    memset( buf, 0, sizeof( buf ) );
    errno = ERRNO_POISON;
    ctx->status = mq_timedsend(
      ctx->queue_id,
      buf,
      sizeof( buf ),
      0,
      ctx->abstime
    );
    ctx->errno_value = errno;
    ctx->done = true;
  }
}

static void CMqueueReqTimedsendAbstime_Pre_Abstime_Prepare(
  CMqueueReqTimedsendAbstime_Context    *ctx,
  CMqueueReqTimedsendAbstime_Pre_Abstime state
)
{
  switch ( state ) {
    case CMqueueReqTimedsendAbstime_Pre_Abstime_Valid: {
      /*
       * While the `abstime` parameter references an object of type struct
       * timespec.
       */
      ctx->abstime = &ctx->abstime_obj;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_Abstime_Null: {
      /*
       * While the `abstime` parameter is NULL.
       */
      ctx->abstime = NULL;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_Abstime_NA:
      break;
  }
}

static void CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Prepare(
  CMqueueReqTimedsendAbstime_Context        *ctx,
  CMqueueReqTimedsendAbstime_Pre_AbstimeNsec state
)
{
  switch ( state ) {
    case CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Zero: {
      /*
       * While the `tv_nsec` member of the object referenced by the `abstime`
       * parameter is zero.
       */
      ctx->abstime_obj.tv_nsec = 0;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Max: {
      /*
       * While the `tv_nsec` member of the object referenced by the `abstime`
       * parameter is 999999999.
       */
      ctx->abstime_obj.tv_nsec = 999999999;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Negative: {
      /*
       * While the `tv_nsec` member of the object referenced by the `abstime`
       * parameter is minus one.
       */
      ctx->abstime_obj.tv_nsec = -1;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_TooLarge: {
      /*
       * While the `tv_nsec` member of the object referenced by the `abstime`
       * parameter is 1000000000.
       */
      ctx->abstime_obj.tv_nsec = 1000000000;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_NA:
      break;
  }
}

static void CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Prepare(
  CMqueueReqTimedsendAbstime_Context       *ctx,
  CMqueueReqTimedsendAbstime_Pre_AbstimeSec state
)
{
  struct timespec now;

  switch ( state ) {
    case CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Negative: {
      /*
       * While the `tv_sec` member of the object referenced by the `abstime`
       * parameter is negative.
       */
      ctx->abstime_obj.tv_sec = -1;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Past: {
      /*
       * While the `tv_sec` member of the object referenced by the `abstime`
       * parameter is greater than or equal to zero and less than the current
       * time of the CLOCK_REALTIME in seconds.
       */
      ctx->abstime_obj.tv_sec = 0;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Future: {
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

    case CMqueueReqTimedsendAbstime_Pre_AbstimeSec_FarFuture: {
      /*
       * While the `tv_sec` member of the object referenced by the `abstime`
       * parameter specifies a time point which is past the implementation
       * limit.
       */
      ctx->abstime_obj.tv_sec = INT64_MAX;
      break;
    }

    case CMqueueReqTimedsendAbstime_Pre_AbstimeSec_NA:
      break;
  }
}

static void CMqueueReqTimedsendAbstime_Post_Status_Check(
  CMqueueReqTimedsendAbstime_Context    *ctx,
  CMqueueReqTimedsendAbstime_Post_Status state
)
{
  switch ( state ) {
    case CMqueueReqTimedsendAbstime_Post_Status_MinusOne: {
      /*
       * The return value of mq_timedsend() shall be minus one.
       */
      T_eq_int( ctx->status, -1 );
      break;
    }

    case CMqueueReqTimedsendAbstime_Post_Status_NA:
      break;
  }
}

static void CMqueueReqTimedsendAbstime_Post_Errno_Check(
  CMqueueReqTimedsendAbstime_Context   *ctx,
  CMqueueReqTimedsendAbstime_Post_Errno state
)
{
  switch ( state ) {
    case CMqueueReqTimedsendAbstime_Post_Errno_Inval: {
      /*
       * The value of errno shall be EINVAL.
       */
      T_eq_int( ctx->errno_value, EINVAL );
      break;
    }

    case CMqueueReqTimedsendAbstime_Post_Errno_TimedOut: {
      /*
       * The value of errno shall be ETIMEDOUT.
       */
      T_eq_int( ctx->errno_value, ETIMEDOUT );
      break;
    }

    case CMqueueReqTimedsendAbstime_Post_Errno_NA:
      break;
  }
}

static void CMqueueReqTimedsendAbstime_Post_Wait_Check(
  CMqueueReqTimedsendAbstime_Context  *ctx,
  CMqueueReqTimedsendAbstime_Post_Wait state
)
{
  switch ( state ) {
    case CMqueueReqTimedsendAbstime_Post_Wait_Yes: {
      /*
       * The calling thread shall wait for space in the message queue.
       */
      T_false( ctx->done );
      break;
    }

    case CMqueueReqTimedsendAbstime_Post_Wait_No: {
      /*
       * The mq_timedsend() call shall return.
       */
      T_true( ctx->done );
      break;
    }

    case CMqueueReqTimedsendAbstime_Post_Wait_NA:
      break;
  }
}

static void CMqueueReqTimedsendAbstime_Post_Timer_Check(
  CMqueueReqTimedsendAbstime_Context   *ctx,
  CMqueueReqTimedsendAbstime_Post_Timer state
)
{
  switch ( state ) {
    case CMqueueReqTimedsendAbstime_Post_Timer_Realtime: {
      /*
       * The timer of the calling thread shall be active using the
       * CLOCK_REALTIME.
       */
      T_eq_int( ctx->timer_info.state, TASK_TIMER_REALTIME );
      break;
    }

    case CMqueueReqTimedsendAbstime_Post_Timer_Inactive: {
      /*
       * The timer of the calling thread shall be inactive.
       */
      T_eq_int( ctx->timer_info.state, TASK_TIMER_INACTIVE );
      break;
    }

    case CMqueueReqTimedsendAbstime_Post_Timer_NA:
      break;
  }
}

static void CMqueueReqTimedsendAbstime_Post_Expire_Check(
  CMqueueReqTimedsendAbstime_Context    *ctx,
  CMqueueReqTimedsendAbstime_Post_Expire state
)
{
  switch ( state ) {
    case CMqueueReqTimedsendAbstime_Post_Expire_Last: {
      /*
       * The timer of the calling thread shall expire at the last valid time
       * point of the CLOCK_REALTIME.
       */
      T_eq_u64( ctx->timer_info.expire_ticks, 0xffffffffffffffff );
      break;
    }

    case CMqueueReqTimedsendAbstime_Post_Expire_Absolute: {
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

    case CMqueueReqTimedsendAbstime_Post_Expire_NA:
      break;
  }
}

static void CMqueueReqTimedsendAbstime_Setup(
  CMqueueReqTimedsendAbstime_Context *ctx
)
{
  memset( ctx, 0, sizeof( *ctx ) );
  SetSelfPriority( PRIO_NORMAL );
  ctx->worker_id = CreateTask( "WORK", PRIO_HIGH );
  StartTask( ctx->worker_id, Worker, ctx );
  WaitForExecutionStop( ctx->worker_id );
}

static void CMqueueReqTimedsendAbstime_Setup_Wrap( void *arg )
{
  CMqueueReqTimedsendAbstime_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CMqueueReqTimedsendAbstime_Setup( ctx );
}

static void CMqueueReqTimedsendAbstime_Teardown(
  CMqueueReqTimedsendAbstime_Context *ctx
)
{
  DeleteTask( ctx->worker_id );
  RestoreRunnerPriority();
}

static void CMqueueReqTimedsendAbstime_Teardown_Wrap( void *arg )
{
  CMqueueReqTimedsendAbstime_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CMqueueReqTimedsendAbstime_Teardown( ctx );
}

static void CMqueueReqTimedsendAbstime_Prepare(
  CMqueueReqTimedsendAbstime_Context *ctx
)
{
  static const struct mq_attr attr = {
    .mq_maxmsg = MAX_MSG,
    .mq_msgsize = MSG_SIZE
  };

  ctx->abstime = NULL;
  ctx->done = false;
  ctx->queue_id = mq_open( NAME, O_CREAT | O_EXCL | O_RDWR, 0, &attr );
  T_assert_ne_u32( ctx->queue_id, (mqd_t) -1 );
  Send( ctx );
  Send( ctx );
}

static void CMqueueReqTimedsendAbstime_Action(
  CMqueueReqTimedsendAbstime_Context *ctx
)
{
  ResumeTask( ctx->worker_id );
  WaitForExecutionStop( ctx->worker_id );
  GetTaskTimerInfo( ctx->worker_id, &ctx->timer_info );
}

static void CMqueueReqTimedsendAbstime_Cleanup(
  CMqueueReqTimedsendAbstime_Context *ctx
)
{
  if ( !ctx->done ) {
    char buf[ MSG_SIZE ];

    /* The receive call ends the wait of the worker */
    T_eq_ssz(
      mq_receive( ctx->queue_id, buf, sizeof( buf ), NULL ),
      MSG_SIZE
    );
    WaitForExecutionStop( ctx->worker_id );
    T_true( ctx->done );
    T_eq_int( ctx->status, 0 );
  }

  T_eq_int( mq_close( ctx->queue_id ), 0 );
  T_eq_int( mq_unlink( NAME ), 0 );
}

/* clang-format off */

static const CMqueueReqTimedsendAbstime_Entry
CMqueueReqTimedsendAbstime_Entries[] = {
  { 1, 0, 0, 0, CMqueueReqTimedsendAbstime_Post_Status_NA,
    CMqueueReqTimedsendAbstime_Post_Errno_NA,
    CMqueueReqTimedsendAbstime_Post_Wait_NA,
    CMqueueReqTimedsendAbstime_Post_Timer_NA,
    CMqueueReqTimedsendAbstime_Post_Expire_NA },
  { 0, 0, 0, 0, CMqueueReqTimedsendAbstime_Post_Status_MinusOne,
    CMqueueReqTimedsendAbstime_Post_Errno_Inval,
    CMqueueReqTimedsendAbstime_Post_Wait_No,
    CMqueueReqTimedsendAbstime_Post_Timer_Inactive,
    CMqueueReqTimedsendAbstime_Post_Expire_NA },
  { 0, 0, 0, 0, CMqueueReqTimedsendAbstime_Post_Status_MinusOne,
    CMqueueReqTimedsendAbstime_Post_Errno_TimedOut,
    CMqueueReqTimedsendAbstime_Post_Wait_No,
    CMqueueReqTimedsendAbstime_Post_Timer_Inactive,
    CMqueueReqTimedsendAbstime_Post_Expire_NA },
  { 0, 0, 0, 0, CMqueueReqTimedsendAbstime_Post_Status_NA,
    CMqueueReqTimedsendAbstime_Post_Errno_NA,
    CMqueueReqTimedsendAbstime_Post_Wait_Yes,
    CMqueueReqTimedsendAbstime_Post_Timer_Realtime,
    CMqueueReqTimedsendAbstime_Post_Expire_Absolute },
  { 0, 0, 0, 0, CMqueueReqTimedsendAbstime_Post_Status_NA,
    CMqueueReqTimedsendAbstime_Post_Errno_NA,
    CMqueueReqTimedsendAbstime_Post_Wait_Yes,
    CMqueueReqTimedsendAbstime_Post_Timer_Realtime,
    CMqueueReqTimedsendAbstime_Post_Expire_Last },
  { 0, 0, 1, 1, CMqueueReqTimedsendAbstime_Post_Status_MinusOne,
    CMqueueReqTimedsendAbstime_Post_Errno_Inval,
    CMqueueReqTimedsendAbstime_Post_Wait_No,
    CMqueueReqTimedsendAbstime_Post_Timer_Inactive,
    CMqueueReqTimedsendAbstime_Post_Expire_NA }
};

static const uint8_t
CMqueueReqTimedsendAbstime_Map[] = {
  2, 2, 3, 4, 2, 2, 3, 4, 1, 1, 1, 1, 1, 1, 1, 1, 5, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0
};

/* clang-format on */

static size_t CMqueueReqTimedsendAbstime_Scope(
  void  *arg,
  char  *buf,
  size_t n
)
{
  CMqueueReqTimedsendAbstime_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope(
      CMqueueReqTimedsendAbstime_PreDesc,
      buf,
      n,
      ctx->Map.pcs
    );
  }

  return 0;
}

static T_fixture CMqueueReqTimedsendAbstime_Fixture = {
  .setup = CMqueueReqTimedsendAbstime_Setup_Wrap,
  .stop = NULL,
  .teardown = CMqueueReqTimedsendAbstime_Teardown_Wrap,
  .scope = CMqueueReqTimedsendAbstime_Scope,
  .initial_context = &CMqueueReqTimedsendAbstime_Instance
};

static inline CMqueueReqTimedsendAbstime_Entry
CMqueueReqTimedsendAbstime_PopEntry( CMqueueReqTimedsendAbstime_Context *ctx )
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return CMqueueReqTimedsendAbstime_Entries
    [ CMqueueReqTimedsendAbstime_Map[ index ] ];
}

static void CMqueueReqTimedsendAbstime_SetPreConditionStates(
  CMqueueReqTimedsendAbstime_Context *ctx
)
{
  ctx->Map.pcs[ 0 ] = ctx->Map.pci[ 0 ];

  if ( ctx->Map.entry.Pre_AbstimeNsec_NA ) {
    ctx->Map.pcs[ 1 ] = CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_NA;
  } else {
    ctx->Map.pcs[ 1 ] = ctx->Map.pci[ 1 ];
  }

  if ( ctx->Map.entry.Pre_AbstimeSec_NA ) {
    ctx->Map.pcs[ 2 ] = CMqueueReqTimedsendAbstime_Pre_AbstimeSec_NA;
  } else {
    ctx->Map.pcs[ 2 ] = ctx->Map.pci[ 2 ];
  }
}

static void CMqueueReqTimedsendAbstime_TestVariant(
  CMqueueReqTimedsendAbstime_Context *ctx
)
{
  CMqueueReqTimedsendAbstime_Pre_Abstime_Prepare( ctx, ctx->Map.pcs[ 0 ] );
  CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Prepare( ctx, ctx->Map.pcs[ 1 ] );
  CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Prepare( ctx, ctx->Map.pcs[ 2 ] );
  CMqueueReqTimedsendAbstime_Action( ctx );
  CMqueueReqTimedsendAbstime_Post_Status_Check(
    ctx,
    ctx->Map.entry.Post_Status
  );
  CMqueueReqTimedsendAbstime_Post_Errno_Check(
    ctx,
    ctx->Map.entry.Post_Errno
  );
  CMqueueReqTimedsendAbstime_Post_Wait_Check( ctx, ctx->Map.entry.Post_Wait );
  CMqueueReqTimedsendAbstime_Post_Timer_Check(
    ctx,
    ctx->Map.entry.Post_Timer
  );
  CMqueueReqTimedsendAbstime_Post_Expire_Check(
    ctx,
    ctx->Map.entry.Post_Expire
  );
}

/**
 * @fn void T_case_body_CMqueueReqTimedsendAbstime( void )
 */
T_TEST_CASE_FIXTURE(
  CMqueueReqTimedsendAbstime,
  &CMqueueReqTimedsendAbstime_Fixture
)
{
  CMqueueReqTimedsendAbstime_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pci[ 0 ] = CMqueueReqTimedsendAbstime_Pre_Abstime_Valid;
    ctx->Map.pci[ 0 ] < CMqueueReqTimedsendAbstime_Pre_Abstime_NA;
    ++ctx->Map.pci[ 0 ]
  ) {
    for (
      ctx->Map.pci[ 1 ] = CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_Zero;
      ctx->Map.pci[ 1 ] < CMqueueReqTimedsendAbstime_Pre_AbstimeNsec_NA;
      ++ctx->Map.pci[ 1 ]
    ) {
      for (
        ctx->Map.pci[ 2 ] = CMqueueReqTimedsendAbstime_Pre_AbstimeSec_Negative;
        ctx->Map.pci[ 2 ] < CMqueueReqTimedsendAbstime_Pre_AbstimeSec_NA;
        ++ctx->Map.pci[ 2 ]
      ) {
        ctx->Map.entry = CMqueueReqTimedsendAbstime_PopEntry( ctx );

        if ( ctx->Map.entry.Skip ) {
          continue;
        }

        CMqueueReqTimedsendAbstime_SetPreConditionStates( ctx );
        CMqueueReqTimedsendAbstime_Prepare( ctx );
        CMqueueReqTimedsendAbstime_TestVariant( ctx );
        CMqueueReqTimedsendAbstime_Cleanup( ctx );
      }
    }
  }
}

/** @} */
