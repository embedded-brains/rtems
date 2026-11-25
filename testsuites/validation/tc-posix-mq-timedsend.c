/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup CMqueueReqTimedsend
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
#include <limits.h>
#include <mqueue.h>
#include <string.h>
#include <rtems/posix/mqueueimpl.h>

#include "tr-tq-enqueue-fifo.h"
#include "tx-support.h"
#include "tx-thread-queue.h"

#include <rtems/test.h>

/**
 * @defgroup CMqueueReqTimedsend spec:/c/mqueue/req/timedsend
 *
 * @ingroup TestsuitesValidationMqueue
 *
 * @brief Tests the action requirement of mq_timedsend().
 *
 * @{
 */

typedef enum {
  CMqueueReqTimedsend_Pre_MsgPrio_Low,
  CMqueueReqTimedsend_Pre_MsgPrio_Mid,
  CMqueueReqTimedsend_Pre_MsgPrio_High,
  CMqueueReqTimedsend_Pre_MsgPrio_TooHigh,
  CMqueueReqTimedsend_Pre_MsgPrio_NA
} CMqueueReqTimedsend_Pre_MsgPrio;

typedef enum {
  CMqueueReqTimedsend_Pre_MsgLen_Zero,
  CMqueueReqTimedsend_Pre_MsgLen_One,
  CMqueueReqTimedsend_Pre_MsgLen_Below,
  CMqueueReqTimedsend_Pre_MsgLen_Max,
  CMqueueReqTimedsend_Pre_MsgLen_TooLong,
  CMqueueReqTimedsend_Pre_MsgLen_NA
} CMqueueReqTimedsend_Pre_MsgLen;

typedef enum {
  CMqueueReqTimedsend_Pre_MqDes_Valid,
  CMqueueReqTimedsend_Pre_MqDes_Invalid,
  CMqueueReqTimedsend_Pre_MqDes_NA
} CMqueueReqTimedsend_Pre_MqDes;

typedef enum {
  CMqueueReqTimedsend_Pre_Access_ReadWrite,
  CMqueueReqTimedsend_Pre_Access_WriteOnly,
  CMqueueReqTimedsend_Pre_Access_ReadOnly,
  CMqueueReqTimedsend_Pre_Access_NA
} CMqueueReqTimedsend_Pre_Access;

typedef enum {
  CMqueueReqTimedsend_Pre_NonBlock_Yes,
  CMqueueReqTimedsend_Pre_NonBlock_No,
  CMqueueReqTimedsend_Pre_NonBlock_NA
} CMqueueReqTimedsend_Pre_NonBlock;

typedef enum {
  CMqueueReqTimedsend_Pre_Messages_Zero,
  CMqueueReqTimedsend_Pre_Messages_Some,
  CMqueueReqTimedsend_Pre_Messages_Full,
  CMqueueReqTimedsend_Pre_Messages_NA
} CMqueueReqTimedsend_Pre_Messages;

typedef enum {
  CMqueueReqTimedsend_Pre_Waiters_None,
  CMqueueReqTimedsend_Pre_Waiters_Receiver,
  CMqueueReqTimedsend_Pre_Waiters_NA
} CMqueueReqTimedsend_Pre_Waiters;

typedef enum {
  CMqueueReqTimedsend_Pre_Open_Yes,
  CMqueueReqTimedsend_Pre_Open_No,
  CMqueueReqTimedsend_Pre_Open_NA
} CMqueueReqTimedsend_Pre_Open;

typedef enum {
  CMqueueReqTimedsend_Pre_Context_Task,
  CMqueueReqTimedsend_Pre_Context_Interrupt,
  CMqueueReqTimedsend_Pre_Context_NA
} CMqueueReqTimedsend_Pre_Context;

typedef enum {
  CMqueueReqTimedsend_Post_Status_Zero,
  CMqueueReqTimedsend_Post_Status_MinusOne,
  CMqueueReqTimedsend_Post_Status_NA
} CMqueueReqTimedsend_Post_Status;

typedef enum {
  CMqueueReqTimedsend_Post_Errno_Nop,
  CMqueueReqTimedsend_Post_Errno_Inval,
  CMqueueReqTimedsend_Post_Errno_Badf,
  CMqueueReqTimedsend_Post_Errno_MsgSize,
  CMqueueReqTimedsend_Post_Errno_Again,
  CMqueueReqTimedsend_Post_Errno_NA
} CMqueueReqTimedsend_Post_Errno;

typedef enum {
  CMqueueReqTimedsend_Post_Message_Receiver,
  CMqueueReqTimedsend_Post_Message_Front,
  CMqueueReqTimedsend_Post_Message_Back,
  CMqueueReqTimedsend_Post_Message_Nop,
  CMqueueReqTimedsend_Post_Message_NA
} CMqueueReqTimedsend_Post_Message;

typedef enum {
  CMqueueReqTimedsend_Post_Priority_Low,
  CMqueueReqTimedsend_Post_Priority_Mid,
  CMqueueReqTimedsend_Post_Priority_High,
  CMqueueReqTimedsend_Post_Priority_NA
} CMqueueReqTimedsend_Post_Priority;

typedef enum {
  CMqueueReqTimedsend_Post_Size_Zero,
  CMqueueReqTimedsend_Post_Size_One,
  CMqueueReqTimedsend_Post_Size_Below,
  CMqueueReqTimedsend_Post_Size_Max,
  CMqueueReqTimedsend_Post_Size_NA
} CMqueueReqTimedsend_Post_Size;

typedef enum {
  CMqueueReqTimedsend_Post_Wait_Yes,
  CMqueueReqTimedsend_Post_Wait_No,
  CMqueueReqTimedsend_Post_Wait_NA
} CMqueueReqTimedsend_Post_Wait;

typedef enum {
  CMqueueReqTimedsend_Post_Tasks_Fifo,
  CMqueueReqTimedsend_Post_Tasks_NA
} CMqueueReqTimedsend_Post_Tasks;

typedef enum {
  CMqueueReqTimedsend_Post_Timer_Realtime,
  CMqueueReqTimedsend_Post_Timer_Inactive,
  CMqueueReqTimedsend_Post_Timer_NA
} CMqueueReqTimedsend_Post_Timer;

typedef struct {
  uint32_t Skip : 1;
  uint32_t Pre_MsgPrio_NA : 1;
  uint32_t Pre_MsgLen_NA : 1;
  uint32_t Pre_MqDes_NA : 1;
  uint32_t Pre_Access_NA : 1;
  uint32_t Pre_NonBlock_NA : 1;
  uint32_t Pre_Messages_NA : 1;
  uint32_t Pre_Waiters_NA : 1;
  uint32_t Pre_Open_NA : 1;
  uint32_t Pre_Context_NA : 1;
  uint32_t Post_Status : 2;
  uint32_t Post_Errno : 3;
  uint32_t Post_Message : 3;
  uint32_t Post_Priority : 2;
  uint32_t Post_Size : 3;
  uint32_t Post_Wait : 2;
  uint32_t Post_Tasks : 1;
  uint32_t Post_Timer : 2;
} CMqueueReqTimedsend_Entry;

#define MSG_SIZE 4

/**
 * @brief Test context for spec:/c/mqueue/req/timedsend test case.
 */
typedef struct {
  /**
   * @brief This member contains the thread queue test context.
   */
  TQContext tq_ctx;

  /**
   * @brief This member contains the message queue descriptor of the message
   *   queue created for the test.
   */
  mqd_t queue_id;

  /**
   * @brief This member references the control block of the message queue
   *   created for the test.
   */
  POSIX_Message_queue_Control *queue;

  /**
   * @brief This member contains the flags used to create the message queue.
   */
  int oflag;

  /**
   * @brief If this member is true, then the `mqdes` parameter is valid.
   */
  bool valid;

  /**
   * @brief This member contains the number of pending messages before the
   *   mq_timedsend() call.
   */
  uint32_t pending_count;

  /**
   * @brief If this member is true, then the mq_timedsend() function is called
   *   from within interrupt context.
   */
  bool interrupt;

  /**
   * @brief This member contains the identifier of the task which calls
   *   mq_timedsend().
   */
  rtems_id worker_id;

  /**
   * @brief This member references the TCB of the task which calls
   *   mq_timedsend().
   */
  rtems_tcb *worker_tcb;

  /**
   * @brief If this member is true, then the mq_timedsend() call returned.
   */
  volatile bool done;

  /**
   * @brief This member contains the identifier of the task which waits to
   *   receive a message.
   */
  rtems_id receiver_id;

  /**
   * @brief If this member is true, then the task which waits to receive a
   *   message started its call.
   */
  bool receiver_started;

  /**
   * @brief If this member is true, then the call of the task which waits to
   *   receive a message returned.
   */
  volatile bool received;

  /**
   * @brief This member contains the return value of the call of the task which
   *   waits to receive a message.
   */
  ssize_t recv_status;

  /**
   * @brief This member contains the message priority which the call of the
   *   task which waits to receive a message stored.
   */
  unsigned int recv_prio;

  /**
   * @brief This member provides the buffer of the task which waits to receive
   *   a message.
   */
  char recv_buf[ MSG_SIZE ];

  /**
   * @brief This member provides the buffer referenced by the `msg_ptr`
   *   parameter.
   */
  char msg[ MSG_SIZE + 1 ];

  /**
   * @brief This member specifies the `mqdes` parameter value.
   */
  mqd_t mqdes;

  /**
   * @brief This member specifies the `msg_len` parameter value.
   */
  size_t msg_len;

  /**
   * @brief This member specifies the `msg_prio` parameter value.
   */
  unsigned int msg_prio;

  /**
   * @brief This member contains the timer information of the calling thread.
   */
  TaskTimerInfo timer_info;

  /**
   * @brief This member contains the return value of the mq_timedsend() call.
   */
  int status;

  /**
   * @brief This member contains the value of errno after the mq_timedsend()
   *   call.
   */
  int errno_value;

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
    CMqueueReqTimedsend_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} CMqueueReqTimedsend_Context;

static CMqueueReqTimedsend_Context CMqueueReqTimedsend_Instance;

static const char *const CMqueueReqTimedsend_PreDesc_MsgPrio[] =
  { "Low", "Mid", "High", "TooHigh", "NA" };

static const char *const CMqueueReqTimedsend_PreDesc_MsgLen[] =
  { "Zero", "One", "Below", "Max", "TooLong", "NA" };

static const char *const CMqueueReqTimedsend_PreDesc_MqDes[] =
  { "Valid", "Invalid", "NA" };

static const char *const CMqueueReqTimedsend_PreDesc_Access[] =
  { "ReadWrite", "WriteOnly", "ReadOnly", "NA" };

static const char *const CMqueueReqTimedsend_PreDesc_NonBlock[] =
  { "Yes", "No", "NA" };

static const char *const CMqueueReqTimedsend_PreDesc_Messages[] =
  { "Zero", "Some", "Full", "NA" };

static const char *const CMqueueReqTimedsend_PreDesc_Waiters[] =
  { "None", "Receiver", "NA" };

static const char *const CMqueueReqTimedsend_PreDesc_Open[] =
  { "Yes", "No", "NA" };

static const char *const CMqueueReqTimedsend_PreDesc_Context[] =
  { "Task", "Interrupt", "NA" };

static const char *const *const CMqueueReqTimedsend_PreDesc[] = {
  CMqueueReqTimedsend_PreDesc_MsgPrio,
  CMqueueReqTimedsend_PreDesc_MsgLen,
  CMqueueReqTimedsend_PreDesc_MqDes,
  CMqueueReqTimedsend_PreDesc_Access,
  CMqueueReqTimedsend_PreDesc_NonBlock,
  CMqueueReqTimedsend_PreDesc_Messages,
  CMqueueReqTimedsend_PreDesc_Waiters,
  CMqueueReqTimedsend_PreDesc_Open,
  CMqueueReqTimedsend_PreDesc_Context,
  NULL
};

typedef CMqueueReqTimedsend_Context Context;

#define NAME "/mq-timedsend"

#define ERRNO_POISON -1

static const struct timespec far_future = { .tv_sec = INT64_MAX };

#define PRIO_POISON UINT_MAX

#define MAX_MSG 2

#define PRIO_MID ( MQ_PRIO_MAX / 2 )

#define SEND_BYTE 0x5a

#define FILLER_BYTE 0xa5

#define RECV_POISON 0xff

#define EVENT_RECEIVE RTEMS_EVENT_0

static Context *ToContext( TQContext *tq_ctx )
{
  return RTEMS_CONTAINER_OF( tq_ctx, Context, tq_ctx );
}

static POSIX_Message_queue_Control *GetQueue( mqd_t mqdes )
{
  return (POSIX_Message_queue_Control *) _Objects_Get_no_protection(
    (Objects_Id) mqdes,
    &_POSIX_Message_queue_Information
  );
}

static uint32_t GetPendingCount( const Context *ctx )
{
  return ctx->queue->Message_queue.number_of_pending_messages;
}

static const CORE_message_queue_Buffer *GetFirstMessage( const Context *ctx )
{
  return (const CORE_message_queue_Buffer *) _Chain_Immutable_first(
    &ctx->queue->Message_queue.Pending_messages
  );
}

static const CORE_message_queue_Buffer *GetLastMessage( const Context *ctx )
{
  return (const CORE_message_queue_Buffer *) _Chain_Immutable_last(
    &ctx->queue->Message_queue.Pending_messages
  );
}

static const CORE_message_queue_Buffer *FindSentMessage( const Context *ctx )
{
  const Chain_Control *chain;
  const Chain_Node    *node;

  chain = &ctx->queue->Message_queue.Pending_messages;
  node = _Chain_Immutable_first( chain );

  while ( node != _Chain_Immutable_tail( chain ) ) {
    const CORE_message_queue_Buffer *buffer;
    const uint8_t                   *content;

    buffer = (const CORE_message_queue_Buffer *) node;
    content = (const uint8_t *) &buffer->buffer[ 0 ];

    /* Each filler message has the maximum size */
    if ( buffer->size == 0 || content[ 0 ] == SEND_BYTE ) {
      return buffer;
    }

    node = _Chain_Immutable_next( node );
  }

  return NULL;
}

static unsigned int GetSentPriority( const Context *ctx )
{
  const CORE_message_queue_Buffer *buffer;

  if ( ctx->received ) {
    return ctx->recv_prio;
  }

  buffer = FindSentMessage( ctx );
  T_quiet_assert_not_null( buffer );

  return _POSIX_Message_queue_Priority_from_core( buffer->priority );
}

static void CheckSentContent( const Context *ctx, size_t size )
{
  const CORE_message_queue_Buffer *buffer;
  const char                      *content;

  if ( ctx->received ) {
    size_t i;

    T_eq_ssz( ctx->recv_status, (ssize_t) size );

    /* The sending call copies the message to the buffer of the receiver */
    for ( i = size; i < sizeof( ctx->recv_buf ); ++i ) {
      T_eq_u8( (uint8_t) ctx->recv_buf[ i ], RECV_POISON );
    }

    content = ctx->recv_buf;
  } else {
    buffer = FindSentMessage( ctx );
    T_quiet_assert_not_null( buffer );
    T_eq_sz( buffer->size, size );
    content = (const char *) &buffer->buffer[ 0 ];
  }

  T_eq_mem( content, ctx->msg, size );
}

static void Create( Context *ctx )
{
  static const struct mq_attr attr = {
    .mq_maxmsg = MAX_MSG,
    .mq_msgsize = MSG_SIZE
  };

  ctx->queue_id = mq_open( NAME, O_CREAT | O_EXCL | ctx->oflag, 0, &attr );
  T_assert_ne_u32( ctx->queue_id, (mqd_t) -1 );
  ctx->queue = GetQueue( ctx->queue_id );
  T_assert_not_null( ctx->queue );
}

static bool CanSend( const Context *ctx )
{
  return ( ctx->oflag & O_ACCMODE ) != O_RDONLY;
}

static bool CanReceive( const Context *ctx )
{
  return ( ctx->oflag & O_ACCMODE ) != O_WRONLY;
}

static void SetNonBlock( Context *ctx, bool non_block )
{
  struct mq_attr attr;

  memset( &attr, 0, sizeof( attr ) );
  attr.mq_flags = non_block ? O_NONBLOCK : 0;
  T_eq_int( mq_setattr( ctx->queue_id, &attr, NULL ), 0 );
}

static void DeleteQueue( Context *ctx )
{
  /* The deletion of the message queue ends each wait at it */
  T_eq_int( mq_close( ctx->queue_id ), 0 );
  T_eq_int( mq_unlink( NAME ), 0 );
  ctx->queue = NULL;
}

static void Send( Context *ctx, uint8_t byte, size_t size )
{
  char msg[ MSG_SIZE ];

  /* The message queue has space for the message */
  memset( msg, byte, sizeof( msg ) );
  T_eq_int( mq_send( ctx->queue_id, msg, size, PRIO_MID ), 0 );
}

static void SendFiller( Context *ctx )
{
  Send( ctx, FILLER_BYTE, MSG_SIZE );
}

static void CreateFull( Context *ctx )
{
  Create( ctx );
  SendFiller( ctx );
  SendFiller( ctx );
}

static void ReceiveAny( Context *ctx )
{
  char buf[ MSG_SIZE ];

  /* The message queue contains a message */
  T_ge_ssz( mq_receive( ctx->queue_id, buf, sizeof( buf ), NULL ), 0 );
}

static void StartReceiver( Context *ctx )
{
  bool non_block;

  /* The receiver waits only while the message queue blocks */
  non_block = ( ctx->oflag & O_NONBLOCK ) != 0;

  if ( non_block ) {
    SetNonBlock( ctx, false );
  }

  ctx->receiver_started = true;
  SendEvents( ctx->receiver_id, EVENT_RECEIVE );
  WaitForExecutionStop( ctx->receiver_id );
  T_false( ctx->received );

  if ( non_block ) {
    SetNonBlock( ctx, true );
  }
}

static void ReleaseWorker( Context *ctx )
{
  if ( CanReceive( ctx ) ) {
    ReceiveAny( ctx );
  } else {
    DeleteQueue( ctx );
  }

  WaitForExecutionStop( ctx->worker_id );
  T_true( ctx->done );
}

static void DoSend( Context *ctx )
{
  errno = ERRNO_POISON;
  ctx->status = mq_timedsend(
    ctx->mqdes,
    ctx->msg,
    ctx->msg_len,
    ctx->msg_prio,
    &far_future
  );
  ctx->errno_value = errno;
}

static void SendWithinISR( void *arg )
{
  Context *ctx;

  ctx = arg;
  DoSend( ctx );
  ctx->done = true;
}

static void Worker( rtems_task_argument arg )
{
  Context *ctx;

  ctx = (Context *) arg;

  while ( true ) {
    SuspendSelf();
    DoSend( ctx );
    ctx->done = true;
  }
}

static void ReceiverTask( rtems_task_argument arg )
{
  Context *ctx;

  ctx = (Context *) arg;

  while ( true ) {
    (void) ReceiveAnyEvents();
    ctx->recv_status = mq_receive(
      ctx->queue_id,
      ctx->recv_buf,
      sizeof( ctx->recv_buf ),
      &ctx->recv_prio
    );
    ctx->received = true;
  }
}

static Status_Control Enqueue( TQContext *tq_ctx, TQWait wait )
{
  Context *ctx;
  char     msg[ MSG_SIZE ];
  int      rv;

  ctx = ToContext( tq_ctx );
  (void) wait;
  memset( msg, FILLER_BYTE, sizeof( msg ) );
  rv = mq_timedsend( ctx->queue_id, msg, sizeof( msg ), 0, &far_future );

  return STATUS_BUILD( 0, rv != 0 ? errno : 0 );
}

static void EnqueueDone( TQContext *tq_ctx )
{
  Context *ctx;
  uint32_t i;

  ctx = ToContext( tq_ctx );

  if ( CanReceive( ctx ) ) {
    for ( i = 0; i < tq_ctx->how_many; ++i ) {
      ReceiveAny( ctx );
    }
  } else {
    DeleteQueue( ctx );
    CreateFull( ctx );
  }
}

static void CMqueueReqTimedsend_Pre_MsgPrio_Prepare(
  CMqueueReqTimedsend_Context    *ctx,
  CMqueueReqTimedsend_Pre_MsgPrio state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_MsgPrio_Low: {
      /*
       * While the `msg_prio` parameter is zero.
       */
      ctx->msg_prio = 0;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgPrio_Mid: {
      /*
       * While the `msg_prio` parameter is equal to the message priority of the
       * messages in the message queue.
       */
      ctx->msg_prio = PRIO_MID;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgPrio_High: {
      /*
       * While the `msg_prio` parameter is equal to MQ_PRIO_MAX minus one.
       */
      ctx->msg_prio = MQ_PRIO_MAX - 1;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgPrio_TooHigh: {
      /*
       * While the `msg_prio` parameter is equal to MQ_PRIO_MAX.
       */
      ctx->msg_prio = MQ_PRIO_MAX;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgPrio_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Pre_MsgLen_Prepare(
  CMqueueReqTimedsend_Context   *ctx,
  CMqueueReqTimedsend_Pre_MsgLen state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_MsgLen_Zero: {
      /*
       * While the `msg_len` parameter is zero.
       */
      ctx->msg_len = 0;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgLen_One: {
      /*
       * While the `msg_len` parameter is one.
       */
      ctx->msg_len = 1;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgLen_Below: {
      /*
       * While the `msg_len` parameter is greater than one and less than the
       * maximum message size of the message queue.
       */
      ctx->msg_len = MSG_SIZE - 1;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgLen_Max: {
      /*
       * While the `msg_len` parameter is equal to the maximum message size of
       * the message queue.
       */
      ctx->msg_len = MSG_SIZE;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgLen_TooLong: {
      /*
       * While the `msg_len` parameter is greater than the maximum message size
       * of the message queue.
       */
      ctx->msg_len = MSG_SIZE + 1;
      break;
    }

    case CMqueueReqTimedsend_Pre_MsgLen_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Pre_MqDes_Prepare(
  CMqueueReqTimedsend_Context  *ctx,
  CMqueueReqTimedsend_Pre_MqDes state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_MqDes_Valid: {
      /*
       * While the `mqdes` parameter is the message queue descriptor of a
       * message queue.
       */
      ctx->valid = true;
      break;
    }

    case CMqueueReqTimedsend_Pre_MqDes_Invalid: {
      /*
       * While the `mqdes` parameter is not a message queue descriptor.
       */
      ctx->valid = false;
      break;
    }

    case CMqueueReqTimedsend_Pre_MqDes_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Pre_Access_Prepare(
  CMqueueReqTimedsend_Context   *ctx,
  CMqueueReqTimedsend_Pre_Access state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_Access_ReadWrite: {
      /*
       * While the message queue is open for reading and writing.
       */
      ctx->oflag = O_RDWR;
      break;
    }

    case CMqueueReqTimedsend_Pre_Access_WriteOnly: {
      /*
       * While the message queue is open for writing only.
       */
      ctx->oflag = O_WRONLY;
      break;
    }

    case CMqueueReqTimedsend_Pre_Access_ReadOnly: {
      /*
       * While the message queue is open for reading only.
       */
      ctx->oflag = O_RDONLY;
      break;
    }

    case CMqueueReqTimedsend_Pre_Access_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Pre_NonBlock_Prepare(
  CMqueueReqTimedsend_Context     *ctx,
  CMqueueReqTimedsend_Pre_NonBlock state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_NonBlock_Yes: {
      /*
       * While the flags of the message queue contain O_NONBLOCK.
       */
      ctx->oflag |= O_NONBLOCK;
      break;
    }

    case CMqueueReqTimedsend_Pre_NonBlock_No: {
      /*
       * While the flags of the message queue do not contain O_NONBLOCK.
       */
      /* O_NONBLOCK is not set */
      break;
    }

    case CMqueueReqTimedsend_Pre_NonBlock_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Pre_Messages_Prepare(
  CMqueueReqTimedsend_Context     *ctx,
  CMqueueReqTimedsend_Pre_Messages state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_Messages_Zero: {
      /*
       * While the message queue contains no message.
       */
      Create( ctx );
      break;
    }

    case CMqueueReqTimedsend_Pre_Messages_Some: {
      /*
       * While the message queue contains at least one message and is not full.
       */
      Create( ctx );
      SendFiller( ctx );
      break;
    }

    case CMqueueReqTimedsend_Pre_Messages_Full: {
      /*
       * While the message queue is full.
       */
      Create( ctx );
      SendFiller( ctx );
      SendFiller( ctx );
      break;
    }

    case CMqueueReqTimedsend_Pre_Messages_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Pre_Waiters_Prepare(
  CMqueueReqTimedsend_Context    *ctx,
  CMqueueReqTimedsend_Pre_Waiters state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_Waiters_None: {
      /*
       * While no thread waits to receive a message from the message queue.
       */
      /* No thread waits */
      break;
    }

    case CMqueueReqTimedsend_Pre_Waiters_Receiver: {
      /*
       * While a thread waits to receive a message from the message queue.
       */
      StartReceiver( ctx );
      break;
    }

    case CMqueueReqTimedsend_Pre_Waiters_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Pre_Open_Prepare(
  CMqueueReqTimedsend_Context *ctx,
  CMqueueReqTimedsend_Pre_Open state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_Open_Yes: {
      /*
       * While the message queue is open.
       */
      /* The message queue was opened by its creation */
      break;
    }

    case CMqueueReqTimedsend_Pre_Open_No: {
      /*
       * While the message queue is not open.
       */
      T_eq_int( mq_close( ctx->queue_id ), 0 );
      break;
    }

    case CMqueueReqTimedsend_Pre_Open_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Pre_Context_Prepare(
  CMqueueReqTimedsend_Context    *ctx,
  CMqueueReqTimedsend_Pre_Context state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Pre_Context_Task: {
      /*
       * While the mq_timedsend() function is called from within task context.
       */
      ctx->interrupt = false;
      break;
    }

    case CMqueueReqTimedsend_Pre_Context_Interrupt: {
      /*
       * While the mq_timedsend() function is called from within interrupt
       * context.
       */
      ctx->interrupt = true;
      break;
    }

    case CMqueueReqTimedsend_Pre_Context_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Post_Status_Check(
  CMqueueReqTimedsend_Context    *ctx,
  CMqueueReqTimedsend_Post_Status state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Post_Status_Zero: {
      /*
       * The return value of mq_timedsend() shall be zero.
       */
      T_eq_int( ctx->status, 0 );
      break;
    }

    case CMqueueReqTimedsend_Post_Status_MinusOne: {
      /*
       * The return value of mq_timedsend() shall be minus one.
       */
      T_eq_int( ctx->status, -1 );
      break;
    }

    case CMqueueReqTimedsend_Post_Status_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Post_Errno_Check(
  CMqueueReqTimedsend_Context   *ctx,
  CMqueueReqTimedsend_Post_Errno state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Post_Errno_Nop: {
      /*
       * The value of errno shall not be modified by the mq_timedsend() call.
       */
      T_eq_int( ctx->errno_value, ERRNO_POISON );
      break;
    }

    case CMqueueReqTimedsend_Post_Errno_Inval: {
      /*
       * The value of errno shall be EINVAL.
       */
      T_eq_int( ctx->errno_value, EINVAL );
      break;
    }

    case CMqueueReqTimedsend_Post_Errno_Badf: {
      /*
       * The value of errno shall be EBADF.
       */
      T_eq_int( ctx->errno_value, EBADF );
      break;
    }

    case CMqueueReqTimedsend_Post_Errno_MsgSize: {
      /*
       * The value of errno shall be EMSGSIZE.
       */
      T_eq_int( ctx->errno_value, EMSGSIZE );
      break;
    }

    case CMqueueReqTimedsend_Post_Errno_Again: {
      /*
       * The value of errno shall be EAGAIN.
       */
      T_eq_int( ctx->errno_value, EAGAIN );
      break;
    }

    case CMqueueReqTimedsend_Post_Errno_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Post_Message_Check(
  CMqueueReqTimedsend_Context     *ctx,
  CMqueueReqTimedsend_Post_Message state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Post_Message_Receiver: {
      /*
       * The thread which waits to receive a message from the message queue
       * shall receive the message.
       */
      T_true( ctx->received );
      T_null( FindSentMessage( ctx ) );
      break;
    }

    case CMqueueReqTimedsend_Post_Message_Front: {
      /*
       * The message shall be the first message of the message queue.
       */
      T_false( ctx->received );
      T_eq_ptr( FindSentMessage( ctx ), GetFirstMessage( ctx ) );
      break;
    }

    case CMqueueReqTimedsend_Post_Message_Back: {
      /*
       * The message shall be the last message of the message queue.
       */
      T_false( ctx->received );
      T_eq_ptr( FindSentMessage( ctx ), GetLastMessage( ctx ) );
      break;
    }

    case CMqueueReqTimedsend_Post_Message_Nop: {
      /*
       * The mq_timedsend() call shall add the message neither to the message
       * queue nor to a waiting thread.
       */
      T_false( ctx->received );
      T_null( FindSentMessage( ctx ) );
      T_eq_u32( GetPendingCount( ctx ), ctx->pending_count );
      break;
    }

    case CMqueueReqTimedsend_Post_Message_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Post_Priority_Check(
  CMqueueReqTimedsend_Context      *ctx,
  CMqueueReqTimedsend_Post_Priority state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Post_Priority_Low: {
      /*
       * The message priority of the message shall be zero.
       */
      T_eq_uint( GetSentPriority( ctx ), 0 );
      break;
    }

    case CMqueueReqTimedsend_Post_Priority_Mid: {
      /*
       * The message priority of the message shall be equal to the message
       * priority of the other messages of the message queue.
       */
      T_eq_uint( GetSentPriority( ctx ), PRIO_MID );
      break;
    }

    case CMqueueReqTimedsend_Post_Priority_High: {
      /*
       * The message priority of the message shall be MQ_PRIO_MAX minus one.
       */
      T_eq_uint( GetSentPriority( ctx ), MQ_PRIO_MAX - 1 );
      break;
    }

    case CMqueueReqTimedsend_Post_Priority_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Post_Size_Check(
  CMqueueReqTimedsend_Context  *ctx,
  CMqueueReqTimedsend_Post_Size state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Post_Size_Zero: {
      /*
       * The message size of the message shall be zero.
       */
      CheckSentContent( ctx, 0 );
      break;
    }

    case CMqueueReqTimedsend_Post_Size_One: {
      /*
       * The message shall consist of the first byte referenced by the
       * `msg_ptr` parameter.
       */
      CheckSentContent( ctx, 1 );
      break;
    }

    case CMqueueReqTimedsend_Post_Size_Below: {
      /*
       * The message shall consist of the bytes referenced by the `msg_ptr`
       * parameter, which are more than one byte and less than the maximum
       * message size.
       */
      CheckSentContent( ctx, MSG_SIZE - 1 );
      break;
    }

    case CMqueueReqTimedsend_Post_Size_Max: {
      /*
       * The message shall consist of the bytes referenced by the `msg_ptr`
       * parameter of the maximum message size.
       */
      CheckSentContent( ctx, MSG_SIZE );
      break;
    }

    case CMqueueReqTimedsend_Post_Size_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Post_Wait_Check(
  CMqueueReqTimedsend_Context  *ctx,
  CMqueueReqTimedsend_Post_Wait state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Post_Wait_Yes: {
      /*
       * The calling thread shall wait for space in the message queue.
       */
      T_false( ctx->done );
      T_eq_ptr(
        ctx->worker_tcb->Wait.queue,
        &ctx->queue->Message_queue.Wait_queue.Queue
      );
      break;
    }

    case CMqueueReqTimedsend_Post_Wait_No: {
      /*
       * The mq_timedsend() call shall return.
       */
      T_true( ctx->done );
      break;
    }

    case CMqueueReqTimedsend_Post_Wait_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Post_Tasks_Check(
  CMqueueReqTimedsend_Context   *ctx,
  CMqueueReqTimedsend_Post_Tasks state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Post_Tasks_Fifo: {
      /*
       * The calling thread shall be enqueued in FIFO order as specified by
       * spec:/score/tq/req/enqueue-fifo.
       */
      ReleaseWorker( ctx );

      if ( ctx->queue == NULL ) {
        CreateFull( ctx );
      }

      ScoreTqReqEnqueueFifo_Run( &ctx->tq_ctx );
      break;
    }

    case CMqueueReqTimedsend_Post_Tasks_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Post_Timer_Check(
  CMqueueReqTimedsend_Context   *ctx,
  CMqueueReqTimedsend_Post_Timer state
)
{
  switch ( state ) {
    case CMqueueReqTimedsend_Post_Timer_Realtime: {
      /*
       * The timer of the calling thread shall be active using the
       * CLOCK_REALTIME.
       */
      T_eq_int( ctx->timer_info.state, TASK_TIMER_REALTIME );
      break;
    }

    case CMqueueReqTimedsend_Post_Timer_Inactive: {
      /*
       * The timer of the calling thread shall be inactive.
       */
      T_eq_int( ctx->timer_info.state, TASK_TIMER_INACTIVE );
      break;
    }

    case CMqueueReqTimedsend_Post_Timer_NA:
      break;
  }
}

static void CMqueueReqTimedsend_Setup( CMqueueReqTimedsend_Context *ctx )
{
  memset( ctx, 0, sizeof( *ctx ) );
  memset( ctx->msg, SEND_BYTE, sizeof( ctx->msg ) );
  ctx->tq_ctx.enqueue_prepare = TQDoNothing;
  ctx->tq_ctx.enqueue_done = EnqueueDone;
  ctx->tq_ctx.enqueue = Enqueue;
  ctx->tq_ctx.surrender = TQDoNothingSuccessfully;
  ctx->tq_ctx.convert_status = TQConvertStatusPOSIX;
  TQInitialize( &ctx->tq_ctx );
  ctx->worker_id = CreateTask( "WORK", PRIO_HIGH );
  StartTask( ctx->worker_id, Worker, ctx );
  WaitForExecutionStop( ctx->worker_id );
  ctx->worker_tcb = GetThread( ctx->worker_id );
  ctx->receiver_id = CreateTask( "RECV", PRIO_HIGH );
  StartTask( ctx->receiver_id, ReceiverTask, ctx );
  WaitForExecutionStop( ctx->receiver_id );
}

static void CMqueueReqTimedsend_Setup_Wrap( void *arg )
{
  CMqueueReqTimedsend_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CMqueueReqTimedsend_Setup( ctx );
}

static void CMqueueReqTimedsend_Teardown( CMqueueReqTimedsend_Context *ctx )
{
  DeleteTask( ctx->worker_id );
  DeleteTask( ctx->receiver_id );
  TQDestroy( &ctx->tq_ctx );
  RestoreRunnerPriority();
}

static void CMqueueReqTimedsend_Teardown_Wrap( void *arg )
{
  CMqueueReqTimedsend_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  CMqueueReqTimedsend_Teardown( ctx );
}

static void CMqueueReqTimedsend_Prepare( CMqueueReqTimedsend_Context *ctx )
{
  ctx->queue = NULL;
  ctx->oflag = O_RDWR;
  ctx->done = false;
  ctx->receiver_started = false;
  ctx->received = false;
  ctx->recv_status = -1;
  ctx->recv_prio = PRIO_POISON;
  ctx->pending_count = 0;
  memset( ctx->recv_buf, RECV_POISON, sizeof( ctx->recv_buf ) );
}

static void CMqueueReqTimedsend_Action( CMqueueReqTimedsend_Context *ctx )
{
  if ( ctx->valid ) {
    ctx->mqdes = ctx->queue_id;
    ctx->pending_count = GetPendingCount( ctx );
  } else {
    ctx->mqdes = (mqd_t) INVALID_ID;
  }

  if ( ctx->interrupt ) {
    CallWithinISR( SendWithinISR, ctx );
  } else {
    ResumeTask( ctx->worker_id );
    WaitForExecutionStop( ctx->worker_id );
    GetTaskTimerInfo( ctx->worker_id, &ctx->timer_info );
  }

  if ( ctx->receiver_started ) {
    WaitForExecutionStop( ctx->receiver_id );
  }
}

static void CMqueueReqTimedsend_Cleanup( CMqueueReqTimedsend_Context *ctx )
{
  if ( !ctx->interrupt && ctx->valid && !ctx->done ) {
    ReleaseWorker( ctx );
  }

  if ( ctx->queue != NULL ) {
    if ( ctx->queue->open_count == 0 ) {
      T_eq_u32( mq_open( NAME, O_RDWR ), ctx->queue_id );
    }

    if ( ctx->receiver_started && !ctx->received ) {
      if ( CanSend( ctx ) ) {
        Send( ctx, FILLER_BYTE, 1 );
      } else {
        DeleteQueue( ctx );
      }

      WaitForExecutionStop( ctx->receiver_id );
      T_true( ctx->received );
    }

    if ( ctx->queue != NULL ) {
      DeleteQueue( ctx );
    }
  }
}

/* clang-format off */

static const CMqueueReqTimedsend_Entry
CMqueueReqTimedsend_Entries[] = {
  { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_NA,
    CMqueueReqTimedsend_Post_Errno_NA, CMqueueReqTimedsend_Post_Message_NA,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_NA, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_NA,
    CMqueueReqTimedsend_Post_Errno_NA, CMqueueReqTimedsend_Post_Message_NA,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_NA, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Badf, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Badf, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Badf, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Badf, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Inval, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Inval, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Inval, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Inval, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Again, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Again, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_NA,
    CMqueueReqTimedsend_Post_Errno_NA, CMqueueReqTimedsend_Post_Message_Nop,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_Yes, CMqueueReqTimedsend_Post_Tasks_Fifo,
    CMqueueReqTimedsend_Post_Timer_Realtime },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_MsgSize,
    CMqueueReqTimedsend_Post_Message_Nop, CMqueueReqTimedsend_Post_Priority_NA,
    CMqueueReqTimedsend_Post_Size_NA, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_MsgSize,
    CMqueueReqTimedsend_Post_Message_Nop, CMqueueReqTimedsend_Post_Priority_NA,
    CMqueueReqTimedsend_Post_Size_NA, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_MsgSize,
    CMqueueReqTimedsend_Post_Message_Nop, CMqueueReqTimedsend_Post_Priority_NA,
    CMqueueReqTimedsend_Post_Size_NA, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_MsgSize,
    CMqueueReqTimedsend_Post_Message_Nop, CMqueueReqTimedsend_Post_Priority_NA,
    CMqueueReqTimedsend_Post_Size_NA, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Badf, CMqueueReqTimedsend_Post_Message_NA,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Badf, CMqueueReqTimedsend_Post_Message_NA,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Inval, CMqueueReqTimedsend_Post_Message_NA,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 1, 1, 1, 1, 1, 0, CMqueueReqTimedsend_Post_Status_MinusOne,
    CMqueueReqTimedsend_Post_Errno_Inval, CMqueueReqTimedsend_Post_Message_NA,
    CMqueueReqTimedsend_Post_Priority_NA, CMqueueReqTimedsend_Post_Size_NA,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Front,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Front,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Front,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Front,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_High,
    CMqueueReqTimedsend_Post_Size_Below, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_High,
    CMqueueReqTimedsend_Post_Size_Below, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Front,
    CMqueueReqTimedsend_Post_Priority_High,
    CMqueueReqTimedsend_Post_Size_Below, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Front,
    CMqueueReqTimedsend_Post_Priority_High,
    CMqueueReqTimedsend_Post_Size_Below, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Back,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Front,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop, CMqueueReqTimedsend_Post_Message_Front,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Low, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Below,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_Mid, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Zero,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_One,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_High,
    CMqueueReqTimedsend_Post_Size_Below, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_High,
    CMqueueReqTimedsend_Post_Size_Below, CMqueueReqTimedsend_Post_Wait_No,
    CMqueueReqTimedsend_Post_Tasks_NA, CMqueueReqTimedsend_Post_Timer_NA },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_Inactive },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, CMqueueReqTimedsend_Post_Status_Zero,
    CMqueueReqTimedsend_Post_Errno_Nop,
    CMqueueReqTimedsend_Post_Message_Receiver,
    CMqueueReqTimedsend_Post_Priority_High, CMqueueReqTimedsend_Post_Size_Max,
    CMqueueReqTimedsend_Post_Wait_No, CMqueueReqTimedsend_Post_Tasks_NA,
    CMqueueReqTimedsend_Post_Timer_NA }
};

static const uint8_t
CMqueueReqTimedsend_Map[] = {
  21, 22, 2, 3, 69, 70, 2, 3, 23, 24, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0,
  0, 21, 22, 2, 3, 69, 70, 2, 3, 23, 24, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0,
  0, 0, 21, 22, 2, 3, 0, 0, 0, 0, 23, 24, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0,
  0, 0, 21, 22, 2, 3, 0, 0, 0, 0, 23, 24, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0,
  0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 17,
  18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 25, 26, 2, 3, 71, 72, 2, 3, 27, 28,
  4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 25, 26, 2, 3, 71, 72, 2, 3, 27,
  28, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 25, 26, 2, 3, 0, 0, 0, 0, 27,
  28, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 25, 26, 2, 3, 0, 0, 0, 0, 27,
  28, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 29, 30, 2, 3, 73, 74, 2, 3, 31, 32, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0,
  0, 0, 29, 30, 2, 3, 73, 74, 2, 3, 31, 32, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0,
  0, 0, 0, 29, 30, 2, 3, 0, 0, 0, 0, 31, 32, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0,
  0, 0, 0, 29, 30, 2, 3, 0, 0, 0, 0, 31, 32, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0,
  0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 33, 34, 2, 3, 75, 76, 2, 3, 35,
  36, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 33, 34, 2, 3, 75, 76, 2, 3,
  35, 36, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 33, 34, 2, 3, 0, 0, 0, 0,
  35, 36, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 33, 34, 2, 3, 0, 0, 0, 0,
  35, 36, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 15, 16, 2, 3, 15, 16, 2, 3, 13, 14, 4, 5, 0, 0, 0, 0, 13, 14, 4, 5,
  0, 0, 0, 0, 15, 16, 2, 3, 15, 16, 2, 3, 13, 14, 4, 5, 0, 0, 0, 0, 13, 14, 4,
  5, 0, 0, 0, 0, 15, 16, 2, 3, 0, 0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 13, 14, 4,
  5, 0, 0, 0, 0, 15, 16, 2, 3, 0, 0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 13, 14, 4,
  5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 37, 38, 2, 3, 77, 78, 2, 3,
  39, 40, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 37, 38, 2, 3, 77, 78, 2,
  3, 39, 40, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 37, 38, 2, 3, 0, 0, 0,
  0, 39, 40, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 37, 38, 2, 3, 0, 0, 0,
  0, 39, 40, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2,
  3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 41, 42, 2, 3, 79, 80, 2, 3, 43, 44, 4, 5, 0, 0, 0, 0, 11, 10, 4,
  5, 0, 0, 0, 0, 41, 42, 2, 3, 79, 80, 2, 3, 43, 44, 4, 5, 0, 0, 0, 0, 12, 10,
  4, 5, 0, 0, 0, 0, 41, 42, 2, 3, 0, 0, 0, 0, 43, 44, 4, 5, 0, 0, 0, 0, 11, 10,
  4, 5, 0, 0, 0, 0, 41, 42, 2, 3, 0, 0, 0, 0, 43, 44, 4, 5, 0, 0, 0, 0, 12, 10,
  4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 45, 46, 2, 3, 81, 82, 2,
  3, 47, 48, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 45, 46, 2, 3, 81, 82,
  2, 3, 47, 48, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 45, 46, 2, 3, 0, 0,
  0, 0, 47, 48, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 45, 46, 2, 3, 0, 0,
  0, 0, 47, 48, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3,
  2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 49, 50, 2, 3, 83, 84, 2, 3, 51, 52, 4, 5, 0, 0, 0, 0, 11, 10,
  4, 5, 0, 0, 0, 0, 49, 50, 2, 3, 83, 84, 2, 3, 51, 52, 4, 5, 0, 0, 0, 0, 12,
  10, 4, 5, 0, 0, 0, 0, 49, 50, 2, 3, 0, 0, 0, 0, 51, 52, 4, 5, 0, 0, 0, 0, 11,
  10, 4, 5, 0, 0, 0, 0, 49, 50, 2, 3, 0, 0, 0, 0, 51, 52, 4, 5, 0, 0, 0, 0, 12,
  10, 4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 16, 2, 3, 15,
  16, 2, 3, 13, 14, 4, 5, 0, 0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 15, 16, 2, 3,
  15, 16, 2, 3, 13, 14, 4, 5, 0, 0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 15, 16, 2,
  3, 0, 0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 15, 16, 2,
  3, 0, 0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 2, 3, 2,
  3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2,
  3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 53, 54, 2, 3, 85, 86, 2, 3, 55, 56, 4, 5, 0, 0, 0, 0,
  11, 10, 4, 5, 0, 0, 0, 0, 53, 54, 2, 3, 85, 86, 2, 3, 55, 56, 4, 5, 0, 0, 0,
  0, 12, 10, 4, 5, 0, 0, 0, 0, 53, 54, 2, 3, 0, 0, 0, 0, 55, 56, 4, 5, 0, 0, 0,
  0, 11, 10, 4, 5, 0, 0, 0, 0, 53, 54, 2, 3, 0, 0, 0, 0, 55, 56, 4, 5, 0, 0, 0,
  0, 12, 10, 4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 57, 58, 2, 3,
  87, 88, 2, 3, 59, 60, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 57, 58, 2,
  3, 87, 88, 2, 3, 59, 60, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 57, 58,
  2, 3, 0, 0, 0, 0, 59, 60, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 57, 58,
  2, 3, 0, 0, 0, 0, 59, 60, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 2, 3,
  2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3,
  2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 61, 62, 2, 3, 89, 90, 2, 3, 63, 64, 4, 5, 0, 0, 0,
  0, 11, 10, 4, 5, 0, 0, 0, 0, 61, 62, 2, 3, 89, 90, 2, 3, 63, 64, 4, 5, 0, 0,
  0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 61, 62, 2, 3, 0, 0, 0, 0, 63, 64, 4, 5, 0, 0,
  0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 61, 62, 2, 3, 0, 0, 0, 0, 63, 64, 4, 5, 0, 0,
  0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 65, 66, 2,
  3, 91, 92, 2, 3, 67, 68, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 65, 66,
  2, 3, 91, 92, 2, 3, 67, 68, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 65,
  66, 2, 3, 0, 0, 0, 0, 67, 68, 4, 5, 0, 0, 0, 0, 11, 10, 4, 5, 0, 0, 0, 0, 65,
  66, 2, 3, 0, 0, 0, 0, 67, 68, 4, 5, 0, 0, 0, 0, 12, 10, 4, 5, 0, 0, 0, 0, 2,
  3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2,
  3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 15, 16, 2, 3, 15, 16, 2, 3, 13, 14, 4, 5, 0, 0,
  0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 15, 16, 2, 3, 15, 16, 2, 3, 13, 14, 4, 5, 0,
  0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 15, 16, 2, 3, 0, 0, 0, 0, 13, 14, 4, 5, 0,
  0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 15, 16, 2, 3, 0, 0, 0, 0, 13, 14, 4, 5, 0,
  0, 0, 0, 13, 14, 4, 5, 0, 0, 0, 0, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 2, 3, 2, 3, 2, 3, 1, 1, 1, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 17, 18, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 7, 6,
  7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7, 6,
  7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7, 0, 0, 0,
  0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7, 0, 0, 0, 0, 8,
  9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7, 6, 7, 6, 7, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6, 7, 6, 7, 6, 7, 6, 7, 1, 1, 1, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 19, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  6, 7, 6, 7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7,
  6, 7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7,
  0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7, 0, 0,
  0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7, 6, 7, 6, 7,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6, 7, 6, 7, 6, 7, 6, 7, 1, 1,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 19, 20, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 6, 7, 6, 7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0,
  0, 6, 7, 6, 7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6,
  7, 6, 7, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6,
  7, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7, 6,
  7, 6, 7, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6, 7, 6, 7, 6, 7, 6,
  7, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 19, 20, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 6, 7, 6, 7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9,
  0, 0, 0, 0, 6, 7, 6, 7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0,
  0, 0, 6, 7, 6, 7, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0,
  6, 7, 6, 7, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 6, 7,
  6, 7, 6, 7, 6, 7, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6, 7, 6, 7,
  6, 7, 6, 7, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 19, 20, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 6, 7, 6, 7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8,
  9, 8, 9, 0, 0, 0, 0, 6, 7, 6, 7, 6, 7, 6, 7, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8,
  9, 0, 0, 0, 0, 6, 7, 6, 7, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0,
  0, 0, 0, 6, 7, 6, 7, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0, 0, 8, 9, 8, 9, 0, 0, 0,
  0, 6, 7, 6, 7, 6, 7, 6, 7, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 6,
  7, 6, 7, 6, 7, 6, 7, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 19, 20,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};

/* clang-format on */

static size_t CMqueueReqTimedsend_Scope( void *arg, char *buf, size_t n )
{
  CMqueueReqTimedsend_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope( CMqueueReqTimedsend_PreDesc, buf, n, ctx->Map.pcs );
  }

  return 0;
}

static T_fixture CMqueueReqTimedsend_Fixture = {
  .setup = CMqueueReqTimedsend_Setup_Wrap,
  .stop = NULL,
  .teardown = CMqueueReqTimedsend_Teardown_Wrap,
  .scope = CMqueueReqTimedsend_Scope,
  .initial_context = &CMqueueReqTimedsend_Instance
};

static inline CMqueueReqTimedsend_Entry CMqueueReqTimedsend_PopEntry(
  CMqueueReqTimedsend_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return CMqueueReqTimedsend_Entries[ CMqueueReqTimedsend_Map[ index ] ];
}

static void CMqueueReqTimedsend_SetPreConditionStates(
  CMqueueReqTimedsend_Context *ctx
)
{
  ctx->Map.pcs[ 0 ] = ctx->Map.pci[ 0 ];
  ctx->Map.pcs[ 1 ] = ctx->Map.pci[ 1 ];
  ctx->Map.pcs[ 2 ] = ctx->Map.pci[ 2 ];

  if ( ctx->Map.entry.Pre_Access_NA ) {
    ctx->Map.pcs[ 3 ] = CMqueueReqTimedsend_Pre_Access_NA;
  } else {
    ctx->Map.pcs[ 3 ] = ctx->Map.pci[ 3 ];
  }

  if ( ctx->Map.entry.Pre_NonBlock_NA ) {
    ctx->Map.pcs[ 4 ] = CMqueueReqTimedsend_Pre_NonBlock_NA;
  } else {
    ctx->Map.pcs[ 4 ] = ctx->Map.pci[ 4 ];
  }

  if ( ctx->Map.entry.Pre_Messages_NA ) {
    ctx->Map.pcs[ 5 ] = CMqueueReqTimedsend_Pre_Messages_NA;
  } else {
    ctx->Map.pcs[ 5 ] = ctx->Map.pci[ 5 ];
  }

  if ( ctx->Map.entry.Pre_Waiters_NA ) {
    ctx->Map.pcs[ 6 ] = CMqueueReqTimedsend_Pre_Waiters_NA;
  } else {
    ctx->Map.pcs[ 6 ] = ctx->Map.pci[ 6 ];
  }

  if ( ctx->Map.entry.Pre_Open_NA ) {
    ctx->Map.pcs[ 7 ] = CMqueueReqTimedsend_Pre_Open_NA;
  } else {
    ctx->Map.pcs[ 7 ] = ctx->Map.pci[ 7 ];
  }

  ctx->Map.pcs[ 8 ] = ctx->Map.pci[ 8 ];
}

static void CMqueueReqTimedsend_TestVariant( CMqueueReqTimedsend_Context *ctx )
{
  CMqueueReqTimedsend_Pre_MsgPrio_Prepare( ctx, ctx->Map.pcs[ 0 ] );
  CMqueueReqTimedsend_Pre_MsgLen_Prepare( ctx, ctx->Map.pcs[ 1 ] );
  CMqueueReqTimedsend_Pre_MqDes_Prepare( ctx, ctx->Map.pcs[ 2 ] );
  CMqueueReqTimedsend_Pre_Access_Prepare( ctx, ctx->Map.pcs[ 3 ] );
  CMqueueReqTimedsend_Pre_NonBlock_Prepare( ctx, ctx->Map.pcs[ 4 ] );
  CMqueueReqTimedsend_Pre_Messages_Prepare( ctx, ctx->Map.pcs[ 5 ] );
  CMqueueReqTimedsend_Pre_Waiters_Prepare( ctx, ctx->Map.pcs[ 6 ] );
  CMqueueReqTimedsend_Pre_Open_Prepare( ctx, ctx->Map.pcs[ 7 ] );
  CMqueueReqTimedsend_Pre_Context_Prepare( ctx, ctx->Map.pcs[ 8 ] );
  CMqueueReqTimedsend_Action( ctx );
  CMqueueReqTimedsend_Post_Status_Check( ctx, ctx->Map.entry.Post_Status );
  CMqueueReqTimedsend_Post_Errno_Check( ctx, ctx->Map.entry.Post_Errno );
  CMqueueReqTimedsend_Post_Message_Check( ctx, ctx->Map.entry.Post_Message );
  CMqueueReqTimedsend_Post_Priority_Check( ctx, ctx->Map.entry.Post_Priority );
  CMqueueReqTimedsend_Post_Size_Check( ctx, ctx->Map.entry.Post_Size );
  CMqueueReqTimedsend_Post_Wait_Check( ctx, ctx->Map.entry.Post_Wait );
  CMqueueReqTimedsend_Post_Tasks_Check( ctx, ctx->Map.entry.Post_Tasks );
  CMqueueReqTimedsend_Post_Timer_Check( ctx, ctx->Map.entry.Post_Timer );
}

/**
 * @fn void T_case_body_CMqueueReqTimedsend( void )
 */
T_TEST_CASE_FIXTURE( CMqueueReqTimedsend, &CMqueueReqTimedsend_Fixture )
{
  CMqueueReqTimedsend_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pci[ 0 ] = CMqueueReqTimedsend_Pre_MsgPrio_Low;
    ctx->Map.pci[ 0 ] < CMqueueReqTimedsend_Pre_MsgPrio_NA;
    ++ctx->Map.pci[ 0 ]
  ) {
    for (
      ctx->Map.pci[ 1 ] = CMqueueReqTimedsend_Pre_MsgLen_Zero;
      ctx->Map.pci[ 1 ] < CMqueueReqTimedsend_Pre_MsgLen_NA;
      ++ctx->Map.pci[ 1 ]
    ) {
      for (
        ctx->Map.pci[ 2 ] = CMqueueReqTimedsend_Pre_MqDes_Valid;
        ctx->Map.pci[ 2 ] < CMqueueReqTimedsend_Pre_MqDes_NA;
        ++ctx->Map.pci[ 2 ]
      ) {
        for (
          ctx->Map.pci[ 3 ] = CMqueueReqTimedsend_Pre_Access_ReadWrite;
          ctx->Map.pci[ 3 ] < CMqueueReqTimedsend_Pre_Access_NA;
          ++ctx->Map.pci[ 3 ]
        ) {
          for (
            ctx->Map.pci[ 4 ] = CMqueueReqTimedsend_Pre_NonBlock_Yes;
            ctx->Map.pci[ 4 ] < CMqueueReqTimedsend_Pre_NonBlock_NA;
            ++ctx->Map.pci[ 4 ]
          ) {
            for (
              ctx->Map.pci[ 5 ] = CMqueueReqTimedsend_Pre_Messages_Zero;
              ctx->Map.pci[ 5 ] < CMqueueReqTimedsend_Pre_Messages_NA;
              ++ctx->Map.pci[ 5 ]
            ) {
              for (
                ctx->Map.pci[ 6 ] = CMqueueReqTimedsend_Pre_Waiters_None;
                ctx->Map.pci[ 6 ] < CMqueueReqTimedsend_Pre_Waiters_NA;
                ++ctx->Map.pci[ 6 ]
              ) {
                for (
                  ctx->Map.pci[ 7 ] = CMqueueReqTimedsend_Pre_Open_Yes;
                  ctx->Map.pci[ 7 ] < CMqueueReqTimedsend_Pre_Open_NA;
                  ++ctx->Map.pci[ 7 ]
                ) {
                  for (
                    ctx->Map.pci[ 8 ] = CMqueueReqTimedsend_Pre_Context_Task;
                    ctx->Map.pci[ 8 ] < CMqueueReqTimedsend_Pre_Context_NA;
                    ++ctx->Map.pci[ 8 ]
                  ) {
                    ctx->Map.entry = CMqueueReqTimedsend_PopEntry( ctx );

                    if ( ctx->Map.entry.Skip ) {
                      continue;
                    }

                    CMqueueReqTimedsend_SetPreConditionStates( ctx );
                    CMqueueReqTimedsend_Prepare( ctx );
                    CMqueueReqTimedsend_TestVariant( ctx );
                    CMqueueReqTimedsend_Cleanup( ctx );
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

/** @} */
