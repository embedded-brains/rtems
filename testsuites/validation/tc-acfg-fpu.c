/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup AcfgValAcfgFpu
 */

/*
 * Copyright (C) 2025 embedded brains GmbH & Co. KG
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

#include <fenv.h>
#include <float.h>
#include <math.h>
#include <rtems.h>
#include <setjmp.h>
#include <rtems/score/cpuimpl.h>
#include <rtems/score/threaddispatch.h>

#include "tx-support.h"

#include <rtems/test.h>

/**
 * @defgroup AcfgValAcfgFpu spec:/acfg/val/acfg-fpu
 *
 * @ingroup TestsuitesValidationFpu
 *
 * @brief Tests the effect of application configuration options related to the
 *   floating-point unit.
 *
 * This test case performs the following actions:
 *
 * - Validate effects of the CONFIGURE_SIGNAL_FLOATING_POINT_EXCEPTIONS
 *   application configuration option. Start a worker task. Let the worker task
 *   catch signals. Provoke a floating-point exception. Process the signal set,
 *   save it, and restart the worker task. Exit the worker task. Resume on
 *   runner.
 *
 *   - Where the processor raises a floating-point exception trap, check that
 *     the signal set specified by CONFIGURE_SIGNAL_FLOATING_POINT_EXCEPTIONS
 *     was delivered as a result of a floating-point exception.
 *
 *   - Where the processor raises no floating-point exception trap, check that
 *     no signal set was delivered and that the result is a NaN. Where the
 *     processor has a floating-point unit, check that the invalid operation
 *     flag is set.
 *
 * - Validate effects of the CONFIGURE_SIGNAL_FLOATING_POINT_EXCEPTIONS
 *   application configuration option. Start a worker task. Let the worker task
 *   catch signals. Provoke a floating-point exception through inexact
 *   rounding. Process the signal set, save it, and restart the worker task.
 *   Exit the worker task. Resume on runner.
 *
 *   - Where the processor raises a floating-point exception trap, check that
 *     the signal set specified by CONFIGURE_SIGNAL_FLOATING_POINT_EXCEPTIONS
 *     was delivered as a result of a floating-point exception.
 *
 *   - Where the processor raises no floating-point exception trap, check that
 *     no signal set was delivered. Where the processor has a floating-point
 *     unit, check that the inexact flag is set.
 *
 * - Do not catch signals. Provoke a floating-point exception. Check that the
 *   expected fatal error occurred.
 *
 *   - Check that the expected fatal source is present.
 *
 *   - Check that the expected fatal code is present.
 *
 * - Do not catch signals. Disable thread dispatching. Provoke a floating-point
 *   exception. Check that the expected fatal error occurred.
 *
 *   - Check that the expected fatal source is present.
 *
 * - Do not catch signals. Where the processor is an e6500, set an invalid
 *   operation exception bit and its enable bit in the FPSCR while the
 *   floating-point options of the task are cleared. Provoke a
 *   non-floating-point exception. Check that the expected fatal error
 *   occurred.
 *
 *   - Check that the expected fatal source is present.
 *
 * - Do not catch signals. Disable interrupts. Provoke a floating-point
 *   exception. Check that the expected fatal error occurred.
 *
 *   - Check that the expected fatal source is present.
 *
 * - Do not catch signals. Enable all floating-point options. Provoke a
 *   non-floating-point exception. Check that the expected fatal error
 *   occurred.
 *
 *   - Check that the expected fatal source is present.
 *
 * - Do not catch signals. Where the architecture is SPARC and the processor
 *   has a floating-point unit, execute a quad-precision floating-point
 *   operation, which the floating-point unit does not implement. Check that
 *   the expected fatal error occurred.
 *
 *   - Where the architecture is SPARC and the processor has a floating-point
 *     unit, check that the expected fatal source is present.
 *
 * - Start a worker task. Let the worker task catch signals. Raise the inexact
 *   exception flag while the inexact option is cleared. Set the inexact
 *   option. Exit the worker task.
 *
 *   - Check that the directive returned and that no signal set was delivered.
 *
 * - Start a worker task with only the inexact option set. Let the worker task
 *   catch signals. Provoke an inexact result. Start a worker task with every
 *   option set except the options of the exceptions which the operation
 *   raises. Provoke an inexact result again.
 *
 *   - Where the processor raises a floating-point exception trap, check that
 *     the signal set was delivered for the enabled option.
 *
 *   - Where the processor raises no floating-point exception trap, check that
 *     no signal set was delivered for the enabled option.
 *
 *   - Check that no signal set was delivered for the disabled options. Where
 *     the floating-point environment provides the exception flag, check that
 *     the operation raised it.
 *
 * - Start a worker task with only the invalid operation option set. Let the
 *   worker task catch signals. Provoke an invalid operation. Start a worker
 *   task with every option set except the options of the exceptions which the
 *   operation raises. Provoke an invalid operation again.
 *
 *   - Where the processor raises a floating-point exception trap, check that
 *     the signal set was delivered for the enabled option.
 *
 *   - Where the processor raises no floating-point exception trap, check that
 *     no signal set was delivered for the enabled option.
 *
 *   - Check that no signal set was delivered for the disabled options. Where
 *     the floating-point environment provides the exception flag, check that
 *     the operation raised it.
 *
 * - Start a worker task with only the divide-by-zero option set. Let the
 *   worker task catch signals. Provoke a division by zero. Start a worker task
 *   with every option set except the options of the exceptions which the
 *   operation raises. Provoke a division by zero again.
 *
 *   - Where the processor raises a floating-point exception trap, check that
 *     the signal set was delivered for the enabled option.
 *
 *   - Where the processor raises no floating-point exception trap, check that
 *     no signal set was delivered for the enabled option.
 *
 *   - Check that no signal set was delivered for the disabled options. Where
 *     the floating-point environment provides the exception flag, check that
 *     the operation raised it.
 *
 * - Start a worker task with only the overflow option set. Let the worker task
 *   catch signals. Provoke an overflow. Start a worker task with every option
 *   set except the options of the exceptions which the operation raises.
 *   Provoke an overflow again.
 *
 *   - Where the processor raises a floating-point exception trap, check that
 *     the signal set was delivered for the enabled option.
 *
 *   - Where the processor raises no floating-point exception trap, check that
 *     no signal set was delivered for the enabled option.
 *
 *   - Check that no signal set was delivered for the disabled options. Where
 *     the floating-point environment provides the exception flag, check that
 *     the operation raised it.
 *
 * - Start a worker task with only the underflow option set. Let the worker
 *   task catch signals. Provoke an underflow. Start a worker task with every
 *   option set except the options of the exceptions which the operation
 *   raises. Provoke an underflow again.
 *
 *   - Where the processor raises a floating-point exception trap, check that
 *     the signal set was delivered for the enabled option.
 *
 *   - Where the processor raises no floating-point exception trap, check that
 *     no signal set was delivered for the enabled option.
 *
 *   - Check that no signal set was delivered for the disabled options. Where
 *     the floating-point environment provides the exception flag, check that
 *     the operation raised it.
 *
 * - Get the configured floating-point exception signal set.
 *
 *   - Check that the signal set has the expected value.
 *
 * - Where the processor has the VFP of the arm architecture, read the MVFR0
 *   register.
 *
 *   - Where the processor has the VFP of the arm architecture, check that the
 *     FPTrap field of MVFR0 states that the processor raises no floating-point
 *     exception trap.
 *
 * @{
 */

/**
 * @brief Test context for spec:/acfg/val/acfg-fpu test case.
 */
typedef struct {
  /**
   * @brief This member contains the context to jump back.
   */
  jmp_buf before_fatal;

  /**
   * @brief This member contains the fatal source.
   */
  rtems_fatal_source source;

  /**
   * @brief This member contains the fatal code.
   */
  rtems_fatal_code code;

  /**
   * @brief This member contains the signal set delivered for the enabled
   *   option.
   */
  rtems_signal_set enabled_signal_set;

  /**
   * @brief This member contains the signal set delivered for the disabled
   *   options.
   */
  rtems_signal_set disabled_signal_set;

  /**
   * @brief This member contains the exception flags raised for the disabled
   *   options.
   */
  int disabled_raised;
} AcfgValAcfgFpu_Context;

static AcfgValAcfgFpu_Context AcfgValAcfgFpu_Instance;

typedef AcfgValAcfgFpu_Context Context;

#if CPU_HAS_FLOATING_POINT_EXCEPTION_TRAP == TRUE
#define FP_EXCEPTION_TRAP 1
#else
#define FP_EXCEPTION_TRAP 0
#endif

#if defined( __SPE__ )
/*
 * The C library takes the exception flags from the bit positions of the
 * FPSCR.  The SPEFSCR holds its sticky bits at other positions.  On the
 * e500, the hardware sets the inexact and the divide-by-zero sticky bits
 * alone.  The invalid, underflow and overflow sticky bits are storage for
 * software.
 */
#define FLAG_INEXACT 0x00200000

#define FLAG_INVALID 0

#define FLAG_DIV_BY_ZERO 0x00080000

#define FLAG_UNDERFLOW 0

#define FLAG_OVERFLOW 0

#define FLAG_ALL 0x003e0000

static void ClearExceptions( void )
{
  _PPC_Set_FPSCR( _PPC_Get_FPSCR() & ~(uint32_t) FLAG_ALL );
}

static int TestExceptions( void )
{
  return (int) ( _PPC_Get_FPSCR() & FLAG_ALL );
}
#else
#ifdef FE_INEXACT
#define FLAG_INEXACT FE_INEXACT
#else
#define FLAG_INEXACT 0
#endif

#ifdef FE_INVALID
#define FLAG_INVALID FE_INVALID
#else
#define FLAG_INVALID 0
#endif

#ifdef FE_DIVBYZERO
#define FLAG_DIV_BY_ZERO FE_DIVBYZERO
#else
#define FLAG_DIV_BY_ZERO 0
#endif

#ifdef FE_UNDERFLOW
#define FLAG_UNDERFLOW FE_UNDERFLOW
#else
#define FLAG_UNDERFLOW 0
#endif

#ifdef FE_OVERFLOW
#define FLAG_OVERFLOW FE_OVERFLOW
#else
#define FLAG_OVERFLOW 0
#endif

static void ClearExceptions( void )
{
  (void) feclearexcept( FE_ALL_EXCEPT );
}

static int TestExceptions( void )
{
  return fetestexcept( FE_ALL_EXCEPT );
}
#endif

/* No fatal error has this fatal source */
#define NO_FATAL_SOURCE RTEMS_FATAL_SOURCE_LAST

#if defined( __sparc__ ) && SPARC_HAS_FPU == 1
#define HAS_SPARC_FPU 1
#else
#define HAS_SPARC_FPU 0
#endif

/*
 * Some floating-point units support only the single precision.  The double
 * precision operations then run in software and raise no exception.
 */
static volatile float zero = 0.0f;

static volatile float result;

static int raised;

#if defined( __arm__ ) && defined( __VFP_FP__ ) && !defined( __SOFTFP__ )
#define HAS_ARM_VFP 1

static uint32_t mvfr0;

static uint32_t ReadMVFR0( void )
{
#if __ARM_ARCH_PROFILE == 'M'
  return *(volatile uint32_t *) 0xe000ef40;
#else
  uint32_t value;

  __asm__ volatile( "vmrs %0, mvfr0"
                    : "=r"( value ) );
  return value;
#endif
}
#else
#define HAS_ARM_VFP 0
#endif

static volatile float scaler = 0.1f;

static rtems_signal_set delivered_signal_set;

static rtems_id CreateFloatingPointTask( void )
{
  rtems_status_code sc;
  rtems_id          id;

  sc = rtems_task_create(
    rtems_build_name( 'W', 'O', 'R', 'K' ),
    PRIO_HIGH,
    TEST_MINIMUM_STACK_SIZE,
    RTEMS_DEFAULT_MODES,
    RTEMS_FLOATING_POINT,
    &id
  );
  T_assert_rsc_success( sc );

  return id;
}

static void EnableFloatingPointExceptions( void )
{
  (void) rtems_task_set_floating_point_options(
    RTEMS_FLOATING_POINT_SIGNAL_ALL
  );
}

static void ProvokeFloatingPointException( void )
{
  volatile float tmp;

  delivered_signal_set = 0;
  ClearExceptions();
  EnableFloatingPointExceptions();
  tmp = zero / zero;
  result = tmp;
  raised = TestExceptions();
}

static volatile float one = 1.0f;

static volatile float two = 2.0f;

static volatile float three = 3.0f;

static volatile float huge = FLT_MAX;

static volatile float tiny = FLT_MIN;

static void Inexact( void )
{
  result = one / three;
}

static void Invalid( void )
{
  result = zero / zero;
}

static void DivByZero( void )
{
  result = one / zero;
}

static void Overflow( void )
{
  result = huge * two;
}

static void Underflow( void )
{
  result = tiny * tiny;
}

static volatile bool directive_returned;

static void InexactThenSetOption( void )
{
  result = one / three;
  (void) rtems_task_set_floating_point_options(
    RTEMS_FLOATING_POINT_SIGNAL_INEXACT
  );
  directive_returned = true;
}

/*
 * On the e6500, set the VXSNAN exception bit and the VE enable bit of the
 * FPSCR.  This sets FPSCR[FEX] while MSR[FE0, FE1] is cleared.
 */
static void SetExceptionSummary( void )
{
#if defined( PPC_MULTILIB_FPU ) && !defined( __SPE__ )
  union {
    double   value;
    uint64_t bits;
  } fpscr;

  __asm__ volatile( "mffs %0"
                    : "=f"( fpscr.value ) );
  fpscr.bits |= UINT64_C( 0x01000080 );
  __asm__ volatile( "mtfsf 0xff, %0"
                    :
                    : "f"( fpscr.value ) );
#endif
}

#if HAS_SPARC_FPU
/*
 * The floating-point unit defers the trap of the quad-precision operation.
 * The next floating-point instruction raises it.
 */
static void UnimplementedFloatingPointOperation( void )
{
  __asm__ volatile( "faddq %%f0, %%f4, %%f8\n"
                    "fmovs %%f0, %%f0"
                    :
                    :
                    : "f8", "f9", "f10", "f11" );
}
#endif

static void InexactRounding( void )
{
  volatile float tmp;

  delivered_signal_set = 0;
  ClearExceptions();
  EnableFloatingPointExceptions();

  tmp = 0.1f;

  while ( tmp != 0.0f ) {
    tmp *= scaler;
  }

  raised = TestExceptions();
}

static void SignalHandler( rtems_signal_set signal_set )
{
  rtems_status_code sc;

  delivered_signal_set = signal_set;

  sc = rtems_task_restart( RTEMS_SELF, 1 );
  T_rsc_success( sc );
}

static void Worker( rtems_task_argument arg )
{
  if ( arg == 0 ) {
    rtems_status_code sc;

    sc = rtems_signal_catch( SignalHandler, RTEMS_NO_ASR );
    T_rsc_success( sc );

    ProvokeFloatingPointException();
  }

  rtems_task_exit();
}

static void InexactRoundingWorker( rtems_task_argument arg )
{
  if ( arg == 0 ) {
    rtems_status_code sc;

    sc = rtems_signal_catch( SignalHandler, RTEMS_NO_ASR );
    T_rsc_success( sc );

    InexactRounding();
  }

  rtems_task_exit();
}

static uint32_t worker_options;

static void ( *worker_operation )( void );

static void OperationWorker( rtems_task_argument arg )
{
  if ( arg == 0 ) {
    rtems_status_code sc;

    sc = rtems_signal_catch( SignalHandler, RTEMS_NO_ASR );
    T_rsc_success( sc );

    ClearExceptions();
    (void) rtems_task_set_floating_point_options( worker_options );
    ( *worker_operation )();
    raised = TestExceptions();
  }

  rtems_task_exit();
}

static void RunOperation( uint32_t options, void ( *operation )( void ) )
{
  rtems_id id;

  delivered_signal_set = 0;
  raised = 0;
  worker_options = options;
  worker_operation = operation;
  id = CreateFloatingPointTask();
  StartTask( id, OperationWorker, NULL );
}

static void RunKind(
  Context *ctx,
  uint32_t option,
  uint32_t raised_options,
  void ( *operation )( void )
)
{
  RunOperation( option, operation );
  ctx->enabled_signal_set = delivered_signal_set;
  RunOperation( RTEMS_FLOATING_POINT_SIGNAL_ALL & ~raised_options, operation );
  ctx->disabled_signal_set = delivered_signal_set;
  ctx->disabled_raised = raised;
}

static Context *fatal_context;

static void JumpBack( void )
{
  _ISR_Set_level( 0 );
  (void) rtems_task_clear_floating_point_options(
    RTEMS_FLOATING_POINT_SIGNAL_ALL
  );
  longjmp( fatal_context->before_fatal, 1 );
}

static void Fatal(
  rtems_fatal_source source,
  rtems_fatal_code   code,
  void              *arg
)
{
  Context *ctx;

  SetFatalHandler( NULL, NULL );
  ctx = arg;
  ctx->source = source;
  ctx->code = code;

  if ( source == RTEMS_FATAL_SOURCE_EXCEPTION ) {
    CPU_Exception_frame *frame;

    /*
     * The fatal error handler of an exception may run in an exception mode
     * of the processor.  The resume restores the interrupted mode.
     */
    fatal_context = ctx;
    frame = (CPU_Exception_frame *) code;
#if CPU_HAS_FLOATING_POINT_EXCEPTION_TRAP == TRUE
    _CPU_Exception_clear_floating_point_exception( frame );
#endif
    _CPU_Exception_set_program_counter( frame, JumpBack );
    _CPU_Exception_resume( frame );
  }

  _ISR_Set_level( 0 );
  longjmp( ctx->before_fatal, 1 );
}

static void AcfgValAcfgFpu_Setup( void )
{
  SetSelfPriority( PRIO_NORMAL );
}

static void AcfgValAcfgFpu_Setup_Wrap( void *arg )
{
  (void) arg;
  AcfgValAcfgFpu_Setup();
}

static void AcfgValAcfgFpu_Teardown( void )
{
  RestoreRunnerPriority();
}

static void AcfgValAcfgFpu_Teardown_Wrap( void *arg )
{
  (void) arg;
  AcfgValAcfgFpu_Teardown();
}

static T_fixture AcfgValAcfgFpu_Fixture = {
  .setup = AcfgValAcfgFpu_Setup_Wrap,
  .stop = NULL,
  .teardown = AcfgValAcfgFpu_Teardown_Wrap,
  .scope = NULL,
  .initial_context = &AcfgValAcfgFpu_Instance
};

/**
 * @brief Validate effects of the CONFIGURE_SIGNAL_FLOATING_POINT_EXCEPTIONS
 *   application configuration option. Start a worker task. Let the worker task
 *   catch signals. Provoke a floating-point exception. Process the signal set,
 *   save it, and restart the worker task. Exit the worker task. Resume on
 *   runner.
 */
static void AcfgValAcfgFpu_Action_0( void )
{
  rtems_id id;

  id = CreateFloatingPointTask();
  StartTask( id, Worker, NULL );

  /*
   * Where the processor raises a floating-point exception trap, check that the
   * signal set specified by CONFIGURE_SIGNAL_FLOATING_POINT_EXCEPTIONS was
   * delivered as a result of a floating-point exception.
   */
  #if FP_EXCEPTION_TRAP
  T_eq_u32( delivered_signal_set, RTEMS_SIGNAL_13 | RTEMS_SIGNAL_31 );
  #endif

  /*
   * Where the processor raises no floating-point exception trap, check that no
   * signal set was delivered and that the result is a NaN. Where the processor
   * has a floating-point unit, check that the invalid operation flag is set.
   */
  #if !FP_EXCEPTION_TRAP
  T_eq_u32( delivered_signal_set, 0 );
  T_true( isnan( result ) );
  #if FLAG_INVALID != 0
  T_ne_int( raised & FLAG_INVALID, 0 );
  #endif
  #endif
}

/**
 * @brief Validate effects of the CONFIGURE_SIGNAL_FLOATING_POINT_EXCEPTIONS
 *   application configuration option. Start a worker task. Let the worker task
 *   catch signals. Provoke a floating-point exception through inexact
 *   rounding. Process the signal set, save it, and restart the worker task.
 *   Exit the worker task. Resume on runner.
 */
static void AcfgValAcfgFpu_Action_1( void )
{
  rtems_id id;

  id = CreateFloatingPointTask();
  StartTask( id, InexactRoundingWorker, NULL );

  /*
   * Where the processor raises a floating-point exception trap, check that the
   * signal set specified by CONFIGURE_SIGNAL_FLOATING_POINT_EXCEPTIONS was
   * delivered as a result of a floating-point exception.
   */
  #if FP_EXCEPTION_TRAP
  T_eq_u32( delivered_signal_set, RTEMS_SIGNAL_13 | RTEMS_SIGNAL_31 );
  #endif

  /*
   * Where the processor raises no floating-point exception trap, check that no
   * signal set was delivered. Where the processor has a floating-point unit,
   * check that the inexact flag is set.
   */
  #if !FP_EXCEPTION_TRAP
  T_eq_u32( delivered_signal_set, 0 );
  #if FLAG_INEXACT != 0
  T_ne_int( raised & FLAG_INEXACT, 0 );
  #endif
  #endif
}

/**
 * @brief Do not catch signals. Provoke a floating-point exception. Check that
 *   the expected fatal error occurred.
 */
static void AcfgValAcfgFpu_Action_2( AcfgValAcfgFpu_Context *ctx )
{
  ctx->source = NO_FATAL_SOURCE;
  ctx->code = 0;
  SetFatalHandler( Fatal, ctx );

  if ( setjmp( ctx->before_fatal ) == 0 ) {
    ProvokeFloatingPointException();
  }

  SetFatalHandler( NULL, NULL );

  /*
   * Check that the expected fatal source is present.
   */
  T_eq_int(
    ctx->source,
    FP_EXCEPTION_TRAP ? INTERNAL_ERROR_CORE : NO_FATAL_SOURCE
  );

  /*
   * Check that the expected fatal code is present.
   */
  T_eq_ulong(
    ctx->code,
    FP_EXCEPTION_TRAP ? INTERNAL_ERROR_SIGNAL_HANDLING_RETURNED : 0
  );
}

/**
 * @brief Do not catch signals. Disable thread dispatching. Provoke a
 *   floating-point exception. Check that the expected fatal error occurred.
 */
static void AcfgValAcfgFpu_Action_3( AcfgValAcfgFpu_Context *ctx )
{
  Per_CPU_Control *cpu_self;

  ctx->source = NO_FATAL_SOURCE;
  ctx->code = 0;
  SetFatalHandler( Fatal, ctx );

  cpu_self = _Thread_Dispatch_disable();

  if ( setjmp( ctx->before_fatal ) == 0 ) {
    ProvokeFloatingPointException();
  }

  SetFatalHandler( NULL, NULL );

  _Thread_Dispatch_enable( cpu_self );

  /*
   * Check that the expected fatal source is present.
   */
  T_eq_int(
    ctx->source,
    FP_EXCEPTION_TRAP ? RTEMS_FATAL_SOURCE_EXCEPTION : NO_FATAL_SOURCE
  );
}

/**
 * @brief Do not catch signals. Where the processor is an e6500, set an invalid
 *   operation exception bit and its enable bit in the FPSCR while the
 *   floating-point options of the task are cleared. Provoke a
 *   non-floating-point exception. Check that the expected fatal error
 *   occurred.
 */
static void AcfgValAcfgFpu_Action_4( AcfgValAcfgFpu_Context *ctx )
{
  ctx->source = NO_FATAL_SOURCE;
  ctx->code = 0;
  SetFatalHandler( Fatal, ctx );

  if ( setjmp( ctx->before_fatal ) == 0 ) {
    SetExceptionSummary();
    _CPU_Instruction_illegal();
  }

  SetFatalHandler( NULL, NULL );

  /*
   * Check that the expected fatal source is present.
   */
  T_eq_int( ctx->source, RTEMS_FATAL_SOURCE_EXCEPTION );
}

/**
 * @brief Do not catch signals. Disable interrupts. Provoke a floating-point
 *   exception. Check that the expected fatal error occurred.
 */
static void AcfgValAcfgFpu_Action_5( AcfgValAcfgFpu_Context *ctx )
{
  rtems_interrupt_level level;

  ctx->source = NO_FATAL_SOURCE;
  ctx->code = 0;
  SetFatalHandler( Fatal, ctx );

  rtems_interrupt_local_disable( level );

  if ( setjmp( ctx->before_fatal ) == 0 ) {
    ProvokeFloatingPointException();
  }

  SetFatalHandler( NULL, NULL );

  rtems_interrupt_local_enable( level );

  /*
   * Check that the expected fatal source is present.
   */
  T_eq_int(
    ctx->source,
    FP_EXCEPTION_TRAP ? RTEMS_FATAL_SOURCE_EXCEPTION : NO_FATAL_SOURCE
  );
}

/**
 * @brief Do not catch signals. Enable all floating-point options. Provoke a
 *   non-floating-point exception. Check that the expected fatal error
 *   occurred.
 */
static void AcfgValAcfgFpu_Action_6( AcfgValAcfgFpu_Context *ctx )
{
  ctx->source = NO_FATAL_SOURCE;
  ctx->code = 0;
  SetFatalHandler( Fatal, ctx );

  if ( setjmp( ctx->before_fatal ) == 0 ) {
    EnableFloatingPointExceptions();
    _CPU_Instruction_illegal();
  }

  SetFatalHandler( NULL, NULL );

  /*
   * Check that the expected fatal source is present.
   */
  T_eq_int( ctx->source, RTEMS_FATAL_SOURCE_EXCEPTION );
}

/**
 * @brief Do not catch signals. Where the architecture is SPARC and the
 *   processor has a floating-point unit, execute a quad-precision
 *   floating-point operation, which the floating-point unit does not
 *   implement. Check that the expected fatal error occurred.
 */
static void AcfgValAcfgFpu_Action_7( AcfgValAcfgFpu_Context *ctx )
{
  ctx->source = NO_FATAL_SOURCE;
  ctx->code = 0;

  #if HAS_SPARC_FPU
  SetFatalHandler( Fatal, ctx );

  if ( setjmp( ctx->before_fatal ) == 0 ) {
    UnimplementedFloatingPointOperation();
  }

  SetFatalHandler( NULL, NULL );
  #endif

  /*
   * Where the architecture is SPARC and the processor has a floating-point
   * unit, check that the expected fatal source is present.
   */
  #if HAS_SPARC_FPU
  T_eq_int( ctx->source, RTEMS_FATAL_SOURCE_EXCEPTION );
  #endif
}

/**
 * @brief Start a worker task. Let the worker task catch signals. Raise the
 *   inexact exception flag while the inexact option is cleared. Set the
 *   inexact option. Exit the worker task.
 */
static void AcfgValAcfgFpu_Action_8( void )
{
  directive_returned = false;
  RunOperation( 0, InexactThenSetOption );

  /*
   * Check that the directive returned and that no signal set was delivered.
   */
  T_true( directive_returned );
  T_eq_u32( delivered_signal_set, 0 );
}

/**
 * @brief Start a worker task with only the inexact option set. Let the worker
 *   task catch signals. Provoke an inexact result. Start a worker task with
 *   every option set except the options of the exceptions which the operation
 *   raises. Provoke an inexact result again.
 */
static void AcfgValAcfgFpu_Action_9( AcfgValAcfgFpu_Context *ctx )
{
  RunKind(
    ctx,
    RTEMS_FLOATING_POINT_SIGNAL_INEXACT,
    RTEMS_FLOATING_POINT_SIGNAL_INEXACT,
    Inexact
  );

  /*
   * Where the processor raises a floating-point exception trap, check that the
   * signal set was delivered for the enabled option.
   */
  #if FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, RTEMS_SIGNAL_13 | RTEMS_SIGNAL_31 );
  #endif

  /*
   * Where the processor raises no floating-point exception trap, check that no
   * signal set was delivered for the enabled option.
   */
  #if !FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, 0 );
  #endif

  /*
   * Check that no signal set was delivered for the disabled options. Where the
   * floating-point environment provides the exception flag, check that the
   * operation raised it.
   */
  T_eq_u32( ctx->disabled_signal_set, 0 );
  #if FLAG_INEXACT != 0
  T_ne_int( ctx->disabled_raised & FLAG_INEXACT, 0 );
  #endif
}

/**
 * @brief Start a worker task with only the invalid operation option set. Let
 *   the worker task catch signals. Provoke an invalid operation. Start a
 *   worker task with every option set except the options of the exceptions
 *   which the operation raises. Provoke an invalid operation again.
 */
static void AcfgValAcfgFpu_Action_10( AcfgValAcfgFpu_Context *ctx )
{
  RunKind(
    ctx,
    RTEMS_FLOATING_POINT_SIGNAL_INVALID,
    RTEMS_FLOATING_POINT_SIGNAL_INVALID,
    Invalid
  );

  /*
   * Where the processor raises a floating-point exception trap, check that the
   * signal set was delivered for the enabled option.
   */
  #if FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, RTEMS_SIGNAL_13 | RTEMS_SIGNAL_31 );
  #endif

  /*
   * Where the processor raises no floating-point exception trap, check that no
   * signal set was delivered for the enabled option.
   */
  #if !FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, 0 );
  #endif

  /*
   * Check that no signal set was delivered for the disabled options. Where the
   * floating-point environment provides the exception flag, check that the
   * operation raised it.
   */
  T_eq_u32( ctx->disabled_signal_set, 0 );
  #if FLAG_INVALID != 0
  T_ne_int( ctx->disabled_raised & FLAG_INVALID, 0 );
  #endif
}

/**
 * @brief Start a worker task with only the divide-by-zero option set. Let the
 *   worker task catch signals. Provoke a division by zero. Start a worker task
 *   with every option set except the options of the exceptions which the
 *   operation raises. Provoke a division by zero again.
 */
static void AcfgValAcfgFpu_Action_11( AcfgValAcfgFpu_Context *ctx )
{
  RunKind(
    ctx,
    RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO,
    RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO,
    DivByZero
  );

  /*
   * Where the processor raises a floating-point exception trap, check that the
   * signal set was delivered for the enabled option.
   */
  #if FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, RTEMS_SIGNAL_13 | RTEMS_SIGNAL_31 );
  #endif

  /*
   * Where the processor raises no floating-point exception trap, check that no
   * signal set was delivered for the enabled option.
   */
  #if !FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, 0 );
  #endif

  /*
   * Check that no signal set was delivered for the disabled options. Where the
   * floating-point environment provides the exception flag, check that the
   * operation raised it.
   */
  T_eq_u32( ctx->disabled_signal_set, 0 );
  #if FLAG_DIV_BY_ZERO != 0
  T_ne_int( ctx->disabled_raised & FLAG_DIV_BY_ZERO, 0 );
  #endif
}

/**
 * @brief Start a worker task with only the overflow option set. Let the worker
 *   task catch signals. Provoke an overflow. Start a worker task with every
 *   option set except the options of the exceptions which the operation
 *   raises. Provoke an overflow again.
 */
static void AcfgValAcfgFpu_Action_12( AcfgValAcfgFpu_Context *ctx )
{
  RunKind(
    ctx,
    RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW,
    RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW | RTEMS_FLOATING_POINT_SIGNAL_INEXACT,
    Overflow
  );

  /*
   * Where the processor raises a floating-point exception trap, check that the
   * signal set was delivered for the enabled option.
   */
  #if FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, RTEMS_SIGNAL_13 | RTEMS_SIGNAL_31 );
  #endif

  /*
   * Where the processor raises no floating-point exception trap, check that no
   * signal set was delivered for the enabled option.
   */
  #if !FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, 0 );
  #endif

  /*
   * Check that no signal set was delivered for the disabled options. Where the
   * floating-point environment provides the exception flag, check that the
   * operation raised it.
   */
  T_eq_u32( ctx->disabled_signal_set, 0 );
  #if FLAG_OVERFLOW != 0
  T_ne_int( ctx->disabled_raised & FLAG_OVERFLOW, 0 );
  #endif
}

/**
 * @brief Start a worker task with only the underflow option set. Let the
 *   worker task catch signals. Provoke an underflow. Start a worker task with
 *   every option set except the options of the exceptions which the operation
 *   raises. Provoke an underflow again.
 */
static void AcfgValAcfgFpu_Action_13( AcfgValAcfgFpu_Context *ctx )
{
  RunKind(
    ctx,
    RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW,
    RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW |
      RTEMS_FLOATING_POINT_SIGNAL_INEXACT,
    Underflow
  );

  /*
   * Where the processor raises a floating-point exception trap, check that the
   * signal set was delivered for the enabled option.
   */
  #if FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, RTEMS_SIGNAL_13 | RTEMS_SIGNAL_31 );
  #endif

  /*
   * Where the processor raises no floating-point exception trap, check that no
   * signal set was delivered for the enabled option.
   */
  #if !FP_EXCEPTION_TRAP
  T_eq_u32( ctx->enabled_signal_set, 0 );
  #endif

  /*
   * Check that no signal set was delivered for the disabled options. Where the
   * floating-point environment provides the exception flag, check that the
   * operation raised it.
   */
  T_eq_u32( ctx->disabled_signal_set, 0 );
  #if FLAG_UNDERFLOW != 0
  T_ne_int( ctx->disabled_raised & FLAG_UNDERFLOW, 0 );
  #endif
}

/**
 * @brief Get the configured floating-point exception signal set.
 */
static void AcfgValAcfgFpu_Action_14( void )
{
  rtems_signal_set signal_set;

  signal_set = rtems_configuration_get_floating_point_exception_signal_set();

  /*
   * Check that the signal set has the expected value.
   */
  T_eq_u32( signal_set, RTEMS_SIGNAL_13 | RTEMS_SIGNAL_31 );
}

/**
 * @brief Where the processor has the VFP of the arm architecture, read the
 *   MVFR0 register.
 */
static void AcfgValAcfgFpu_Action_15( void )
{
  #if HAS_ARM_VFP
  mvfr0 = ReadMVFR0();
  #endif

  /*
   * Where the processor has the VFP of the arm architecture, check that the
   * FPTrap field of MVFR0 states that the processor raises no floating-point
   * exception trap.
   */
  #if HAS_ARM_VFP
  T_eq_u32( ( mvfr0 >> 12 ) & 0xfU, 0 );
  #endif
}

/**
 * @fn void T_case_body_AcfgValAcfgFpu( void )
 */
T_TEST_CASE_FIXTURE( AcfgValAcfgFpu, &AcfgValAcfgFpu_Fixture )
{
  AcfgValAcfgFpu_Context *ctx;

  ctx = T_fixture_context();

  AcfgValAcfgFpu_Action_0();
  AcfgValAcfgFpu_Action_1();
  AcfgValAcfgFpu_Action_2( ctx );
  AcfgValAcfgFpu_Action_3( ctx );
  AcfgValAcfgFpu_Action_4( ctx );
  AcfgValAcfgFpu_Action_5( ctx );
  AcfgValAcfgFpu_Action_6( ctx );
  AcfgValAcfgFpu_Action_7( ctx );
  AcfgValAcfgFpu_Action_8();
  AcfgValAcfgFpu_Action_9( ctx );
  AcfgValAcfgFpu_Action_10( ctx );
  AcfgValAcfgFpu_Action_11( ctx );
  AcfgValAcfgFpu_Action_12( ctx );
  AcfgValAcfgFpu_Action_13( ctx );
  AcfgValAcfgFpu_Action_14();
  AcfgValAcfgFpu_Action_15();
}

/** @} */
