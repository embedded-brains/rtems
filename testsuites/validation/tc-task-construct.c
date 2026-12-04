/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RtemsTaskReqConstruct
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

#include <rtems.h>
#include <string.h>

#include "tr-task-create.h"
#include "ts-config.h"
#include "tx-support.h"
#include "tx-thread-create.h"

#include <rtems/test.h>

/**
 * @defgroup RtemsTaskReqConstruct spec:/rtems/task/req/construct
 *
 * @ingroup TestsuitesValidation1
 * @ingroup TestsuitesValidationOneCpu1
 *
 * @brief Tests the action requirement of rtems_task_construct().
 *
 * @{
 */

typedef enum {
  RtemsTaskReqConstruct_Pre_Config_Valid,
  RtemsTaskReqConstruct_Pre_Config_Null,
  RtemsTaskReqConstruct_Pre_Config_NA
} RtemsTaskReqConstruct_Pre_Config;

typedef enum {
  RtemsTaskReqConstruct_Pre_TLS_Enough,
  RtemsTaskReqConstruct_Pre_TLS_TooSmall,
  RtemsTaskReqConstruct_Pre_TLS_NA
} RtemsTaskReqConstruct_Pre_TLS;

typedef enum {
  RtemsTaskReqConstruct_Pre_Stack_Enough,
  RtemsTaskReqConstruct_Pre_Stack_TooSmall,
  RtemsTaskReqConstruct_Pre_Stack_NA
} RtemsTaskReqConstruct_Pre_Stack;

typedef enum {
  RtemsTaskReqConstruct_Post_Status_InvAddr,
  RtemsTaskReqConstruct_Post_Status_TaskAccepted,
  RtemsTaskReqConstruct_Post_Status_TaskRejected,
  RtemsTaskReqConstruct_Post_Status_NA
} RtemsTaskReqConstruct_Post_Status;

typedef enum {
  RtemsTaskReqConstruct_Post_StorageFree_No,
  RtemsTaskReqConstruct_Post_StorageFree_NA
} RtemsTaskReqConstruct_Post_StorageFree;

typedef struct {
  uint8_t Skip : 1;
  uint8_t Pre_Config_NA : 1;
  uint8_t Pre_TLS_NA : 1;
  uint8_t Pre_Stack_NA : 1;
  uint8_t Post_Status : 2;
  uint8_t Post_StorageFree : 1;
} RtemsTaskReqConstruct_Entry;

#define STORAGE_COUNT 4

/**
 * @brief Test context for spec:/rtems/task/req/construct test case.
 */
typedef struct {
  /**
   * @brief This member contains the Classic API task creation test context.
   */
  TaskCreateContext tc_ctx;

  /**
   * @brief This member contains the status of the directive call.
   */
  rtems_status_code status;

  /**
   * @brief This member specifies the `config` parameter.
   */
  const rtems_task_config *config;

  /**
   * @brief This member provides the task configuration of the directive call.
   */
  rtems_task_config config_obj;

  /**
   * @brief This member provides the object referenced by the `id` parameter.
   */
  rtems_id id_obj;

  /**
   * @brief This member specifies the maximum thread-local storage size of the
   *   task configuration.
   */
  size_t maximum_tls_size;

  /**
   * @brief This member specifies the task stack size of the task
   *   configuration.
   */
  size_t stack_size;

  /**
   * @brief This member counts the storage free handler calls.
   */
  uint32_t storage_free_calls;

  /**
   * @brief This member contains the in use indicator of each task storage
   *   area.
   */
  bool storage_in_use[ STORAGE_COUNT ];

  struct {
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
    RtemsTaskReqConstruct_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} RtemsTaskReqConstruct_Context;

static RtemsTaskReqConstruct_Context RtemsTaskReqConstruct_Instance;

static const char *const RtemsTaskReqConstruct_PreDesc_Config[] =
  { "Valid", "Null", "NA" };

static const char *const RtemsTaskReqConstruct_PreDesc_TLS[] =
  { "Enough", "TooSmall", "NA" };

static const char *const RtemsTaskReqConstruct_PreDesc_Stack[] =
  { "Enough", "TooSmall", "NA" };

static const char *const *const RtemsTaskReqConstruct_PreDesc[] = {
  RtemsTaskReqConstruct_PreDesc_Config,
  RtemsTaskReqConstruct_PreDesc_TLS,
  RtemsTaskReqConstruct_PreDesc_Stack,
  NULL
};

#define NAME rtems_build_name( 'T', 'E', 'S', 'T' )

typedef RtemsTaskReqConstruct_Context Context;

static _Thread_local volatile int tls_object;

#define MAX_TLS_SIZE RTEMS_ALIGN_UP( 128, RTEMS_TASK_STORAGE_ALIGNMENT )

#define TASK_STORAGE_SIZE                   \
  RTEMS_TASK_STORAGE_SIZE(                  \
    MAX_TLS_SIZE + TEST_MINIMUM_STACK_SIZE, \
    RTEMS_FLOATING_POINT                    \
  )

RTEMS_ALIGNED( RTEMS_TASK_STORAGE_ALIGNMENT )
static char task_storage[ STORAGE_COUNT ][ TASK_STORAGE_SIZE ];

static void StorageFree( void *ptr )
{
  Context *ctx;
  size_t   i;

  ctx = &RtemsTaskReqConstruct_Instance;
  ++ctx->storage_free_calls;

  for ( i = 0; i < STORAGE_COUNT; ++i ) {
    if ( ptr == task_storage[ i ] ) {
      T_true( ctx->storage_in_use[ i ] );
      ctx->storage_in_use[ i ] = false;
      return;
    }
  }

  T_unreachable();
}

static rtems_status_code Construct(
  Context                 *ctx,
  const rtems_task_config *config,
  rtems_id                *id
)
{
  rtems_task_config storage_config;
  rtems_status_code sc;
  size_t            i;

  if ( config == NULL ) {
    return rtems_task_construct( NULL, id );
  }

  for ( i = 0; i < STORAGE_COUNT; ++i ) {
    if ( !ctx->storage_in_use[ i ] ) {
      break;
    }
  }

  T_quiet_lt_sz( i, STORAGE_COUNT );
  storage_config = *config;
  storage_config.storage_area = task_storage[ i ];
  storage_config.storage_free = StorageFree;
  storage_config.maximum_thread_local_storage_size = ctx->maximum_tls_size;
  storage_config.storage_size = RTEMS_TASK_STORAGE_SIZE(
    ctx->maximum_tls_size + ctx->stack_size,
    config->attributes
  );
  ctx->storage_in_use[ i ] = true;
  sc = rtems_task_construct( &storage_config, id );

  /*
   * The directive invokes the storage free handler only after a failed
   * thread initialization.  Other errors leave the storage area unused.
   */
  if ( sc != RTEMS_SUCCESSFUL && sc != RTEMS_UNSATISFIED ) {
    ctx->storage_in_use[ i ] = false;
  }

  return sc;
}

static size_t GetFreeStacks( ThreadCreateContext *base )
{
  Context *ctx;
  size_t   count;
  size_t   i;

  ctx = RTEMS_CONTAINER_OF( base, Context, tc_ctx.thread );
  count = 0;

  for ( i = 0; i < STORAGE_COUNT; ++i ) {
    if ( !ctx->storage_in_use[ i ] ) {
      ++count;
    }
  }

  return count;
}

static rtems_status_code Create(
  TaskCreateContext       *tc_ctx,
  const rtems_task_config *config,
  rtems_id                *id
)
{
  Context          *ctx;
  rtems_status_code sc;

  ctx = RTEMS_CONTAINER_OF( tc_ctx, Context, tc_ctx );
  sc = Construct( ctx, config, id );

  return sc;
}

static void RtemsTaskReqConstruct_Pre_Config_Prepare(
  RtemsTaskReqConstruct_Context   *ctx,
  RtemsTaskReqConstruct_Pre_Config state
)
{
  switch ( state ) {
    case RtemsTaskReqConstruct_Pre_Config_Valid: {
      /*
       * While the `config` parameter references an object of type
       * rtems_task_config.
       */
      ctx->config = &ctx->config_obj;
      break;
    }

    case RtemsTaskReqConstruct_Pre_Config_Null: {
      /*
       * While the `config` parameter is NULL.
       */
      ctx->config = NULL;
      break;
    }

    case RtemsTaskReqConstruct_Pre_Config_NA:
      break;
  }
}

static void RtemsTaskReqConstruct_Pre_TLS_Prepare(
  RtemsTaskReqConstruct_Context *ctx,
  RtemsTaskReqConstruct_Pre_TLS  state
)
{
  switch ( state ) {
    case RtemsTaskReqConstruct_Pre_TLS_Enough: {
      /*
       * While the maximum thread-local storage size of the task configuration
       * is greater than or equal to the thread-local storage size.
       */
      ctx->maximum_tls_size = MAX_TLS_SIZE;
      break;
    }

    case RtemsTaskReqConstruct_Pre_TLS_TooSmall: {
      /*
       * While the maximum thread-local storage size of the task configuration
       * is less than the thread-local storage size.
       */
      ctx->maximum_tls_size = 0;
      ctx->tc_ctx.stack_rejected = true;
      break;
    }

    case RtemsTaskReqConstruct_Pre_TLS_NA:
      break;
  }
}

static void RtemsTaskReqConstruct_Pre_Stack_Prepare(
  RtemsTaskReqConstruct_Context  *ctx,
  RtemsTaskReqConstruct_Pre_Stack state
)
{
  switch ( state ) {
    case RtemsTaskReqConstruct_Pre_Stack_Enough: {
      /*
       * While the task stack size of the task configuration is greater than or
       * equal to the configured minimum size.
       */
      ctx->stack_size = TEST_MINIMUM_STACK_SIZE;
      break;
    }

    case RtemsTaskReqConstruct_Pre_Stack_TooSmall: {
      /*
       * While the task stack size of the task configuration is less than the
       * configured minimum size.
       */
      ctx->stack_size = 0;
      ctx->tc_ctx.stack_rejected = true;
      break;
    }

    case RtemsTaskReqConstruct_Pre_Stack_NA:
      break;
  }
}

static void RtemsTaskReqConstruct_Post_Status_Check(
  RtemsTaskReqConstruct_Context    *ctx,
  RtemsTaskReqConstruct_Post_Status state
)
{
  switch ( state ) {
    case RtemsTaskReqConstruct_Post_Status_InvAddr: {
      /*
       * The return status of rtems_task_construct() shall be
       * RTEMS_INVALID_ADDRESS.
       */
      T_rsc( ctx->status, RTEMS_INVALID_ADDRESS );
      break;
    }

    case RtemsTaskReqConstruct_Post_Status_TaskAccepted: {
      /*
       * The rtems_task_construct() call shall create a task as specified by
       * spec:/rtems/task/req/create-task where the task stack preparation
       * accepts the task stack, and where the task storage area of the task
       * configuration provides the task stack and the TLS area.
       */
      RtemsTaskReqCreateTask_Run( &ctx->tc_ctx );
      break;
    }

    case RtemsTaskReqConstruct_Post_Status_TaskRejected: {
      /*
       * The rtems_task_construct() call shall create a task as specified by
       * spec:/rtems/task/req/create-task where the task stack preparation
       * rejects the task stack with the status RTEMS_INVALID_SIZE.
       */
      RtemsTaskReqCreateTask_Run( &ctx->tc_ctx );
      break;
    }

    case RtemsTaskReqConstruct_Post_Status_NA:
      break;
  }
}

static void RtemsTaskReqConstruct_Post_StorageFree_Check(
  RtemsTaskReqConstruct_Context         *ctx,
  RtemsTaskReqConstruct_Post_StorageFree state
)
{
  switch ( state ) {
    case RtemsTaskReqConstruct_Post_StorageFree_No: {
      /*
       * The storage free handler of the task configuration shall not be
       * invoked during the rtems_task_construct() call.
       */
      T_eq_u32( ctx->storage_free_calls, 0 );
      break;
    }

    case RtemsTaskReqConstruct_Post_StorageFree_NA:
      break;
  }
}

static void RtemsTaskReqConstruct_Setup( RtemsTaskReqConstruct_Context *ctx )
{
  int var;

  var = tls_object;
  RTEMS_OBFUSCATE_VARIABLE( var );
  tls_object = var;

  ctx->tc_ctx.create = Create;
  TaskCreateInitialize( &ctx->tc_ctx );
  ctx->tc_ctx.thread.get_free_stacks = GetFreeStacks;
  SetSelfPriority( PRIO_NORMAL );
}

static void RtemsTaskReqConstruct_Setup_Wrap( void *arg )
{
  RtemsTaskReqConstruct_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  RtemsTaskReqConstruct_Setup( ctx );
}

static void RtemsTaskReqConstruct_Teardown( void )
{
  RestoreRunnerPriority();
}

static void RtemsTaskReqConstruct_Teardown_Wrap( void *arg )
{
  RtemsTaskReqConstruct_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  RtemsTaskReqConstruct_Teardown();
}

static void RtemsTaskReqConstruct_Prepare( RtemsTaskReqConstruct_Context *ctx )
{
  ctx->tc_ctx.stack_rejected = false;
  ctx->tc_ctx.stack_status = RTEMS_INVALID_SIZE;
  memset( &ctx->config_obj, 0, sizeof( ctx->config_obj ) );
  ctx->config_obj.name = NAME;
  ctx->config_obj.initial_priority = PRIO_HIGH;
  ctx->config_obj.initial_modes = RTEMS_DEFAULT_MODES;
  ctx->config_obj.attributes = RTEMS_DEFAULT_ATTRIBUTES;
  ctx->id_obj = INVALID_ID;
}

static void RtemsTaskReqConstruct_Action( RtemsTaskReqConstruct_Context *ctx )
{
  ctx->storage_free_calls = 0;
  ctx->status = Construct( ctx, ctx->config, &ctx->id_obj );

  if ( ctx->status == RTEMS_SUCCESSFUL ) {
    DeleteTask( ctx->id_obj );
  }
}

/* clang-format off */

static const RtemsTaskReqConstruct_Entry
RtemsTaskReqConstruct_Entries[] = {
  { 0, 0, 0, 0, RtemsTaskReqConstruct_Post_Status_InvAddr,
    RtemsTaskReqConstruct_Post_StorageFree_No },
  { 0, 0, 0, 0, RtemsTaskReqConstruct_Post_Status_TaskRejected,
    RtemsTaskReqConstruct_Post_StorageFree_No },
  { 0, 0, 0, 0, RtemsTaskReqConstruct_Post_Status_TaskAccepted,
    RtemsTaskReqConstruct_Post_StorageFree_NA }
};

static const uint8_t
RtemsTaskReqConstruct_Map[] = {
  2, 1, 1, 1, 0, 0, 0, 0
};

/* clang-format on */

static size_t RtemsTaskReqConstruct_Scope( void *arg, char *buf, size_t n )
{
  RtemsTaskReqConstruct_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope( RtemsTaskReqConstruct_PreDesc, buf, n, ctx->Map.pcs );
  }

  return 0;
}

static T_fixture RtemsTaskReqConstruct_Fixture = {
  .setup = RtemsTaskReqConstruct_Setup_Wrap,
  .stop = NULL,
  .teardown = RtemsTaskReqConstruct_Teardown_Wrap,
  .scope = RtemsTaskReqConstruct_Scope,
  .initial_context = &RtemsTaskReqConstruct_Instance
};

static inline RtemsTaskReqConstruct_Entry RtemsTaskReqConstruct_PopEntry(
  RtemsTaskReqConstruct_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return RtemsTaskReqConstruct_Entries[ RtemsTaskReqConstruct_Map[ index ] ];
}

static void RtemsTaskReqConstruct_TestVariant(
  RtemsTaskReqConstruct_Context *ctx
)
{
  RtemsTaskReqConstruct_Pre_Config_Prepare( ctx, ctx->Map.pcs[ 0 ] );
  RtemsTaskReqConstruct_Pre_TLS_Prepare( ctx, ctx->Map.pcs[ 1 ] );
  RtemsTaskReqConstruct_Pre_Stack_Prepare( ctx, ctx->Map.pcs[ 2 ] );
  RtemsTaskReqConstruct_Action( ctx );
  RtemsTaskReqConstruct_Post_Status_Check( ctx, ctx->Map.entry.Post_Status );
  RtemsTaskReqConstruct_Post_StorageFree_Check(
    ctx,
    ctx->Map.entry.Post_StorageFree
  );
}

/**
 * @fn void T_case_body_RtemsTaskReqConstruct( void )
 */
T_TEST_CASE_FIXTURE( RtemsTaskReqConstruct, &RtemsTaskReqConstruct_Fixture )
{
  RtemsTaskReqConstruct_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pcs[ 0 ] = RtemsTaskReqConstruct_Pre_Config_Valid;
    ctx->Map.pcs[ 0 ] < RtemsTaskReqConstruct_Pre_Config_NA;
    ++ctx->Map.pcs[ 0 ]
  ) {
    for (
      ctx->Map.pcs[ 1 ] = RtemsTaskReqConstruct_Pre_TLS_Enough;
      ctx->Map.pcs[ 1 ] < RtemsTaskReqConstruct_Pre_TLS_NA;
      ++ctx->Map.pcs[ 1 ]
    ) {
      for (
        ctx->Map.pcs[ 2 ] = RtemsTaskReqConstruct_Pre_Stack_Enough;
        ctx->Map.pcs[ 2 ] < RtemsTaskReqConstruct_Pre_Stack_NA;
        ++ctx->Map.pcs[ 2 ]
      ) {
        ctx->Map.entry = RtemsTaskReqConstruct_PopEntry( ctx );
        RtemsTaskReqConstruct_Prepare( ctx );
        RtemsTaskReqConstruct_TestVariant( ctx );
      }
    }
  }
}

/** @} */
