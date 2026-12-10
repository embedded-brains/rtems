/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup CPthreadReqKeyCreate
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
#include <rtems/posix/keyimpl.h>

#include "tx-objects.h"
#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup CPthreadReqKeyCreate spec:/c/pthread/req/key-create
 *
 * @ingroup TestsuitesValidationNoClock1
 * @ingroup TestsuitesValidationUnlimited0
 *
 * @brief Tests the action requirement of pthread_key_create().
 *
 * @{
 */

typedef enum {
  CPthreadReqKeyCreate_Pre_Destructor_Func,
  CPthreadReqKeyCreate_Pre_Destructor_Null,
  CPthreadReqKeyCreate_Pre_Destructor_NA
} CPthreadReqKeyCreate_Pre_Destructor;

typedef enum {
  CPthreadReqKeyCreate_Pre_Keys_Available,
  CPthreadReqKeyCreate_Pre_Keys_Exhausted,
  CPthreadReqKeyCreate_Pre_Keys_Extension,
  CPthreadReqKeyCreate_Pre_Keys_NoMemory,
  CPthreadReqKeyCreate_Pre_Keys_NA
} CPthreadReqKeyCreate_Pre_Keys;

typedef enum {
  CPthreadReqKeyCreate_Post_Status_Ok,
  CPthreadReqKeyCreate_Post_Status_Again,
  CPthreadReqKeyCreate_Post_Status_NA
} CPthreadReqKeyCreate_Post_Status;

typedef enum {
  CPthreadReqKeyCreate_Post_Key_Created,
  CPthreadReqKeyCreate_Post_Key_Nop,
  CPthreadReqKeyCreate_Post_Key_NA
} CPthreadReqKeyCreate_Post_Key;

typedef enum {
  CPthreadReqKeyCreate_Post_Value_Null,
  CPthreadReqKeyCreate_Post_Value_NA
} CPthreadReqKeyCreate_Post_Value;

typedef enum {
  CPthreadReqKeyCreate_Post_Destructor_Func,
  CPthreadReqKeyCreate_Post_Destructor_Null,
  CPthreadReqKeyCreate_Post_Destructor_NA
} CPthreadReqKeyCreate_Post_Destructor;

typedef struct {
  uint16_t Skip : 1;
  uint16_t Pre_Destructor_NA : 1;
  uint16_t Pre_Keys_NA : 1;
  uint16_t Post_Status : 2;
  uint16_t Post_Key : 2;
  uint16_t Post_Value : 1;
  uint16_t Post_Destructor : 2;
} CPthreadReqKeyCreate_Entry;

/**
 * @brief Test context for spec:/c/pthread/req/key-create test case.
 */
typedef struct {
  /**
   * @brief This member specifies the `destructor` parameter value.
   */
  void ( *destructor )( void * );

  /**
   * @brief This member contains the return value of the pthread_key_create()
   *   call.
   */
  int status;

  /**
   * @brief This member contains the object referenced by the `key` parameter.
   */
  pthread_key_t key_obj;

  /**
   * @brief This member contains the key objects which the test allocated to
   *   use up the inactive key objects.
   */
  TxObjects objects;

  /**
   * @brief This member specifies the allocation from the RTEMS Workspace which
   *   fails. The value zero lets every allocation succeed.
   */
  uint32_t fail_when;

  /**
   * @brief This member is true, if the call shall reuse the identifier of a
   *   deleted key.
   */
  bool reuse;

  /**
   * @brief This member contains the identifier of the deleted key.
   */
  pthread_key_t deleted_key;

  /**
   * @brief This member specifies the key with which the worker task associates
   *   a value.
   */
  pthread_key_t worker_key;

  /**
   * @brief This member contains the identifier of the runner task.
   */
  rtems_id runner_id;

  /**
   * @brief This member contains the identifier of the worker task.
   */
  rtems_id worker_id;

  /**
   * @brief This member references the TCB of the worker task.
   */
  Thread_Control *worker_tcb;

  struct {
    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 2 ];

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
    CPthreadReqKeyCreate_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} CPthreadReqKeyCreate_Context;

static CPthreadReqKeyCreate_Context CPthreadReqKeyCreate_Instance;

static const char *const CPthreadReqKeyCreate_PreDesc_Destructor[] =
  { "Func", "Null", "NA" };

static const char *const CPthreadReqKeyCreate_PreDesc_Keys[] =
  { "Available", "Exhausted", "Extension", "NoMemory", "NA" };

static const char *const *const CPthreadReqKeyCreate_PreDesc[] = {
  CPthreadReqKeyCreate_PreDesc_Destructor,
  CPthreadReqKeyCreate_PreDesc_Keys,
  NULL
};

#define KEY_POISON ( (pthread_key_t) 0xffffffff )

typedef CPthreadReqKeyCreate_Context Context;

static int worker_value;

static void Destructor( void *value )
{
  (void) value;
}

static void Worker( rtems_task_argument arg )
{
  Context *ctx;

  ctx = (Context *) arg;

  while ( true ) {
    (void) ReceiveAnyEvents();
    T_eq_int( pthread_setspecific( ctx->worker_key, &worker_value ), 0 );
    SendEvents( ctx->runner_id, RTEMS_EVENT_0 );
  }
}

static bool IsUnlimited( void )
{
  return _Objects_Is_auto_extend( &_POSIX_Keys_Information );
}

static void FillInactive( Context *ctx )
{
  _Objects_Allocator_lock();
  TxObjectsFill( &ctx->objects );
  _Objects_Allocator_unlock();
}

/*
 * Let the worker associate a value with a key, delete the key and make the
 * object of the deleted key the only inactive key object.  The action then
 * reuses the identifier of the deleted key.
 */
static void PrepareReuse( Context *ctx )
{
  size_t i;

  T_eq_int( pthread_key_create( &ctx->deleted_key, NULL ), 0 );
  ctx->worker_key = ctx->deleted_key;
  SendEvents( ctx->worker_id, RTEMS_EVENT_0 );
  (void) ReceiveAnyEvents();
  T_not_null(
    _POSIX_Keys_Key_value_find( ctx->deleted_key, ctx->worker_tcb )
  );
  T_eq_int( pthread_key_delete( ctx->deleted_key ), 0 );

  FillInactive( ctx );

  _Objects_Allocator_lock();

  for ( i = 0; i < ctx->objects.count; ++i ) {
    Objects_Control *object;

    object = ctx->objects.objects[ i ];

    if ( object != NULL && object->id == ctx->deleted_key ) {
      TxObjectsFreeAt( &ctx->objects, i );
      ctx->reuse = true;
      break;
    }
  }

  _Objects_Allocator_unlock();

  T_true( ctx->reuse );
}

static void CPthreadReqKeyCreate_Pre_Destructor_Prepare(
  CPthreadReqKeyCreate_Context       *ctx,
  CPthreadReqKeyCreate_Pre_Destructor state
)
{
  switch ( state ) {
    case CPthreadReqKeyCreate_Pre_Destructor_Func: {
      /*
       * While the `destructor` parameter references a function.
       */
      ctx->destructor = Destructor;
      break;
    }

    case CPthreadReqKeyCreate_Pre_Destructor_Null: {
      /*
       * While the `destructor` parameter is NULL.
       */
      ctx->destructor = NULL;
      break;
    }

    case CPthreadReqKeyCreate_Pre_Destructor_NA:
      break;
  }
}

static void CPthreadReqKeyCreate_Pre_Keys_Prepare(
  CPthreadReqKeyCreate_Context *ctx,
  CPthreadReqKeyCreate_Pre_Keys state
)
{
  switch ( state ) {
    case CPthreadReqKeyCreate_Pre_Keys_Available: {
      /*
       * While the object class of the thread-specific data keies has an
       * inactive object, see CONFIGURE_MAXIMUM_POSIX_KEYS.
       */
      PrepareReuse( ctx );
      break;
    }

    case CPthreadReqKeyCreate_Pre_Keys_Exhausted: {
      /*
       * While the object class of the thread-specific data keies has no
       * inactive object and is not in unlimited mode, see
       * CONFIGURE_MAXIMUM_POSIX_KEYS.
       */
      if ( IsUnlimited() ) {
        ctx->Map.skip = true;
      }

      FillInactive( ctx );
      break;
    }

    case CPthreadReqKeyCreate_Pre_Keys_Extension: {
      /*
       * While the object class of the thread-specific data keies has no
       * inactive object, is in unlimited mode and the RTEMS Workspace can
       * provide the memory for an allocation block of the class.
       */
      if ( !IsUnlimited() ) {
        ctx->Map.skip = true;
      }

      FillInactive( ctx );
      break;
    }

    case CPthreadReqKeyCreate_Pre_Keys_NoMemory: {
      /*
       * While the object class of the thread-specific data keies has no
       * inactive object, is in unlimited mode and the RTEMS Workspace cannot
       * provide the memory for an allocation block of the class.
       */
      if ( !IsUnlimited() ) {
        ctx->Map.skip = true;
      }

      FillInactive( ctx );
      ctx->fail_when = 1;
      break;
    }

    case CPthreadReqKeyCreate_Pre_Keys_NA:
      break;
  }
}

static void CPthreadReqKeyCreate_Post_Status_Check(
  CPthreadReqKeyCreate_Context    *ctx,
  CPthreadReqKeyCreate_Post_Status state
)
{
  switch ( state ) {
    case CPthreadReqKeyCreate_Post_Status_Ok: {
      /*
       * The return value of pthread_key_create() shall be zero.
       */
      T_eq_int( ctx->status, 0 );
      break;
    }

    case CPthreadReqKeyCreate_Post_Status_Again: {
      /*
       * The return value of pthread_key_create() shall be EAGAIN.
       */
      T_eq_int( ctx->status, EAGAIN );
      break;
    }

    case CPthreadReqKeyCreate_Post_Status_NA:
      break;
  }
}

static void CPthreadReqKeyCreate_Post_Key_Check(
  CPthreadReqKeyCreate_Context *ctx,
  CPthreadReqKeyCreate_Post_Key state
)
{
  const POSIX_Keys_Control *the_key;

  switch ( state ) {
    case CPthreadReqKeyCreate_Post_Key_Created: {
      /*
       * The object referenced by the `key` parameter shall be the
       * thread-specific data key created by the pthread_key_create() call.
       */
      the_key = _POSIX_Keys_Get( ctx->key_obj );
      T_assert_not_null( the_key );
      T_eq_u32( the_key->Object.id, ctx->key_obj );
      break;
    }

    case CPthreadReqKeyCreate_Post_Key_Nop: {
      /*
       * The object referenced by the `key` parameter shall not be modified.
       */
      T_eq_u32( ctx->key_obj, KEY_POISON );
      break;
    }

    case CPthreadReqKeyCreate_Post_Key_NA:
      break;
  }
}

static void CPthreadReqKeyCreate_Post_Value_Check(
  CPthreadReqKeyCreate_Context   *ctx,
  CPthreadReqKeyCreate_Post_Value state
)
{
  const POSIX_Keys_Control *the_key;

  switch ( state ) {
    case CPthreadReqKeyCreate_Post_Value_Null: {
      /*
       * The value NULL shall be associated with the created thread-specific
       * data key in each thread.
       */
      the_key = _POSIX_Keys_Get( ctx->key_obj );
      T_assert_not_null( the_key );
      T_true( _Chain_Is_empty( &the_key->Key_value_pairs ) );
      T_null( _POSIX_Keys_Key_value_find( ctx->key_obj, GetExecuting() ) );
      T_null( _POSIX_Keys_Key_value_find( ctx->key_obj, ctx->worker_tcb ) );

      if ( ctx->reuse ) {
        T_eq_u32( ctx->key_obj, ctx->deleted_key );
      }
      break;
    }

    case CPthreadReqKeyCreate_Post_Value_NA:
      break;
  }
}

static void CPthreadReqKeyCreate_Post_Destructor_Check(
  CPthreadReqKeyCreate_Context        *ctx,
  CPthreadReqKeyCreate_Post_Destructor state
)
{
  const POSIX_Keys_Control *the_key;

  switch ( state ) {
    case CPthreadReqKeyCreate_Post_Destructor_Func: {
      /*
       * The destructor function of the created thread-specific data key shall
       * be the function referenced by the `destructor` parameter.
       */
      the_key = _POSIX_Keys_Get( ctx->key_obj );
      T_assert_not_null( the_key );
      T_eq_ptr( the_key->destructor, Destructor );
      break;
    }

    case CPthreadReqKeyCreate_Post_Destructor_Null: {
      /*
       * The created thread-specific data key shall have no destructor
       * function.
       */
      the_key = _POSIX_Keys_Get( ctx->key_obj );
      T_assert_not_null( the_key );
      T_null( the_key->destructor );
      break;
    }

    case CPthreadReqKeyCreate_Post_Destructor_NA:
      break;
  }
}

static void CPthreadReqKeyCreate_Setup( CPthreadReqKeyCreate_Context *ctx )
{
  ctx->runner_id = rtems_task_self();
  ctx->worker_id = CreateTask( "WORK", PRIO_HIGH );
  ctx->worker_tcb = GetThread( ctx->worker_id );
  StartTask( ctx->worker_id, Worker, ctx );
}

static void CPthreadReqKeyCreate_Setup_Wrap( void *arg )
{
  CPthreadReqKeyCreate_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CPthreadReqKeyCreate_Setup( ctx );
}

static void CPthreadReqKeyCreate_Teardown( CPthreadReqKeyCreate_Context *ctx )
{
  DeleteTask( ctx->worker_id );
}

static void CPthreadReqKeyCreate_Teardown_Wrap( void *arg )
{
  CPthreadReqKeyCreate_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CPthreadReqKeyCreate_Teardown( ctx );
}

static void CPthreadReqKeyCreate_Prepare( CPthreadReqKeyCreate_Context *ctx )
{
  ctx->key_obj = KEY_POISON;
  ctx->status = -1;
  ctx->fail_when = 0;
  ctx->reuse = false;
  ctx->deleted_key = KEY_POISON;
  TxObjectsStart( &ctx->objects, &_POSIX_Keys_Information );
}

static void CPthreadReqKeyCreate_Action( CPthreadReqKeyCreate_Context *ctx )
{
  WorkspaceAllocationFailWhen( ctx->fail_when );
  ctx->status = pthread_key_create( &ctx->key_obj, ctx->destructor );
  WorkspaceAllocationFailWhen( 0 );
}

static void CPthreadReqKeyCreate_Cleanup( CPthreadReqKeyCreate_Context *ctx )
{
  if ( ctx->status == 0 ) {
    T_eq_int( pthread_key_delete( ctx->key_obj ), 0 );
  }

  _Objects_Allocator_lock();
  TxObjectsFreeAll( &ctx->objects );
  _Objects_Allocator_unlock();
}

/* clang-format off */

static const CPthreadReqKeyCreate_Entry
CPthreadReqKeyCreate_Entries[] = {
  { 0, 0, 0, CPthreadReqKeyCreate_Post_Status_Again,
    CPthreadReqKeyCreate_Post_Key_Nop, CPthreadReqKeyCreate_Post_Value_NA,
    CPthreadReqKeyCreate_Post_Destructor_NA },
  { 0, 0, 0, CPthreadReqKeyCreate_Post_Status_Ok,
    CPthreadReqKeyCreate_Post_Key_Created,
    CPthreadReqKeyCreate_Post_Value_Null,
    CPthreadReqKeyCreate_Post_Destructor_Func },
  { 0, 0, 0, CPthreadReqKeyCreate_Post_Status_Ok,
    CPthreadReqKeyCreate_Post_Key_Created,
    CPthreadReqKeyCreate_Post_Value_Null,
    CPthreadReqKeyCreate_Post_Destructor_Null }
};

static const uint8_t
CPthreadReqKeyCreate_Map[] = {
  1, 0, 1, 0, 2, 0, 2, 0
};

/* clang-format on */

static size_t CPthreadReqKeyCreate_Scope( void *arg, char *buf, size_t n )
{
  CPthreadReqKeyCreate_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope( CPthreadReqKeyCreate_PreDesc, buf, n, ctx->Map.pcs );
  }

  return 0;
}

static T_fixture CPthreadReqKeyCreate_Fixture = {
  .setup = CPthreadReqKeyCreate_Setup_Wrap,
  .stop = NULL,
  .teardown = CPthreadReqKeyCreate_Teardown_Wrap,
  .scope = CPthreadReqKeyCreate_Scope,
  .initial_context = &CPthreadReqKeyCreate_Instance
};

static const uint8_t CPthreadReqKeyCreate_Weights[] = { 4, 1 };

static void CPthreadReqKeyCreate_Skip(
  CPthreadReqKeyCreate_Context *ctx,
  size_t                        index
)
{
  switch ( index + 1 ) {
    case 1:
      ctx->Map.pcs[ 1 ] = CPthreadReqKeyCreate_Pre_Keys_NA - 1;
      break;
  }
}

static inline CPthreadReqKeyCreate_Entry CPthreadReqKeyCreate_PopEntry(
  CPthreadReqKeyCreate_Context *ctx
)
{
  size_t index;

  if ( ctx->Map.skip ) {
    size_t i;

    ctx->Map.skip = false;
    index = 0;

    for ( i = 0; i < 2; ++i ) {
      index += CPthreadReqKeyCreate_Weights[ i ] * ctx->Map.pcs[ i ];
    }
  } else {
    index = ctx->Map.index;
  }

  ctx->Map.index = index + 1;

  return CPthreadReqKeyCreate_Entries[ CPthreadReqKeyCreate_Map[ index ] ];
}

static void CPthreadReqKeyCreate_TestVariant(
  CPthreadReqKeyCreate_Context *ctx
)
{
  CPthreadReqKeyCreate_Pre_Destructor_Prepare( ctx, ctx->Map.pcs[ 0 ] );
  CPthreadReqKeyCreate_Pre_Keys_Prepare( ctx, ctx->Map.pcs[ 1 ] );

  if ( ctx->Map.skip ) {
    CPthreadReqKeyCreate_Skip( ctx, 1 );
    return;
  }

  CPthreadReqKeyCreate_Action( ctx );
  CPthreadReqKeyCreate_Post_Status_Check( ctx, ctx->Map.entry.Post_Status );
  CPthreadReqKeyCreate_Post_Key_Check( ctx, ctx->Map.entry.Post_Key );
  CPthreadReqKeyCreate_Post_Value_Check( ctx, ctx->Map.entry.Post_Value );
  CPthreadReqKeyCreate_Post_Destructor_Check(
    ctx,
    ctx->Map.entry.Post_Destructor
  );
}

/**
 * @fn void T_case_body_CPthreadReqKeyCreate( void )
 */
T_TEST_CASE_FIXTURE( CPthreadReqKeyCreate, &CPthreadReqKeyCreate_Fixture )
{
  CPthreadReqKeyCreate_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;
  ctx->Map.skip = false;

  for (
    ctx->Map.pcs[ 0 ] = CPthreadReqKeyCreate_Pre_Destructor_Func;
    ctx->Map.pcs[ 0 ] < CPthreadReqKeyCreate_Pre_Destructor_NA;
    ++ctx->Map.pcs[ 0 ]
  ) {
    for (
      ctx->Map.pcs[ 1 ] = CPthreadReqKeyCreate_Pre_Keys_Available;
      ctx->Map.pcs[ 1 ] < CPthreadReqKeyCreate_Pre_Keys_NA;
      ++ctx->Map.pcs[ 1 ]
    ) {
      ctx->Map.entry = CPthreadReqKeyCreate_PopEntry( ctx );
      CPthreadReqKeyCreate_Prepare( ctx );
      CPthreadReqKeyCreate_TestVariant( ctx );
      CPthreadReqKeyCreate_Cleanup( ctx );
    }
  }
}

/** @} */
