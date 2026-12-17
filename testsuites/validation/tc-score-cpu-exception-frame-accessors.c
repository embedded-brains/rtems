/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup ScoreCpuValExceptionFrameAccessors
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
#include <setjmp.h>
#include <rtems/score/cpuimpl.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup ScoreCpuValExceptionFrameAccessors \
 *   spec:/score/cpu/val/exception-frame-accessors
 *
 * @ingroup TestsuitesValidationFpu
 *
 * @brief Tests the accessors of the exception frame.
 *
 * This test case performs the following actions:
 *
 * - Execute an illegal instruction while maskable interrupts are enabled. Let
 *   the fatal error handler read the program counter and the interrupt state
 *   of the exception frame. Let it set the program counter to a function and
 *   resume the exception.
 *
 *   - Check that the program counter of the exception frame lies in the
 *     function which executed the illegal instruction.
 *
 *   - Check that the program counter of the exception frame is the address of
 *     the function after the set. Check that the exception resume continued in
 *     the function.
 *
 *   - Check that the exception frame states that maskable interrupts were
 *     enabled.
 *
 * - Execute an illegal instruction while maskable interrupts are disabled. Let
 *   the fatal error handler read the interrupt state of the exception frame.
 *   Let it set the program counter to a function and resume the exception.
 *
 *   - Check that the exception resume continued in the function.
 *
 *   - Check that the exception frame states that maskable interrupts were
 *     disabled.
 *
 * @{
 */

/**
 * @brief Test context for spec:/score/cpu/val/exception-frame-accessors test
 *   case.
 */
typedef struct {
  /**
   * @brief This member contains the context to jump back.
   */
  jmp_buf before_trap;

  /**
   * @brief This member contains the program counter which the fatal error
   *   handler read from the exception frame.
   */
  const void *program_counter;

  /**
   * @brief This member contains the program counter which the fatal error
   *   handler read from the exception frame after the set.
   */
  const void *new_program_counter;

  /**
   * @brief This member contains the interrupt state which the fatal error
   *   handler read from the exception frame.
   */
  bool interrupts_enabled;

  /**
   * @brief This member is true, if the exception resume continued in the
   *   function.
   */
  volatile bool continued;
} ScoreCpuValExceptionFrameAccessors_Context;

static ScoreCpuValExceptionFrameAccessors_Context
  ScoreCpuValExceptionFrameAccessors_Instance;

typedef ScoreCpuValExceptionFrameAccessors_Context Context;

static RTEMS_NO_INLINE void IllegalInstruction( void )
{
  _CPU_Instruction_illegal();
}

/* Bit 0 of a function address selects the Thumb instruction set on arm */
static uintptr_t FunctionAddress( const void *function )
{
#if defined( __arm__ )
  return (uintptr_t) function & ~(uintptr_t) 1;
#else
  return (uintptr_t) function;
#endif
}

static uintptr_t IllegalBegin( void )
{
  return FunctionAddress( (const void *) (uintptr_t) IllegalInstruction );
}

static Context *trap_context;

static void Continue( void )
{
  trap_context->continued = true;
  longjmp( trap_context->before_trap, 1 );
}

static uintptr_t ContinueAddress( void )
{
  return FunctionAddress( (const void *) (uintptr_t) Continue );
}

static void Fatal(
  rtems_fatal_source source,
  rtems_fatal_code   code,
  void              *arg
)
{
  Context             *ctx;
  CPU_Exception_frame *frame;

  SetFatalHandler( NULL, NULL );
  ctx = arg;

  if ( source != RTEMS_FATAL_SOURCE_EXCEPTION ) {
    return;
  }

  frame = (CPU_Exception_frame *) code;
  ctx->program_counter = _CPU_Exception_get_program_counter( frame );
  ctx->interrupts_enabled = _CPU_Exception_are_interrupts_enabled( frame );
  _CPU_Exception_set_program_counter(
    frame,
    (const void *) (uintptr_t) Continue
  );
  ctx->new_program_counter = _CPU_Exception_get_program_counter( frame );
  _CPU_Exception_resume( frame );
}

static void Trap( Context *ctx )
{
  ctx->program_counter = NULL;
  ctx->new_program_counter = NULL;
  ctx->interrupts_enabled = false;
  ctx->continued = false;
  trap_context = ctx;
  SetFatalHandler( Fatal, ctx );

  if ( setjmp( ctx->before_trap ) == 0 ) {
    IllegalInstruction();
  }
}

static T_fixture ScoreCpuValExceptionFrameAccessors_Fixture = {
  .setup = NULL,
  .stop = NULL,
  .teardown = NULL,
  .scope = NULL,
  .initial_context = &ScoreCpuValExceptionFrameAccessors_Instance
};

/**
 * @brief Execute an illegal instruction while maskable interrupts are enabled.
 *   Let the fatal error handler read the program counter and the interrupt
 *   state of the exception frame. Let it set the program counter to a function
 *   and resume the exception.
 */
static void ScoreCpuValExceptionFrameAccessors_Action_0(
  ScoreCpuValExceptionFrameAccessors_Context *ctx
)
{
  Trap( ctx );

  /*
   * Check that the program counter of the exception frame lies in the function
   * which executed the illegal instruction.
   */
  T_ge_uptr( (uintptr_t) ctx->program_counter, IllegalBegin() );
  T_lt_uptr( (uintptr_t) ctx->program_counter, IllegalBegin() + 64 );

  /*
   * Check that the program counter of the exception frame is the address of
   * the function after the set. Check that the exception resume continued in
   * the function.
   */
  T_eq_uptr( (uintptr_t) ctx->new_program_counter, ContinueAddress() );
  T_true( ctx->continued );

  /*
   * Check that the exception frame states that maskable interrupts were
   * enabled.
   */
  T_true( ctx->interrupts_enabled );
}

/**
 * @brief Execute an illegal instruction while maskable interrupts are
 *   disabled. Let the fatal error handler read the interrupt state of the
 *   exception frame. Let it set the program counter to a function and resume
 *   the exception.
 */
static void ScoreCpuValExceptionFrameAccessors_Action_1(
  ScoreCpuValExceptionFrameAccessors_Context *ctx
)
{
  rtems_interrupt_level level;

  rtems_interrupt_local_disable( level );
  Trap( ctx );
  rtems_interrupt_local_enable( level );

  /*
   * Check that the exception resume continued in the function.
   */
  T_true( ctx->continued );

  /*
   * Check that the exception frame states that maskable interrupts were
   * disabled.
   */
  T_false( ctx->interrupts_enabled );
}

/**
 * @fn void T_case_body_ScoreCpuValExceptionFrameAccessors( void )
 */
T_TEST_CASE_FIXTURE(
  ScoreCpuValExceptionFrameAccessors,
  &ScoreCpuValExceptionFrameAccessors_Fixture
)
{
  ScoreCpuValExceptionFrameAccessors_Context *ctx;

  ctx = T_fixture_context();

  ScoreCpuValExceptionFrameAccessors_Action_0( ctx );
  ScoreCpuValExceptionFrameAccessors_Action_1( ctx );
}

/** @} */
