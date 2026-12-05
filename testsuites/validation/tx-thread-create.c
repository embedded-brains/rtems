/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSTestSuitesValidation
 *
 * @brief This source file contains the implementation of the thread creation
 *   test framework.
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

#include "tx-thread-create.h"

#include <rtems/test.h>

#include <string.h>

#include <rtems/rtems/tasksimpl.h>
#include <rtems/score/isrlevel.h>
#include <rtems/score/threadimpl.h>

#include <rtems/test-thread-queue.h>

#define TLS_DATA_VALUE 0x5a5a

static _Thread_local int tls_data = TLS_DATA_VALUE;

static _Thread_local int tls_bss;

static volatile double double_object;

static RTEMS_NO_INLINE void UseFloatingPointUnit( void )
{
  double_object = ( 123.0 * double_object + double_object / 123.0 ) / 2.0;
}

void ThreadCreateInitialize( ThreadCreateContext *ctx )
{
  ctx->runner_id = rtems_task_self();
  ThreadCreateReset( ctx );
}

void ThreadCreateDestroy( ThreadCreateContext *ctx )
{
  (void) ctx;
}

void ThreadCreateReset( ThreadCreateContext *ctx )
{
  memset( &ctx->observation, 0, sizeof( ctx->observation ) );
}

void ThreadCreateBody( ThreadCreateContext *ctx )
{
  ThreadCreateObservation *obs;
  Thread_Control          *executing;

  obs = &ctx->observation;
  executing = _Thread_Get_executing();
  obs->isr_level = _ISR_Get_level();
  obs->priority = _Thread_Get_priority( executing );
  obs->home_scheduler = _Thread_Scheduler_get_home( executing );
  obs->preemptible = executing->is_preemptible;
  obs->tls_data = tls_data;
  obs->tls_bss = tls_bss;

  /*
   * A thread which reuses the thread-local storage area of this thread
   * without an initialization observes these values.
   */
  tls_data = 0;
  tls_bss = TLS_DATA_VALUE;

  /*
   * The use of the floating-point unit by a thread without a floating-point
   * context may result in an unrecoverable fatal error.
   */
  if ( ctx->request.floating_point ) {
    UseFloatingPointUnit();
  }

  obs->ran = true;
  SendEvents( ctx->runner_id, RTEMS_EVENT_0 );
}

void ThreadCreateWait( ThreadCreateContext *ctx )
{
  ReceiveAllEvents( RTEMS_EVENT_0 );
  T_true( ctx->observation.ran );
}

int ThreadCreateExpectedTLSData( void )
{
  return TLS_DATA_VALUE;
}

static void TaskBody( rtems_task_argument arg )
{
  TaskCreateContext *ctx;

  ctx = (TaskCreateContext *) arg;
  ThreadCreateBody( &ctx->thread );
  SuspendSelf();
}

static Status_Control TaskCreateThread( ThreadCreateContext *base )
{
  TaskCreateContext      *ctx;
  const ThreadCreateRequest *request;
  rtems_task_config       config;
  rtems_status_code       sc;

  ctx = RTEMS_CONTAINER_OF( base, TaskCreateContext, thread );
  request = &base->request;
  memset( &config, 0, sizeof( config ) );
  config.name = rtems_build_name( 'T', 'C', 'R', 'T' );
  config.initial_priority = _RTEMS_Priority_From_core(
    _Thread_Scheduler_get_home( _Thread_Get_executing() ),
    request->priority
  );
  config.maximum_thread_local_storage_size = TEST_MAXIMUM_TLS_SIZE;

  if ( request->preemptible ) {
    config.initial_modes = RTEMS_PREEMPT;
  } else {
    config.initial_modes = RTEMS_NO_PREEMPT;
  }

  if ( request->interrupts_disabled ) {
    config.initial_modes |= RTEMS_INTERRUPT_LEVEL( 1 );
  }

  if ( request->floating_point ) {
    config.attributes = RTEMS_FLOATING_POINT;
  } else {
    config.attributes = RTEMS_DEFAULT_ATTRIBUTES;
  }

  ctx->thread_id = INVALID_ID;
  sc = ( *ctx->create )( ctx, &config, &ctx->thread_id );

  if ( sc == RTEMS_SUCCESSFUL ) {
    StartTask( ctx->thread_id, TaskBody, ctx );
  }

  return STATUS_BUILD( sc, 0 );
}

static void TaskDestroyThread( ThreadCreateContext *base )
{
  TaskCreateContext *ctx;

  ctx = RTEMS_CONTAINER_OF( base, TaskCreateContext, thread );
  DeleteTask( ctx->thread_id );
  ctx->thread_id = INVALID_ID;
}

static size_t TaskGetFreeStacks( ThreadCreateContext *base )
{
  (void) base;

  return test_task_stack_free_count();
}

void TaskCreateInitialize( TaskCreateContext *ctx )
{
  ctx->thread.get_free_stacks = TaskGetFreeStacks;
  ctx->thread.create = TaskCreateThread;
  ctx->thread.destroy = TaskDestroyThread;
  ctx->thread.convert_status = TQConvertStatusClassic;
  ctx->thread.can_disable_floating_point = true;
  ctx->thread.can_disable_preemption = true;
  ctx->thread.can_disable_interrupts = true;
  ctx->thread_id = INVALID_ID;
  ctx->stack_rejected = false;
  ctx->stack_status = RTEMS_SUCCESSFUL;
  ThreadCreateInitialize( &ctx->thread );
}
