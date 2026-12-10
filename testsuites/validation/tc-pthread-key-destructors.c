/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup CPthreadReqKeyDestructors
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

#include <pthread.h>
#include <rtems/posix/keyimpl.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup CPthreadReqKeyDestructors spec:/c/pthread/req/key-destructors
 *
 * @ingroup TestsuitesValidationNoClock1
 * @ingroup TestsuitesValidationUnlimited0
 *
 * @brief Tests the action requirement.
 *
 * @{
 */

typedef enum {
  CPthreadReqKeyDestructors_Pre_Event_Termination,
  CPthreadReqKeyDestructors_Pre_Event_Restart,
  CPthreadReqKeyDestructors_Pre_Event_NA
} CPthreadReqKeyDestructors_Pre_Event;

typedef enum {
  CPthreadReqKeyDestructors_Pre_Destructor_Func,
  CPthreadReqKeyDestructors_Pre_Destructor_Null,
  CPthreadReqKeyDestructors_Pre_Destructor_NA
} CPthreadReqKeyDestructors_Pre_Destructor;

typedef enum {
  CPthreadReqKeyDestructors_Pre_Value_Yes,
  CPthreadReqKeyDestructors_Pre_Value_No,
  CPthreadReqKeyDestructors_Pre_Value_NA
} CPthreadReqKeyDestructors_Pre_Value;

typedef enum {
  CPthreadReqKeyDestructors_Pre_NewValue_Yes,
  CPthreadReqKeyDestructors_Pre_NewValue_No,
  CPthreadReqKeyDestructors_Pre_NewValue_NA
} CPthreadReqKeyDestructors_Pre_NewValue;

typedef enum {
  CPthreadReqKeyDestructors_Post_Calls_Two,
  CPthreadReqKeyDestructors_Post_Calls_One,
  CPthreadReqKeyDestructors_Post_Calls_None,
  CPthreadReqKeyDestructors_Post_Calls_NA
} CPthreadReqKeyDestructors_Post_Calls;

typedef enum {
  CPthreadReqKeyDestructors_Post_Value_Removed,
  CPthreadReqKeyDestructors_Post_Value_NA
} CPthreadReqKeyDestructors_Post_Value;

typedef enum {
  CPthreadReqKeyDestructors_Post_Pairs_Nop,
  CPthreadReqKeyDestructors_Post_Pairs_NA
} CPthreadReqKeyDestructors_Post_Pairs;

typedef struct {
  uint16_t Skip : 1;
  uint16_t Pre_Event_NA : 1;
  uint16_t Pre_Destructor_NA : 1;
  uint16_t Pre_Value_NA : 1;
  uint16_t Pre_NewValue_NA : 1;
  uint16_t Post_Calls : 2;
  uint16_t Post_Value : 1;
  uint16_t Post_Pairs : 1;
} CPthreadReqKeyDestructors_Entry;

/**
 * @brief Test context for spec:/c/pthread/req/key-destructors test case.
 */
typedef struct {
  /**
   * @brief This member is true, if the event is the restart of the worker
   *   task.
   */
  bool restart;

  /**
   * @brief This member specifies the destructor function of the key.
   */
  void ( *destructor )( void * );

  /**
   * @brief This member is true, if the worker task associates a value with the
   *   key.
   */
  bool associate;

  /**
   * @brief This member is true, if the destructor function associates a new
   *   value with the key when it is called the first time.
   */
  bool associate_new;

  /**
   * @brief This member contains the key created for the test.
   */
  pthread_key_t key_obj;

  /**
   * @brief This member contains the count of inactive key value pairs before
   *   the worker task associated a value with the key.
   */
  size_t pairs_before;

  /**
   * @brief This member contains the count of destructor function calls.
   */
  uint32_t destructor_calls;

  /**
   * @brief This member contains the arguments of the first two destructor
   *   function calls.
   */
  void *destructor_args[ 2 ];

  /**
   * @brief This member is true, if the worker task was restarted.
   */
  bool restarted;

  /**
   * @brief This member contains the identifier of the runner task.
   */
  rtems_id runner_id;

  /**
   * @brief This member contains the identifier of the worker task.
   */
  rtems_id worker_id;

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
    CPthreadReqKeyDestructors_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} CPthreadReqKeyDestructors_Context;

static CPthreadReqKeyDestructors_Context CPthreadReqKeyDestructors_Instance;

static const char *const CPthreadReqKeyDestructors_PreDesc_Event[] =
  { "Termination", "Restart", "NA" };

static const char *const CPthreadReqKeyDestructors_PreDesc_Destructor[] =
  { "Func", "Null", "NA" };

static const char *const CPthreadReqKeyDestructors_PreDesc_Value[] =
  { "Yes", "No", "NA" };

static const char *const CPthreadReqKeyDestructors_PreDesc_NewValue[] =
  { "Yes", "No", "NA" };

static const char *const *const CPthreadReqKeyDestructors_PreDesc[] = {
  CPthreadReqKeyDestructors_PreDesc_Event,
  CPthreadReqKeyDestructors_PreDesc_Destructor,
  CPthreadReqKeyDestructors_PreDesc_Value,
  CPthreadReqKeyDestructors_PreDesc_NewValue,
  NULL
};

typedef CPthreadReqKeyDestructors_Context Context;

static int value;

static int new_value;

static void Destructor( void *arg )
{
  Context *ctx;
  uint32_t calls;

  ctx = T_fixture_context();
  calls = ctx->destructor_calls;
  ++ctx->destructor_calls;

  if ( calls < RTEMS_ARRAY_SIZE( ctx->destructor_args ) ) {
    ctx->destructor_args[ calls ] = arg;
  }

  if ( calls == 0 && ctx->associate_new ) {
    T_eq_int( pthread_setspecific( ctx->key_obj, &new_value ), 0 );
  }
}

static void Worker( rtems_task_argument arg )
{
  Context *ctx;

  ctx = (Context *) arg;

  if ( !ctx->restarted && ctx->associate ) {
    T_eq_int( pthread_setspecific( ctx->key_obj, &value ), 0 );
  }

  SendEvents( ctx->runner_id, RTEMS_EVENT_0 );

  while ( true ) {
    (void) ReceiveAnyEvents();
  }
}

static size_t CountFreePairs( void )
{
  const Chain_Control *chain;
  const Chain_Node    *node;
  size_t               count;

  chain = &_POSIX_Keys_Keypool.Free;
  node = _Chain_Immutable_first( chain );
  count = 0;

  while ( node != _Chain_Immutable_tail( chain ) ) {
    ++count;
    node = _Chain_Immutable_next( node );
  }

  return count;
}

static void CPthreadReqKeyDestructors_Pre_Event_Prepare(
  CPthreadReqKeyDestructors_Context  *ctx,
  CPthreadReqKeyDestructors_Pre_Event state
)
{
  switch ( state ) {
    case CPthreadReqKeyDestructors_Pre_Event_Termination: {
      /*
       * While the thread terminates.
       */
      ctx->restart = false;
      break;
    }

    case CPthreadReqKeyDestructors_Pre_Event_Restart: {
      /*
       * While the thread is restarted.
       */
      ctx->restart = true;
      break;
    }

    case CPthreadReqKeyDestructors_Pre_Event_NA:
      break;
  }
}

static void CPthreadReqKeyDestructors_Pre_Destructor_Prepare(
  CPthreadReqKeyDestructors_Context       *ctx,
  CPthreadReqKeyDestructors_Pre_Destructor state
)
{
  switch ( state ) {
    case CPthreadReqKeyDestructors_Pre_Destructor_Func: {
      /*
       * While the thread-specific data key has a destructor function.
       */
      ctx->destructor = Destructor;
      break;
    }

    case CPthreadReqKeyDestructors_Pre_Destructor_Null: {
      /*
       * While the thread-specific data key has no destructor function.
       */
      ctx->destructor = NULL;
      break;
    }

    case CPthreadReqKeyDestructors_Pre_Destructor_NA:
      break;
  }
}

static void CPthreadReqKeyDestructors_Pre_Value_Prepare(
  CPthreadReqKeyDestructors_Context  *ctx,
  CPthreadReqKeyDestructors_Pre_Value state
)
{
  switch ( state ) {
    case CPthreadReqKeyDestructors_Pre_Value_Yes: {
      /*
       * While the thread has a value associated with the thread-specific data
       * key.
       */
      ctx->associate = true;
      break;
    }

    case CPthreadReqKeyDestructors_Pre_Value_No: {
      /*
       * While the thread has no value associated with the thread-specific data
       * key.
       */
      ctx->associate = false;
      break;
    }

    case CPthreadReqKeyDestructors_Pre_Value_NA:
      break;
  }
}

static void CPthreadReqKeyDestructors_Pre_NewValue_Prepare(
  CPthreadReqKeyDestructors_Context     *ctx,
  CPthreadReqKeyDestructors_Pre_NewValue state
)
{
  switch ( state ) {
    case CPthreadReqKeyDestructors_Pre_NewValue_Yes: {
      /*
       * While the destructor function associates a new value with the
       * thread-specific data key when it is called the first time.
       */
      ctx->associate_new = true;
      break;
    }

    case CPthreadReqKeyDestructors_Pre_NewValue_No: {
      /*
       * While the destructor function associates no value with the
       * thread-specific data key.
       */
      ctx->associate_new = false;
      break;
    }

    case CPthreadReqKeyDestructors_Pre_NewValue_NA:
      break;
  }
}

static void CPthreadReqKeyDestructors_Post_Calls_Check(
  CPthreadReqKeyDestructors_Context   *ctx,
  CPthreadReqKeyDestructors_Post_Calls state
)
{
  switch ( state ) {
    case CPthreadReqKeyDestructors_Post_Calls_Two: {
      /*
       * The destructor function of the thread-specific data key shall be
       * called twice, first with the value associated with the key, then with
       * the value which the destructor function associated with the key.
       */
      T_eq_u32( ctx->destructor_calls, 2 );
      T_eq_ptr( ctx->destructor_args[ 0 ], &value );
      T_eq_ptr( ctx->destructor_args[ 1 ], &new_value );
      break;
    }

    case CPthreadReqKeyDestructors_Post_Calls_One: {
      /*
       * The destructor function of the thread-specific data key shall be
       * called once with the value associated with the key.
       */
      T_eq_u32( ctx->destructor_calls, 1 );
      T_eq_ptr( ctx->destructor_args[ 0 ], &value );
      break;
    }

    case CPthreadReqKeyDestructors_Post_Calls_None: {
      /*
       * No destructor function shall be called.
       */
      T_eq_u32( ctx->destructor_calls, 0 );
      break;
    }

    case CPthreadReqKeyDestructors_Post_Calls_NA:
      break;
  }
}

static void CPthreadReqKeyDestructors_Post_Value_Check(
  CPthreadReqKeyDestructors_Context   *ctx,
  CPthreadReqKeyDestructors_Post_Value state
)
{
  const POSIX_Keys_Control *the_key;

  switch ( state ) {
    case CPthreadReqKeyDestructors_Post_Value_Removed: {
      /*
       * The thread shall have no value associated with the thread-specific
       * data key.
       */
      the_key = _POSIX_Keys_Get( ctx->key_obj );
      T_assert_not_null( the_key );
      T_true( _Chain_Is_empty( &the_key->Key_value_pairs ) );
      break;
    }

    case CPthreadReqKeyDestructors_Post_Value_NA:
      break;
  }
}

static void CPthreadReqKeyDestructors_Post_Pairs_Check(
  CPthreadReqKeyDestructors_Context   *ctx,
  CPthreadReqKeyDestructors_Post_Pairs state
)
{
  switch ( state ) {
    case CPthreadReqKeyDestructors_Post_Pairs_Nop: {
      /*
       * The count of inactive key value pairs shall be the count before the
       * thread associated a value with the thread-specific data key, see
       * CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS.
       */
      T_eq_sz( CountFreePairs(), ctx->pairs_before );
      break;
    }

    case CPthreadReqKeyDestructors_Post_Pairs_NA:
      break;
  }
}

static void CPthreadReqKeyDestructors_Setup(
  CPthreadReqKeyDestructors_Context *ctx
)
{
  ctx->runner_id = rtems_task_self();
}

static void CPthreadReqKeyDestructors_Setup_Wrap( void *arg )
{
  CPthreadReqKeyDestructors_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CPthreadReqKeyDestructors_Setup( ctx );
}

static void CPthreadReqKeyDestructors_Prepare(
  CPthreadReqKeyDestructors_Context *ctx
)
{
  ctx->destructor_calls = 0;
  ctx->destructor_args[ 0 ] = NULL;
  ctx->destructor_args[ 1 ] = NULL;
  ctx->associate_new = false;
  ctx->worker_id = 0;
}

static void CPthreadReqKeyDestructors_Action(
  CPthreadReqKeyDestructors_Context *ctx
)
{
  T_eq_int( pthread_key_create( &ctx->key_obj, ctx->destructor ), 0 );
  ctx->pairs_before = CountFreePairs();
  ctx->restarted = false;
  ctx->worker_id = CreateTask( "WORK", PRIO_HIGH );
  StartTask( ctx->worker_id, Worker, ctx );
  (void) ReceiveAnyEvents();

  if ( ctx->restart ) {
    ctx->restarted = true;
    RestartTask( ctx->worker_id, ctx );

    /*
     * The restarted worker sends the event after the thread restart
     * extensions called the destructor functions.
     */
    (void) ReceiveAnyEvents();
  } else {
    /*
     * The task deletion returns after the worker terminated, so the
     * destructor functions were called when DeleteTask() returns.
     */
    DeleteTask( ctx->worker_id );
    ctx->worker_id = 0;
  }
}

static void CPthreadReqKeyDestructors_Cleanup(
  CPthreadReqKeyDestructors_Context *ctx
)
{
  if ( ctx->worker_id != 0 ) {
    DeleteTask( ctx->worker_id );
  }

  T_eq_int( pthread_key_delete( ctx->key_obj ), 0 );
}

/* clang-format off */

static const CPthreadReqKeyDestructors_Entry
CPthreadReqKeyDestructors_Entries[] = {
  { 0, 0, 0, 0, 1, CPthreadReqKeyDestructors_Post_Calls_None,
    CPthreadReqKeyDestructors_Post_Value_Removed,
    CPthreadReqKeyDestructors_Post_Pairs_Nop },
  { 1, 0, 0, 0, 0, CPthreadReqKeyDestructors_Post_Calls_NA,
    CPthreadReqKeyDestructors_Post_Value_NA,
    CPthreadReqKeyDestructors_Post_Pairs_NA },
  { 0, 0, 0, 0, 0, CPthreadReqKeyDestructors_Post_Calls_Two,
    CPthreadReqKeyDestructors_Post_Value_Removed,
    CPthreadReqKeyDestructors_Post_Pairs_Nop },
  { 0, 0, 0, 0, 0, CPthreadReqKeyDestructors_Post_Calls_One,
    CPthreadReqKeyDestructors_Post_Value_Removed,
    CPthreadReqKeyDestructors_Post_Pairs_Nop }
};

static const uint8_t
CPthreadReqKeyDestructors_Map[] = {
  2, 3, 0, 1, 0, 1, 0, 1, 2, 3, 0, 1, 0, 1, 0, 1
};

/* clang-format on */

static size_t CPthreadReqKeyDestructors_Scope( void *arg, char *buf, size_t n )
{
  CPthreadReqKeyDestructors_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope(
      CPthreadReqKeyDestructors_PreDesc,
      buf,
      n,
      ctx->Map.pcs
    );
  }

  return 0;
}

static T_fixture CPthreadReqKeyDestructors_Fixture = {
  .setup = CPthreadReqKeyDestructors_Setup_Wrap,
  .stop = NULL,
  .teardown = NULL,
  .scope = CPthreadReqKeyDestructors_Scope,
  .initial_context = &CPthreadReqKeyDestructors_Instance
};

static inline CPthreadReqKeyDestructors_Entry
CPthreadReqKeyDestructors_PopEntry( CPthreadReqKeyDestructors_Context *ctx )
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return CPthreadReqKeyDestructors_Entries
    [ CPthreadReqKeyDestructors_Map[ index ] ];
}

static void CPthreadReqKeyDestructors_SetPreConditionStates(
  CPthreadReqKeyDestructors_Context *ctx
)
{
  ctx->Map.pcs[ 0 ] = ctx->Map.pci[ 0 ];
  ctx->Map.pcs[ 1 ] = ctx->Map.pci[ 1 ];
  ctx->Map.pcs[ 2 ] = ctx->Map.pci[ 2 ];

  if ( ctx->Map.entry.Pre_NewValue_NA ) {
    ctx->Map.pcs[ 3 ] = CPthreadReqKeyDestructors_Pre_NewValue_NA;
  } else {
    ctx->Map.pcs[ 3 ] = ctx->Map.pci[ 3 ];
  }
}

static void CPthreadReqKeyDestructors_TestVariant(
  CPthreadReqKeyDestructors_Context *ctx
)
{
  CPthreadReqKeyDestructors_Pre_Event_Prepare( ctx, ctx->Map.pcs[ 0 ] );
  CPthreadReqKeyDestructors_Pre_Destructor_Prepare( ctx, ctx->Map.pcs[ 1 ] );
  CPthreadReqKeyDestructors_Pre_Value_Prepare( ctx, ctx->Map.pcs[ 2 ] );
  CPthreadReqKeyDestructors_Pre_NewValue_Prepare( ctx, ctx->Map.pcs[ 3 ] );
  CPthreadReqKeyDestructors_Action( ctx );
  CPthreadReqKeyDestructors_Post_Calls_Check( ctx, ctx->Map.entry.Post_Calls );
  CPthreadReqKeyDestructors_Post_Value_Check( ctx, ctx->Map.entry.Post_Value );
  CPthreadReqKeyDestructors_Post_Pairs_Check( ctx, ctx->Map.entry.Post_Pairs );
}

/**
 * @fn void T_case_body_CPthreadReqKeyDestructors( void )
 */
T_TEST_CASE_FIXTURE(
  CPthreadReqKeyDestructors,
  &CPthreadReqKeyDestructors_Fixture
)
{
  CPthreadReqKeyDestructors_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pci[ 0 ] = CPthreadReqKeyDestructors_Pre_Event_Termination;
    ctx->Map.pci[ 0 ] < CPthreadReqKeyDestructors_Pre_Event_NA;
    ++ctx->Map.pci[ 0 ]
  ) {
    for (
      ctx->Map.pci[ 1 ] = CPthreadReqKeyDestructors_Pre_Destructor_Func;
      ctx->Map.pci[ 1 ] < CPthreadReqKeyDestructors_Pre_Destructor_NA;
      ++ctx->Map.pci[ 1 ]
    ) {
      for (
        ctx->Map.pci[ 2 ] = CPthreadReqKeyDestructors_Pre_Value_Yes;
        ctx->Map.pci[ 2 ] < CPthreadReqKeyDestructors_Pre_Value_NA;
        ++ctx->Map.pci[ 2 ]
      ) {
        for (
          ctx->Map.pci[ 3 ] = CPthreadReqKeyDestructors_Pre_NewValue_Yes;
          ctx->Map.pci[ 3 ] < CPthreadReqKeyDestructors_Pre_NewValue_NA;
          ++ctx->Map.pci[ 3 ]
        ) {
          ctx->Map.entry = CPthreadReqKeyDestructors_PopEntry( ctx );

          if ( ctx->Map.entry.Skip ) {
            continue;
          }

          CPthreadReqKeyDestructors_SetPreConditionStates( ctx );
          CPthreadReqKeyDestructors_Prepare( ctx );
          CPthreadReqKeyDestructors_TestVariant( ctx );
          CPthreadReqKeyDestructors_Cleanup( ctx );
        }
      }
    }
  }
}

/** @} */
