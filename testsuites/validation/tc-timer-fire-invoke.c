/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RtemsTimerValFireInvoke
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
#include <string.h>
#include <rtems/score/threaddispatch.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup RtemsTimerValFireInvoke spec:/rtems/timer/val/fire-invoke
 *
 * @ingroup TestsuitesValidationNoClock1
 *
 * @brief Tests the invocation of the Timer Service Routine of a timer of each
 *   timer class.
 *
 * This test case performs the following actions:
 *
 * - Set CLOCK_REALTIME, start the timer server, and schedule one timer of each
 *   of the classes TIMER_INTERVAL, TIMER_INTERVAL_ON_TASK, TIMER_TIME_OF_DAY
 *   and TIMER_TIME_OF_DAY_ON_TASK.
 *
 *   - Set CLOCK_REALTIME forward to the expiration time point of the time of
 *     day timers without a clock tick. Check that only the time of day timers
 *     fire.
 *
 *   - Check that the Timer Service Routine of the TIMER_TIME_OF_DAY class
 *     timer ran in the clock set of the calling task with thread dispatching
 *     disabled.
 *
 *   - Check that the task of the timer server invoked the Timer Service
 *     Routine of the TIMER_TIME_OF_DAY_ON_TASK class timer.
 *
 *   - Trigger one clock tick. Check that the interval timers fire and that the
 *     time of day timers do not fire again.
 *
 *   - Check that the Timer Service Routine of the TIMER_INTERVAL class timer
 *     ran in the clock tick with thread dispatching disabled.
 *
 *   - Check that the task of the timer server invoked the Timer Service
 *     Routine of the TIMER_INTERVAL_ON_TASK class timer.
 *
 *   - Check that each Timer Service Routine received the object identifier and
 *     the user data of its timer.
 *
 *   - Clean up all used resources.
 *
 * @{
 */

typedef enum {
  INTERVAL,
  INTERVAL_ON_TASK,
  TIME_OF_DAY,
  TIME_OF_DAY_ON_TASK,
  TIMER_COUNT
} TimerIndex;

typedef struct {
  uint32_t invocations;
  bool     in_call;
  bool     dispatch_enabled;
  rtems_id executing;
  rtems_id timer_id;
  void    *user_data;
} Record;

/**
 * @brief Test context for spec:/rtems/timer/val/fire-invoke test case.
 */
typedef struct {
  /**
   * @brief This member contains the identifiers of the timers.
   */
  rtems_id timer_ids[ TIMER_COUNT ];

  /**
   * @brief This member contains the invocation record of each timer.
   */
  Record records[ TIMER_COUNT ];

  /**
   * @brief This member is true while the runner task fires timers through a
   *   clock set or a clock tick.
   */
  bool in_call;

  /**
   * @brief This member contains the identifier of the runner task.
   */
  rtems_id runner_id;
} RtemsTimerValFireInvoke_Context;

static RtemsTimerValFireInvoke_Context RtemsTimerValFireInvoke_Instance;

typedef RtemsTimerValFireInvoke_Context Context;

static const rtems_time_of_day tod_now = { 2000, 1, 1, 0, 0, 0, 0 };

static const rtems_time_of_day tod_fire = { 2000, 1, 1, 1, 0, 0, 0 };

static void Routine( rtems_id timer_id, void *user_data )
{
  Context *ctx;
  Record  *record;

  ctx = T_fixture_context();
  record = user_data;
  ++record->invocations;
  record->in_call = ctx->in_call;
  record->dispatch_enabled = _Thread_Dispatch_is_enabled();
  record->executing = rtems_task_self();
  record->timer_id = timer_id;
  record->user_data = user_data;
}

static void CheckInCall( const Context *ctx, TimerIndex i )
{
  T_true( ctx->records[ i ].in_call );
  T_false( ctx->records[ i ].dispatch_enabled );
  T_eq_u32( ctx->records[ i ].executing, ctx->runner_id );
}

static void CheckByServer( const Context *ctx, TimerIndex i )
{
  T_eq_u32( ctx->records[ i ].executing, GetTimerServerTaskId() );
  T_true( ctx->records[ i ].dispatch_enabled );
}

static void RtemsTimerValFireInvoke_Setup(
  RtemsTimerValFireInvoke_Context *ctx
)
{
  memset( ctx, 0, sizeof( *ctx ) );
  ctx->runner_id = rtems_task_self();
}

static void RtemsTimerValFireInvoke_Setup_Wrap( void *arg )
{
  RtemsTimerValFireInvoke_Context *ctx;

  ctx = arg;
  RtemsTimerValFireInvoke_Setup( ctx );
}

static T_fixture RtemsTimerValFireInvoke_Fixture = {
  .setup = RtemsTimerValFireInvoke_Setup_Wrap,
  .stop = NULL,
  .teardown = NULL,
  .scope = NULL,
  .initial_context = &RtemsTimerValFireInvoke_Instance
};

/**
 * @brief Set CLOCK_REALTIME, start the timer server, and schedule one timer of
 *   each of the classes TIMER_INTERVAL, TIMER_INTERVAL_ON_TASK,
 *   TIMER_TIME_OF_DAY and TIMER_TIME_OF_DAY_ON_TASK.
 */
static void RtemsTimerValFireInvoke_Action_0(
  RtemsTimerValFireInvoke_Context *ctx
)
{
  rtems_status_code sc;
  size_t            i;

  sc = rtems_clock_set( &tod_now );
  T_rsc_success( sc );

  (void) DeleteTimerServer();
  sc = rtems_timer_initiate_server(
    RTEMS_TIMER_SERVER_DEFAULT_PRIORITY,
    RTEMS_MINIMUM_STACK_SIZE,
    RTEMS_DEFAULT_ATTRIBUTES
  );
  T_rsc_success( sc );

  for ( i = 0; i < TIMER_COUNT; ++i ) {
    sc = rtems_timer_create(
      rtems_build_name( 'F', 'I', 'R', 'E' ),
      &ctx->timer_ids[ i ]
    );
    T_rsc_success( sc );
  }

  sc = rtems_timer_fire_after(
    ctx->timer_ids[ INTERVAL ],
    1,
    Routine,
    &ctx->records[ INTERVAL ]
  );
  T_rsc_success( sc );

  sc = rtems_timer_server_fire_after(
    ctx->timer_ids[ INTERVAL_ON_TASK ],
    1,
    Routine,
    &ctx->records[ INTERVAL_ON_TASK ]
  );
  T_rsc_success( sc );

  sc = rtems_timer_fire_when(
    ctx->timer_ids[ TIME_OF_DAY ],
    &tod_fire,
    Routine,
    &ctx->records[ TIME_OF_DAY ]
  );
  T_rsc_success( sc );

  sc = rtems_timer_server_fire_when(
    ctx->timer_ids[ TIME_OF_DAY_ON_TASK ],
    &tod_fire,
    Routine,
    &ctx->records[ TIME_OF_DAY_ON_TASK ]
  );
  T_rsc_success( sc );

  T_eq_int( GetTimerClass( ctx->timer_ids[ INTERVAL ] ), TIMER_INTERVAL );
  T_eq_int(
    GetTimerClass( ctx->timer_ids[ INTERVAL_ON_TASK ] ),
    TIMER_INTERVAL_ON_TASK
  );
  T_eq_int(
    GetTimerClass( ctx->timer_ids[ TIME_OF_DAY ] ),
    TIMER_TIME_OF_DAY
  );
  T_eq_int(
    GetTimerClass( ctx->timer_ids[ TIME_OF_DAY_ON_TASK ] ),
    TIMER_TIME_OF_DAY_ON_TASK
  );

  /*
   * Set CLOCK_REALTIME forward to the expiration time point of the time of day
   * timers without a clock tick. Check that only the time of day timers fire.
   */
  ctx->in_call = true;
  sc = rtems_clock_set( &tod_fire );
  ctx->in_call = false;
  T_rsc_success( sc );

  T_eq_u32( ctx->records[ INTERVAL ].invocations, 0 );
  T_eq_u32( ctx->records[ INTERVAL_ON_TASK ].invocations, 0 );
  T_eq_u32( ctx->records[ TIME_OF_DAY ].invocations, 1 );
  T_eq_u32( ctx->records[ TIME_OF_DAY_ON_TASK ].invocations, 1 );

  /*
   * Check that the Timer Service Routine of the TIMER_TIME_OF_DAY class timer
   * ran in the clock set of the calling task with thread dispatching disabled.
   */
  CheckInCall( ctx, TIME_OF_DAY );

  /*
   * Check that the task of the timer server invoked the Timer Service Routine
   * of the TIMER_TIME_OF_DAY_ON_TASK class timer.
   */
  CheckByServer( ctx, TIME_OF_DAY_ON_TASK );

  /*
   * Trigger one clock tick. Check that the interval timers fire and that the
   * time of day timers do not fire again.
   */
  ctx->in_call = true;
  ClockTick();
  ctx->in_call = false;

  T_eq_u32( ctx->records[ INTERVAL ].invocations, 1 );
  T_eq_u32( ctx->records[ INTERVAL_ON_TASK ].invocations, 1 );
  T_eq_u32( ctx->records[ TIME_OF_DAY ].invocations, 1 );
  T_eq_u32( ctx->records[ TIME_OF_DAY_ON_TASK ].invocations, 1 );

  /*
   * Check that the Timer Service Routine of the TIMER_INTERVAL class timer ran
   * in the clock tick with thread dispatching disabled.
   */
  CheckInCall( ctx, INTERVAL );

  /*
   * Check that the task of the timer server invoked the Timer Service Routine
   * of the TIMER_INTERVAL_ON_TASK class timer.
   */
  CheckByServer( ctx, INTERVAL_ON_TASK );

  /*
   * Check that each Timer Service Routine received the object identifier and
   * the user data of its timer.
   */
  for ( i = 0; i < TIMER_COUNT; ++i ) {
    T_eq_u32( ctx->records[ i ].timer_id, ctx->timer_ids[ i ] );
    T_eq_ptr( ctx->records[ i ].user_data, &ctx->records[ i ] );
  }

  /*
   * Clean up all used resources.
   */
  for ( i = 0; i < TIMER_COUNT; ++i ) {
    sc = rtems_timer_delete( ctx->timer_ids[ i ] );
    T_rsc_success( sc );
  }

  (void) DeleteTimerServer();
  UnsetClock();
}

/**
 * @fn void T_case_body_RtemsTimerValFireInvoke( void )
 */
T_TEST_CASE_FIXTURE(
  RtemsTimerValFireInvoke,
  &RtemsTimerValFireInvoke_Fixture
)
{
  RtemsTimerValFireInvoke_Context *ctx;

  ctx = T_fixture_context();

  RtemsTimerValFireInvoke_Action_0( ctx );
}

/** @} */
