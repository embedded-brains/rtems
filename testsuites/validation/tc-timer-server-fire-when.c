/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RtemsTimerReqServerFireWhen
 */

/*
 * Copyright (C) 2021, 2026 embedded brains GmbH & Co. KG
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
#include <rtems/score/watchdogimpl.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup RtemsTimerReqServerFireWhen spec:/rtems/timer/req/server-fire-when
 *
 * @ingroup TestsuitesValidationNoClock1
 *
 * @brief Tests the action requirement of rtems_timer_server_fire_when().
 *
 * @{
 */

typedef enum {
  RtemsTimerReqServerFireWhen_Pre_ServerInit_Yes,
  RtemsTimerReqServerFireWhen_Pre_ServerInit_No,
  RtemsTimerReqServerFireWhen_Pre_ServerInit_NA
} RtemsTimerReqServerFireWhen_Pre_ServerInit;

typedef enum {
  RtemsTimerReqServerFireWhen_Pre_TODSet_Yes,
  RtemsTimerReqServerFireWhen_Pre_TODSet_No,
  RtemsTimerReqServerFireWhen_Pre_TODSet_NA
} RtemsTimerReqServerFireWhen_Pre_TODSet;

typedef enum {
  RtemsTimerReqServerFireWhen_Pre_Routine_Valid,
  RtemsTimerReqServerFireWhen_Pre_Routine_Null,
  RtemsTimerReqServerFireWhen_Pre_Routine_NA
} RtemsTimerReqServerFireWhen_Pre_Routine;

typedef enum {
  RtemsTimerReqServerFireWhen_Pre_ToD_Null,
  RtemsTimerReqServerFireWhen_Pre_ToD_Invalid,
  RtemsTimerReqServerFireWhen_Pre_ToD_Past,
  RtemsTimerReqServerFireWhen_Pre_ToD_Now,
  RtemsTimerReqServerFireWhen_Pre_ToD_Future,
  RtemsTimerReqServerFireWhen_Pre_ToD_NA
} RtemsTimerReqServerFireWhen_Pre_ToD;

typedef enum {
  RtemsTimerReqServerFireWhen_Pre_Id_Timer,
  RtemsTimerReqServerFireWhen_Pre_Id_NoObj,
  RtemsTimerReqServerFireWhen_Pre_Id_OtherClass,
  RtemsTimerReqServerFireWhen_Pre_Id_NA
} RtemsTimerReqServerFireWhen_Pre_Id;

typedef enum {
  RtemsTimerReqServerFireWhen_Pre_Class_Dormant,
  RtemsTimerReqServerFireWhen_Pre_Class_Interval,
  RtemsTimerReqServerFireWhen_Pre_Class_IntervalOnTask,
  RtemsTimerReqServerFireWhen_Pre_Class_TimeOfDay,
  RtemsTimerReqServerFireWhen_Pre_Class_TimeOfDayOnTask,
  RtemsTimerReqServerFireWhen_Pre_Class_NA
} RtemsTimerReqServerFireWhen_Pre_Class;

typedef enum {
  RtemsTimerReqServerFireWhen_Pre_State_Inactive,
  RtemsTimerReqServerFireWhen_Pre_State_Scheduled,
  RtemsTimerReqServerFireWhen_Pre_State_Pending,
  RtemsTimerReqServerFireWhen_Pre_State_NA
} RtemsTimerReqServerFireWhen_Pre_State;

typedef enum {
  RtemsTimerReqServerFireWhen_Post_Status_Ok,
  RtemsTimerReqServerFireWhen_Post_Status_NotDef,
  RtemsTimerReqServerFireWhen_Post_Status_InvId,
  RtemsTimerReqServerFireWhen_Post_Status_InvAddr,
  RtemsTimerReqServerFireWhen_Post_Status_InvClock,
  RtemsTimerReqServerFireWhen_Post_Status_IncStat,
  RtemsTimerReqServerFireWhen_Post_Status_NA
} RtemsTimerReqServerFireWhen_Post_Status;

typedef enum {
  RtemsTimerReqServerFireWhen_Post_Class_TimeOfDayOnTask,
  RtemsTimerReqServerFireWhen_Post_Class_Nop,
  RtemsTimerReqServerFireWhen_Post_Class_NA
} RtemsTimerReqServerFireWhen_Post_Class;

typedef enum {
  RtemsTimerReqServerFireWhen_Post_State_Scheduled,
  RtemsTimerReqServerFireWhen_Post_State_Nop,
  RtemsTimerReqServerFireWhen_Post_State_NA
} RtemsTimerReqServerFireWhen_Post_State;

typedef enum {
  RtemsTimerReqServerFireWhen_Post_Interval_Nop,
  RtemsTimerReqServerFireWhen_Post_Interval_NA
} RtemsTimerReqServerFireWhen_Post_Interval;

typedef enum {
  RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Param,
  RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
  RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_NA
} RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint;

typedef enum {
  RtemsTimerReqServerFireWhen_Post_Routine_Param,
  RtemsTimerReqServerFireWhen_Post_Routine_Nop,
  RtemsTimerReqServerFireWhen_Post_Routine_NA
} RtemsTimerReqServerFireWhen_Post_Routine;

typedef enum {
  RtemsTimerReqServerFireWhen_Post_UserData_Param,
  RtemsTimerReqServerFireWhen_Post_UserData_Nop,
  RtemsTimerReqServerFireWhen_Post_UserData_NA
} RtemsTimerReqServerFireWhen_Post_UserData;

typedef struct {
  uint32_t Skip : 1;
  uint32_t Pre_ServerInit_NA : 1;
  uint32_t Pre_TODSet_NA : 1;
  uint32_t Pre_Routine_NA : 1;
  uint32_t Pre_ToD_NA : 1;
  uint32_t Pre_Id_NA : 1;
  uint32_t Pre_Class_NA : 1;
  uint32_t Pre_State_NA : 1;
  uint32_t Post_Status : 3;
  uint32_t Post_Class : 2;
  uint32_t Post_State : 2;
  uint32_t Post_Interval : 1;
  uint32_t Post_ExpirationTimePoint : 2;
  uint32_t Post_Routine : 2;
  uint32_t Post_UserData : 2;
} RtemsTimerReqServerFireWhen_Entry;

typedef enum {
  PRE_NONE = 0,
  PRE_INTERRUPT = 1,
  PRE_SERVER = 2
} PreConditionContext;

typedef enum {
  SCHEDULE_NONE = 0,
  SCHEDULE_SOON = 1,
  SCHEDULE_MAX = 5
} Scheduling_Ticks;

/**
 * @brief Test context for spec:/rtems/timer/req/server-fire-when test case.
 */
typedef struct {
  /**
   * @brief This member contains a valid id of a timer.
   */
  rtems_id timer_id;

  /**
   * @brief This member specifies the `id` parameter for the action.
   */
  rtems_id id_param;

  /**
   * @brief This member specifies the `wall_time` parameter for the action.
   */
  const rtems_time_of_day *wall_time_param;

  /**
   * @brief This member specifies the `routine` parameter for the action.
   */
  rtems_timer_service_routine_entry routine_param;

  /**
   * @brief This member contains the returned status code of the action.
   */
  rtems_status_code status;

  /**
   * @brief This member contains a counter of invocations of the Timer Service
   *   Routine.
   */
  int invocations;

  /**
   * @brief Function TriggerTimer() is used to figure out when the Timer
   *   Service Routine gets executed. This member contains the time-of-day when
   *   the Timer Service Routine fires (see fire).
   */
  rtems_time_of_day tod_till_fire;

  /**
   * @brief This member contains the user data given to the Timer Service
   *   Routine when called.
   */
  void *routine_user_data;

  /**
   * @brief This member specifies the kind of the scheduling directive which
   *   the pre-condition of the timer class calls.
   */
  PreConditionContext pre_cond_contex;

  /**
   * @brief This member specifies the pre-condition state of CLOCK_REALTIME.
   *   The test sets CLOCK_REALTIME to the value referenced by pre_cond_tod. If
   *   pre_cond_tod is NULL, the test leaves CLOCK_REALTIME not set.
   */
  const rtems_time_of_day *pre_cond_tod;

  /**
   * @brief This member stores the timer class of the timer before the
   *   execution of the test action.
   */
  Timer_Classes pre_class;

  /**
   * @brief This member stores the state of the timer before the execution of
   *   the test action.
   */
  Timer_States pre_state;

  /**
   * @brief This member stores the state of the timer after the execution of
   *   the test action.
   */
  Timer_States post_state;

  /**
   * @brief This member stores the scheduling data of the timer before the
   *   execution of the test action.
   */
  Timer_Scheduling_Data pre_scheduling_data;

  /**
   * @brief This member stores the scheduling data of the timer after the
   *   execution of the test action.
   */
  Timer_Scheduling_Data post_scheduling_data;

  struct {
    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 7 ];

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
    RtemsTimerReqServerFireWhen_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} RtemsTimerReqServerFireWhen_Context;

static RtemsTimerReqServerFireWhen_Context
  RtemsTimerReqServerFireWhen_Instance;

static const char *const RtemsTimerReqServerFireWhen_PreDesc_ServerInit[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTimerReqServerFireWhen_PreDesc_TODSet[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTimerReqServerFireWhen_PreDesc_Routine[] =
  { "Valid", "Null", "NA" };

static const char *const RtemsTimerReqServerFireWhen_PreDesc_ToD[] =
  { "Null", "Invalid", "Past", "Now", "Future", "NA" };

static const char *const RtemsTimerReqServerFireWhen_PreDesc_Id[] =
  { "Timer", "NoObj", "OtherClass", "NA" };

static const char *const RtemsTimerReqServerFireWhen_PreDesc_Class[] = {
  "Dormant",
  "Interval",
  "IntervalOnTask",
  "TimeOfDay",
  "TimeOfDayOnTask",
  "NA"
};

static const char *const RtemsTimerReqServerFireWhen_PreDesc_State[] =
  { "Inactive", "Scheduled", "Pending", "NA" };

static const char *const *const RtemsTimerReqServerFireWhen_PreDesc[] = {
  RtemsTimerReqServerFireWhen_PreDesc_ServerInit,
  RtemsTimerReqServerFireWhen_PreDesc_TODSet,
  RtemsTimerReqServerFireWhen_PreDesc_Routine,
  RtemsTimerReqServerFireWhen_PreDesc_ToD,
  RtemsTimerReqServerFireWhen_PreDesc_Id,
  RtemsTimerReqServerFireWhen_PreDesc_Class,
  RtemsTimerReqServerFireWhen_PreDesc_State,
  NULL
};

static const rtems_time_of_day tod_now = { 2000, 1, 1, 0, 0, 0, 0 };
static const rtems_time_of_day tod_schedule = { 2000, 1, 1, 5, 0, 0, 0 };
static const rtems_time_of_day tod_past = { 1999, 12, 31, 23, 59, 59, 0 };

static const rtems_time_of_day tod_now_ticks = { 2000, 1, 1, 0, 0, 0, 50 };

static const rtems_time_of_day tod_invalid = { 2000, 13, 1, 0, 0, 0, 0 };

static void TriggerTimer(
  const RtemsTimerReqServerFireWhen_Context *ctx,
  rtems_time_of_day                         *tod_fire
)
{
  rtems_time_of_day tod = tod_now;
  int               invocations_old = ctx->invocations;
  int               i;

  /* Fire the timer service routine for ticks and realtime clock */
  for ( i = 1; i <= SCHEDULE_MAX; ++i ) {
    ClockTick();
  }

  for ( i = 1; i < 24; ++i ) {
    tod.hour = i;
    T_rsc_success( rtems_clock_set( &tod ) );
    if ( tod_fire != NULL && ctx->invocations > invocations_old ) {
      *tod_fire = tod;
      break;
    }
  }
}

static void TimerServiceRoutine( rtems_id timer_id, void *user_data )
{
  (void) timer_id;

  RtemsTimerReqServerFireWhen_Context *ctx = user_data;
  ++( ctx->invocations );
  ctx->routine_user_data = user_data;
}

static void RtemsTimerReqServerFireWhen_Pre_ServerInit_Prepare(
  RtemsTimerReqServerFireWhen_Pre_ServerInit state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Pre_ServerInit_Yes: {
      /*
       * While the Timer Server task was initiated by a call to
       * rtems_timer_initiate_server().
       */
      rtems_status_code status;
      status = rtems_timer_initiate_server(
        RTEMS_TIMER_SERVER_DEFAULT_PRIORITY,
        RTEMS_MINIMUM_STACK_SIZE,
        RTEMS_DEFAULT_ATTRIBUTES
      );
      T_rsc_success( status );
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_ServerInit_No: {
      /*
       * While the Timer Server task was not initiated.
       */
      DeleteTimerServer();
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_ServerInit_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Pre_TODSet_Prepare(
  RtemsTimerReqServerFireWhen_Context   *ctx,
  RtemsTimerReqServerFireWhen_Pre_TODSet state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Pre_TODSet_Yes: {
      /*
       * While the CLOCK_REALTIME was set at least once.
       */
      ctx->pre_cond_tod = &tod_now;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_TODSet_No: {
      /*
       * While the CLOCK_REALTIME was never set.
       */
      ctx->pre_cond_tod = NULL;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_TODSet_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Pre_Routine_Prepare(
  RtemsTimerReqServerFireWhen_Context    *ctx,
  RtemsTimerReqServerFireWhen_Pre_Routine state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Pre_Routine_Valid: {
      /*
       * While the `routine` parameter references an object of type
       * rtems_timer_service_routine_entry.
       */
      ctx->routine_param = TimerServiceRoutine;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Routine_Null: {
      /*
       * While the `routine` parameter is NULL.
       */
      ctx->routine_param = NULL;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Routine_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Pre_ToD_Prepare(
  RtemsTimerReqServerFireWhen_Context *ctx,
  RtemsTimerReqServerFireWhen_Pre_ToD  state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Pre_ToD_Null: {
      /*
       * While the `wall_time` parameter is equal to NULL.
       */
      ctx->wall_time_param = NULL;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_ToD_Invalid: {
      /*
       * While the `wall_time` parameter references an object of type
       * rtems_time_of_day, while the object holds an invalid time of day.
       */
      ctx->wall_time_param = &tod_invalid;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_ToD_Past: {
      /*
       * While the `wall_time` parameter references an object of type
       * rtems_time_of_day, while the object holds a valid time of day before
       * the current second of the CLOCK_REALTIME.
       */
      ctx->wall_time_param = &tod_past;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_ToD_Now: {
      /*
       * While the `wall_time` parameter references an object of type
       * rtems_time_of_day, while the object holds a valid time of day in the
       * current second of the CLOCK_REALTIME.
       */
      ctx->wall_time_param = &tod_now_ticks;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_ToD_Future: {
      /*
       * While the `wall_time` parameter references an object of type
       * rtems_time_of_day, while the object holds a valid time of day after
       * the current second of the CLOCK_REALTIME.
       */
      ctx->wall_time_param = &tod_schedule;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_ToD_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Pre_Id_Prepare(
  RtemsTimerReqServerFireWhen_Context *ctx,
  RtemsTimerReqServerFireWhen_Pre_Id   state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Pre_Id_Timer: {
      /*
       * While the `id` parameter is associated with the timer.
       */
      ctx->id_param = ctx->timer_id;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Id_NoObj: {
      /*
       * While the `id` parameter is not associated with an object.
       */
      ctx->id_param = RTEMS_ID_NONE;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Id_OtherClass: {
      /*
       * While the `id` parameter is associated with an object of a class other
       * than the timer class.
       */
      ctx->id_param = rtems_task_self();
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Id_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Pre_Class_Prepare(
  RtemsTimerReqServerFireWhen_Context  *ctx,
  RtemsTimerReqServerFireWhen_Pre_Class state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Pre_Class_Dormant: {
      /*
       * While the timer class of the timer is TIMER_DORMANT.
       */
      ctx->pre_cond_contex = PRE_NONE;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Class_Interval: {
      /*
       * While the timer class of the timer is TIMER_INTERVAL.
       */
      ctx->pre_cond_contex = PRE_INTERRUPT;

      rtems_status_code status;

      status = rtems_timer_fire_after(
        ctx->timer_id,
        SCHEDULE_SOON,
        TimerServiceRoutine,
        ctx
      );
      T_rsc_success( status );
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Class_IntervalOnTask: {
      /*
       * While the timer class of the timer is TIMER_INTERVAL_ON_TASK.
       */
      ctx->pre_cond_contex = PRE_SERVER;

      rtems_status_code status;

      status = rtems_timer_server_fire_after(
        ctx->timer_id,
        SCHEDULE_SOON,
        TimerServiceRoutine,
        ctx
      );
      T_rsc_success( status );
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Class_TimeOfDay: {
      /*
       * While the timer class of the timer is TIMER_TIME_OF_DAY.
       */
      ctx->pre_cond_contex = PRE_INTERRUPT;

      rtems_status_code status;
      T_rsc_success( rtems_clock_set( &tod_now ) );

      status = rtems_timer_fire_when(
        ctx->timer_id,
        &tod_schedule,
        TimerServiceRoutine,
        ctx
      );
      T_rsc_success( status );
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Class_TimeOfDayOnTask: {
      /*
       * While the timer class of the timer is TIMER_TIME_OF_DAY_ON_TASK.
       */
      ctx->pre_cond_contex = PRE_SERVER;

      rtems_status_code status;
      T_rsc_success( rtems_clock_set( &tod_now ) );

      status = rtems_timer_server_fire_when(
        ctx->timer_id,
        &tod_schedule,
        TimerServiceRoutine,
        ctx
      );
      T_rsc_success( status );
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_Class_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Pre_State_Prepare(
  RtemsTimerReqServerFireWhen_Context  *ctx,
  RtemsTimerReqServerFireWhen_Pre_State state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Pre_State_Inactive: {
      /*
       * While the timer is in inactive state.
       */
      TriggerTimer( ctx, NULL );
      T_eq_int(
        ctx->invocations,
        ( ctx->pre_cond_contex == PRE_NONE ) ? 0 : 1
      );
      ctx->invocations = 0;
      ctx->pre_state = TIMER_INACTIVE;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_State_Scheduled: {
      /*
       * While the timer is in scheduled state.
       */
      /* The timer was already scheduled in the "Class" pre-conditions. */
      ctx->pre_state = TIMER_SCHEDULED;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_State_Pending: {
      /*
       * While the timer is in pending state.
       */
      T_rsc_success( rtems_task_suspend( GetTimerServerTaskId() ) );
      TriggerTimer( ctx, NULL );
      T_eq_int( ctx->invocations, 0 );
      ctx->pre_state = TIMER_PENDING;
      break;
    }

    case RtemsTimerReqServerFireWhen_Pre_State_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Post_Status_Check(
  RtemsTimerReqServerFireWhen_Context    *ctx,
  RtemsTimerReqServerFireWhen_Post_Status state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Post_Status_Ok: {
      /*
       * The return status of rtems_timer_server_fire_when() shall be
       * RTEMS_SUCCESSFUL.
       */
      T_rsc_success( ctx->status );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Status_NotDef: {
      /*
       * The return status of rtems_timer_server_fire_when() shall be
       * RTEMS_NOT_DEFINED
       */
      T_rsc( ctx->status, RTEMS_NOT_DEFINED );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Status_InvId: {
      /*
       * The return status of rtems_timer_server_fire_when() shall be
       * RTEMS_INVALID_ID.
       */
      T_rsc( ctx->status, RTEMS_INVALID_ID );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Status_InvAddr: {
      /*
       * The return status of rtems_timer_server_fire_when() shall be
       * RTEMS_INVALID_ADDRESS.
       */
      T_rsc( ctx->status, RTEMS_INVALID_ADDRESS );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Status_InvClock: {
      /*
       * The return status of rtems_timer_server_fire_when() shall be
       * RTEMS_INVALID_CLOCK.
       */
      T_rsc( ctx->status, RTEMS_INVALID_CLOCK );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Status_IncStat: {
      /*
       * The return status of rtems_timer_server_fire_when() shall be
       * RTEMS_INCORRECT_STATE.
       */
      T_rsc( ctx->status, RTEMS_INCORRECT_STATE );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Status_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Post_Class_Check(
  RtemsTimerReqServerFireWhen_Context   *ctx,
  RtemsTimerReqServerFireWhen_Post_Class state
)
{
  Timer_Classes class;
  class = GetTimerClass( ctx->timer_id );

  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Post_Class_TimeOfDayOnTask: {
      /*
       * The timer class of the timer shall be TIMER_TIME_OF_DAY_ON_TASK.
       */
      T_eq_int( class, TIMER_TIME_OF_DAY_ON_TASK );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Class_Nop: {
      /*
       * The timer class of the timer shall not be modified. See also Nop.
       */
      T_eq_int( class, ctx->pre_class );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Class_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Post_State_Check(
  RtemsTimerReqServerFireWhen_Context   *ctx,
  RtemsTimerReqServerFireWhen_Post_State state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Post_State_Scheduled: {
      /*
       * The timer shall be in scheduled state.
       */
      TriggerTimer( ctx, &ctx->tod_till_fire );
      T_eq_int( ctx->invocations, 1 );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_State_Nop: {
      /*
       * The state of the timer shall not be modified.
       */
      T_eq_int( ctx->post_state, ctx->pre_state );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_State_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Post_Interval_Check(
  RtemsTimerReqServerFireWhen_Context      *ctx,
  RtemsTimerReqServerFireWhen_Post_Interval state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Post_Interval_Nop: {
      /*
       * The interval of the timer shall not be modified.
       */
      T_eq_u32(
        ctx->post_scheduling_data.interval,
        ctx->pre_scheduling_data.interval
      );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Interval_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Check(
  RtemsTimerReqServerFireWhen_Context                 *ctx,
  RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Param: {
      /*
       * The expiration time point of the timer shall be the second of the time
       * of day referenced by the `wall_time` parameter.
       */
      T_eq_mem(
        &ctx->tod_till_fire,
        ctx->wall_time_param,
        sizeof( ctx->tod_till_fire )
      );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop: {
      /*
       * The expiration time point of the timer shall not be modified.
       */
      /*
       * Whether the timer is scheduled has already been tested by the
       * "Nop" "State" post-condition above.
       */
      T_eq_u64(
        ctx->post_scheduling_data.expire,
        ctx->pre_scheduling_data.expire
      );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Post_Routine_Check(
  RtemsTimerReqServerFireWhen_Context     *ctx,
  RtemsTimerReqServerFireWhen_Post_Routine state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Post_Routine_Param: {
      /*
       * The Timer Service Routine of the timer shall be the function
       * referenced by the `routine` parameter.
       */
      T_eq_int( ctx->invocations, 1 );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Routine_Nop: {
      /*
       * The Timer Service Routine of the timer shall not be modified.
       */
      T_eq_ptr(
        ctx->post_scheduling_data.routine,
        ctx->pre_scheduling_data.routine
      );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_Routine_NA:
      break;
  }
}

static void RtemsTimerReqServerFireWhen_Post_UserData_Check(
  RtemsTimerReqServerFireWhen_Context      *ctx,
  RtemsTimerReqServerFireWhen_Post_UserData state
)
{
  switch ( state ) {
    case RtemsTimerReqServerFireWhen_Post_UserData_Param: {
      /*
       * The user data of the timer shall be the value of the `user_data`
       * parameter.
       */
      T_eq_ptr( ctx->routine_user_data, ctx );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_UserData_Nop: {
      /*
       * The user data of the timer shall not be modified.
       */
      T_eq_ptr(
        ctx->post_scheduling_data.user_data,
        ctx->pre_scheduling_data.user_data
      );
      break;
    }

    case RtemsTimerReqServerFireWhen_Post_UserData_NA:
      break;
  }
}

/**
 * @brief Make sure CLOCK_REALTIME is not set after this test.
 */
static void RtemsTimerReqServerFireWhen_Teardown( void )
{
  UnsetClock();
}

static void RtemsTimerReqServerFireWhen_Teardown_Wrap( void *arg )
{
  RtemsTimerReqServerFireWhen_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  RtemsTimerReqServerFireWhen_Teardown();
}

static void RtemsTimerReqServerFireWhen_Prepare(
  RtemsTimerReqServerFireWhen_Context *ctx
)
{
  rtems_status_code status;
  status = rtems_timer_create(
    rtems_build_name( 'T', 'I', 'M', 'E' ),
    &ctx->timer_id
  );
  T_rsc_success( status );

  ctx->invocations = 0;
  ctx->routine_user_data = NULL;
}

static void RtemsTimerReqServerFireWhen_Action(
  RtemsTimerReqServerFireWhen_Context *ctx
)
{
  GetTimerSchedulingData( ctx->timer_id, &ctx->pre_scheduling_data );
  ctx->pre_class = GetTimerClass( ctx->timer_id );
  if ( ctx->pre_cond_tod == NULL ) {
    UnsetClock();
  } else {
    T_rsc_success( rtems_clock_set( ctx->pre_cond_tod ) );
  }
  ctx->status = rtems_timer_server_fire_when(
    ctx->id_param,
    ctx->wall_time_param,
    ctx->routine_param,
    ctx
  );
  ctx->post_state = GetTimerState( ctx->timer_id );
  GetTimerSchedulingData( ctx->timer_id, &ctx->post_scheduling_data );
  /* Ignoring return status: the timer server task may be suspended or not. */
  rtems_task_resume( GetTimerServerTaskId() );
}

static void RtemsTimerReqServerFireWhen_Cleanup(
  RtemsTimerReqServerFireWhen_Context *ctx
)
{
  T_rsc_success( rtems_timer_delete( ctx->timer_id ) );
  DeleteTimerServer();
}

/* clang-format off */

static const RtemsTimerReqServerFireWhen_Entry
RtemsTimerReqServerFireWhen_Entries[] = {
  { 1, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_NA,
    RtemsTimerReqServerFireWhen_Post_Class_NA,
    RtemsTimerReqServerFireWhen_Post_State_NA,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_NA,
    RtemsTimerReqServerFireWhen_Post_Routine_NA,
    RtemsTimerReqServerFireWhen_Post_UserData_NA },
  { 1, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_NA,
    RtemsTimerReqServerFireWhen_Post_Class_NA,
    RtemsTimerReqServerFireWhen_Post_State_NA,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_NA,
    RtemsTimerReqServerFireWhen_Post_Routine_NA,
    RtemsTimerReqServerFireWhen_Post_UserData_NA },
  { 1, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_NA,
    RtemsTimerReqServerFireWhen_Post_Class_NA,
    RtemsTimerReqServerFireWhen_Post_State_NA,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_NA,
    RtemsTimerReqServerFireWhen_Post_Routine_NA,
    RtemsTimerReqServerFireWhen_Post_UserData_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_NotDef,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_Nop,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_IncStat,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_IncStat,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_Nop,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_InvAddr,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_InvAddr,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_Nop,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_InvClock,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_InvClock,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_Nop,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_NotDef,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_InvId,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_Ok,
    RtemsTimerReqServerFireWhen_Post_Class_TimeOfDayOnTask,
    RtemsTimerReqServerFireWhen_Post_State_Scheduled,
    RtemsTimerReqServerFireWhen_Post_Interval_NA,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Param,
    RtemsTimerReqServerFireWhen_Post_Routine_Param,
    RtemsTimerReqServerFireWhen_Post_UserData_Param },
  { 0, 0, 0, 0, 0, 0, 0, 0, RtemsTimerReqServerFireWhen_Post_Status_InvId,
    RtemsTimerReqServerFireWhen_Post_Class_Nop,
    RtemsTimerReqServerFireWhen_Post_State_Nop,
    RtemsTimerReqServerFireWhen_Post_Interval_Nop,
    RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Nop,
    RtemsTimerReqServerFireWhen_Post_Routine_Nop,
    RtemsTimerReqServerFireWhen_Post_UserData_Nop }
};

static const uint8_t
RtemsTimerReqServerFireWhen_Map[] = {
  6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6,
  0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 8, 0, 0, 9, 9, 0, 9,
  9, 9, 8, 8, 0, 8, 8, 8, 8, 0, 0, 9, 9, 0, 9, 9, 9, 8, 8, 0, 8, 8, 8, 8, 0, 0,
  9, 9, 0, 9, 9, 9, 8, 8, 0, 8, 8, 8, 8, 0, 0, 9, 9, 0, 9, 9, 9, 8, 8, 0, 8, 8,
  8, 8, 0, 0, 9, 9, 0, 9, 9, 9, 8, 8, 0, 8, 8, 8, 8, 0, 0, 9, 9, 0, 9, 9, 9, 8,
  8, 0, 8, 8, 8, 8, 0, 0, 9, 9, 0, 9, 9, 9, 8, 8, 0, 8, 8, 8, 8, 0, 0, 9, 9, 0,
  9, 9, 9, 8, 8, 0, 8, 8, 8, 8, 0, 0, 9, 9, 0, 9, 9, 9, 8, 8, 0, 8, 8, 8, 12,
  0, 0, 12, 12, 0, 12, 12, 12, 12, 12, 0, 12, 12, 12, 11, 0, 0, 13, 13, 0, 13,
  13, 13, 11, 11, 0, 11, 11, 11, 11, 0, 0, 13, 13, 0, 13, 13, 13, 11, 11, 0,
  11, 11, 11, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7,
  7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0,
  7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6,
  6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6,
  6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0,
  7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0,
  0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6,
  6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7,
  6, 6, 0, 6, 6, 6, 6, 0, 0, 7, 7, 0, 7, 7, 7, 6, 6, 0, 6, 6, 6, 10, 0, 0, 3,
  3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2,
  2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3,
  2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3,
  3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2,
  2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3,
  2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3,
  3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2,
  2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3,
  2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3,
  3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2,
  2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3,
  2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3,
  3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2,
  2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3,
  2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3,
  3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2,
  2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3,
  2, 2, 2, 2, 2, 2, 10, 0, 0, 3, 3, 0, 3, 3, 3, 2, 2, 2, 2, 2, 2, 4, 0, 0, 5,
  5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1,
  4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4,
  0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1,
  1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0,
  5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1,
  1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4,
  4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0,
  1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0,
  0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1,
  1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1,
  4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5,
  0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4,
  0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0,
  1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1,
  1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5,
  5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1,
  4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4, 0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 4, 4,
  0, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1,
  1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0,
  5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1,
  1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2,
  2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0,
  1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0,
  0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1,
  1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1,
  2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5,
  0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4,
  0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2,
  1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1,
  1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5,
  5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1,
  4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2,
  2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1,
  1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0, 5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1, 4, 0, 0,
  5, 5, 0, 1, 1, 1, 2, 2, 2, 1, 1, 1
};

/* clang-format on */

static size_t RtemsTimerReqServerFireWhen_Scope(
  void  *arg,
  char  *buf,
  size_t n
)
{
  RtemsTimerReqServerFireWhen_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope(
      RtemsTimerReqServerFireWhen_PreDesc,
      buf,
      n,
      ctx->Map.pcs
    );
  }

  return 0;
}

static T_fixture RtemsTimerReqServerFireWhen_Fixture = {
  .setup = NULL,
  .stop = NULL,
  .teardown = RtemsTimerReqServerFireWhen_Teardown_Wrap,
  .scope = RtemsTimerReqServerFireWhen_Scope,
  .initial_context = &RtemsTimerReqServerFireWhen_Instance
};

static inline RtemsTimerReqServerFireWhen_Entry
RtemsTimerReqServerFireWhen_PopEntry(
  RtemsTimerReqServerFireWhen_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return RtemsTimerReqServerFireWhen_Entries
    [ RtemsTimerReqServerFireWhen_Map[ index ] ];
}

static void RtemsTimerReqServerFireWhen_TestVariant(
  RtemsTimerReqServerFireWhen_Context *ctx
)
{
  RtemsTimerReqServerFireWhen_Pre_ServerInit_Prepare( ctx->Map.pcs[ 0 ] );
  RtemsTimerReqServerFireWhen_Pre_TODSet_Prepare( ctx, ctx->Map.pcs[ 1 ] );
  RtemsTimerReqServerFireWhen_Pre_Routine_Prepare( ctx, ctx->Map.pcs[ 2 ] );
  RtemsTimerReqServerFireWhen_Pre_ToD_Prepare( ctx, ctx->Map.pcs[ 3 ] );
  RtemsTimerReqServerFireWhen_Pre_Id_Prepare( ctx, ctx->Map.pcs[ 4 ] );
  RtemsTimerReqServerFireWhen_Pre_Class_Prepare( ctx, ctx->Map.pcs[ 5 ] );
  RtemsTimerReqServerFireWhen_Pre_State_Prepare( ctx, ctx->Map.pcs[ 6 ] );
  RtemsTimerReqServerFireWhen_Action( ctx );
  RtemsTimerReqServerFireWhen_Post_Status_Check(
    ctx,
    ctx->Map.entry.Post_Status
  );
  RtemsTimerReqServerFireWhen_Post_Class_Check(
    ctx,
    ctx->Map.entry.Post_Class
  );
  RtemsTimerReqServerFireWhen_Post_State_Check(
    ctx,
    ctx->Map.entry.Post_State
  );
  RtemsTimerReqServerFireWhen_Post_Interval_Check(
    ctx,
    ctx->Map.entry.Post_Interval
  );
  RtemsTimerReqServerFireWhen_Post_ExpirationTimePoint_Check(
    ctx,
    ctx->Map.entry.Post_ExpirationTimePoint
  );
  RtemsTimerReqServerFireWhen_Post_Routine_Check(
    ctx,
    ctx->Map.entry.Post_Routine
  );
  RtemsTimerReqServerFireWhen_Post_UserData_Check(
    ctx,
    ctx->Map.entry.Post_UserData
  );
}

/**
 * @fn void T_case_body_RtemsTimerReqServerFireWhen( void )
 */
T_TEST_CASE_FIXTURE(
  RtemsTimerReqServerFireWhen,
  &RtemsTimerReqServerFireWhen_Fixture
)
{
  RtemsTimerReqServerFireWhen_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pcs[ 0 ] = RtemsTimerReqServerFireWhen_Pre_ServerInit_Yes;
    ctx->Map.pcs[ 0 ] < RtemsTimerReqServerFireWhen_Pre_ServerInit_NA;
    ++ctx->Map.pcs[ 0 ]
  ) {
    for (
      ctx->Map.pcs[ 1 ] = RtemsTimerReqServerFireWhen_Pre_TODSet_Yes;
      ctx->Map.pcs[ 1 ] < RtemsTimerReqServerFireWhen_Pre_TODSet_NA;
      ++ctx->Map.pcs[ 1 ]
    ) {
      for (
        ctx->Map.pcs[ 2 ] = RtemsTimerReqServerFireWhen_Pre_Routine_Valid;
        ctx->Map.pcs[ 2 ] < RtemsTimerReqServerFireWhen_Pre_Routine_NA;
        ++ctx->Map.pcs[ 2 ]
      ) {
        for (
          ctx->Map.pcs[ 3 ] = RtemsTimerReqServerFireWhen_Pre_ToD_Null;
          ctx->Map.pcs[ 3 ] < RtemsTimerReqServerFireWhen_Pre_ToD_NA;
          ++ctx->Map.pcs[ 3 ]
        ) {
          for (
            ctx->Map.pcs[ 4 ] = RtemsTimerReqServerFireWhen_Pre_Id_Timer;
            ctx->Map.pcs[ 4 ] < RtemsTimerReqServerFireWhen_Pre_Id_NA;
            ++ctx->Map.pcs[ 4 ]
          ) {
            for (
              ctx->Map.pcs[ 5 ] =
                RtemsTimerReqServerFireWhen_Pre_Class_Dormant;
              ctx->Map.pcs[ 5 ] < RtemsTimerReqServerFireWhen_Pre_Class_NA;
              ++ctx->Map.pcs[ 5 ]
            ) {
              for (
                ctx->Map.pcs[ 6 ] =
                  RtemsTimerReqServerFireWhen_Pre_State_Inactive;
                ctx->Map.pcs[ 6 ] < RtemsTimerReqServerFireWhen_Pre_State_NA;
                ++ctx->Map.pcs[ 6 ]
              ) {
                ctx->Map.entry = RtemsTimerReqServerFireWhen_PopEntry( ctx );

                if ( ctx->Map.entry.Skip ) {
                  continue;
                }

                RtemsTimerReqServerFireWhen_Prepare( ctx );
                RtemsTimerReqServerFireWhen_TestVariant( ctx );
                RtemsTimerReqServerFireWhen_Cleanup( ctx );
              }
            }
          }
        }
      }
    }
  }
}

/** @} */
