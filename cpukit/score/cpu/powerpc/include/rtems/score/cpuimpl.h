/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSScoreCPUPowerPC
 *
 * @brief This header file provides the implementation interfaces of the
 *   PowerPC CPU port.
 */

/*
 * Copyright (C) 1999 Eric Valette (eric.valette@free.fr)
 *                    Canon Centre Recherche France.
 *
 * Copyright (C) 2007 Till Straumann <strauman@slac.stanford.edu>
 *
 * Copyright (C) 2009, 2025 embedded brains GmbH & Co. KG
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

#ifndef _RTEMS_SCORE_CPUIMPL_H
#define _RTEMS_SCORE_CPUIMPL_H

#include <rtems/score/cpu.h>

/**
 * @defgroup RTEMSScoreCPUPowerPC PowerPC
 *
 * @ingroup RTEMSScoreCPU
 *
 * @brief PowerPC Architecture Support
 *
 * @{
 */

/* Exception stack frame -> BSP_Exception_frame */
#ifdef __powerpc64__
  #define FRAME_LINK_SPACE 32
#else
  #define FRAME_LINK_SPACE 8
#endif

#define SRR0_FRAME_OFFSET FRAME_LINK_SPACE
#define SRR1_FRAME_OFFSET (SRR0_FRAME_OFFSET + PPC_REG_SIZE)
#define EXCEPTION_NUMBER_OFFSET (SRR1_FRAME_OFFSET + PPC_REG_SIZE)
#define PPC_EXC_INTERRUPT_ENTRY_INSTANT_OFFSET (EXCEPTION_NUMBER_OFFSET + 4)
#define EXC_TYPE_OFFSET (EXCEPTION_NUMBER_OFFSET + 4)
#define EXC_CR_OFFSET (EXC_TYPE_OFFSET + 4)
#define EXC_XER_OFFSET (EXC_CR_OFFSET + 4)
#define EXC_CTR_OFFSET (EXC_XER_OFFSET + 4)
#define EXC_LR_OFFSET (EXC_CTR_OFFSET + PPC_REG_SIZE)
#define PPC_EXC_INTERRUPT_FRAME_OFFSET (EXC_LR_OFFSET + PPC_REG_SIZE)

#ifndef __SPE__
  #define PPC_EXC_GPR_OFFSET(gpr) \
    ((gpr) * PPC_GPR_SIZE + PPC_EXC_INTERRUPT_FRAME_OFFSET + PPC_REG_SIZE)
  #define PPC_EXC_GPR1_PROLOGUE_OFFSET PPC_EXC_GPR_OFFSET(1)
  #define PPC_EXC_GPR3_PROLOGUE_OFFSET PPC_EXC_GPR_OFFSET(3)
  #define PPC_EXC_GPR4_PROLOGUE_OFFSET PPC_EXC_GPR_OFFSET(4)
  #if defined(PPC_MULTILIB_ALTIVEC) && defined(PPC_MULTILIB_FPU)
    #define PPC_EXC_VRSAVE_OFFSET PPC_EXC_GPR_OFFSET(33)
    #define PPC_EXC_VSCR_OFFSET (PPC_EXC_VRSAVE_OFFSET + 28)
    #define PPC_EXC_VR_OFFSET(v) ((v) * 16 + PPC_EXC_VSCR_OFFSET + 4)
    #define PPC_EXC_FR_OFFSET(f) ((f) * 8 + PPC_EXC_VR_OFFSET(32))
    #define PPC_EXC_FPSCR_OFFSET PPC_EXC_FR_OFFSET(32)
    #define PPC_EXC_FRAME_SIZE PPC_EXC_FR_OFFSET(34)
    #define PPC_EXC_MIN_VSCR_OFFSET (PPC_EXC_GPR_OFFSET(13) + 12)
    #define PPC_EXC_MIN_VR_OFFSET(v) ((v) * 16 + PPC_EXC_MIN_VSCR_OFFSET + 4)
    #define PPC_EXC_MIN_FR_OFFSET(f) ((f) * 8 + PPC_EXC_MIN_VR_OFFSET(20))
    #define PPC_EXC_MIN_FPSCR_OFFSET PPC_EXC_MIN_FR_OFFSET(14)
    #define CPU_INTERRUPT_FRAME_SIZE \
      (PPC_EXC_MIN_FR_OFFSET(16) + PPC_STACK_RED_ZONE_SIZE)
  #elif defined(PPC_MULTILIB_ALTIVEC)
    #define PPC_EXC_VRSAVE_OFFSET PPC_EXC_GPR_OFFSET(33)
    #define PPC_EXC_VSCR_OFFSET (PPC_EXC_VRSAVE_OFFSET + 28)
    #define PPC_EXC_VR_OFFSET(v) ((v) * 16 + PPC_EXC_VSCR_OFFSET + 4)
    #define PPC_EXC_FRAME_SIZE PPC_EXC_VR_OFFSET(32)
    #define PPC_EXC_MIN_VSCR_OFFSET (PPC_EXC_GPR_OFFSET(13) + 12)
    #define PPC_EXC_MIN_VR_OFFSET(v) ((v) * 16 + PPC_EXC_MIN_VSCR_OFFSET + 4)
    #define CPU_INTERRUPT_FRAME_SIZE \
      (PPC_EXC_MIN_VR_OFFSET(20) + PPC_STACK_RED_ZONE_SIZE)
  #elif defined(PPC_MULTILIB_FPU)
    #define PPC_EXC_FR_OFFSET(f) ((f) * 8 + PPC_EXC_GPR_OFFSET(33))
    #define PPC_EXC_FPSCR_OFFSET PPC_EXC_FR_OFFSET(32)
    #define PPC_EXC_FRAME_SIZE PPC_EXC_FR_OFFSET(34)
    #define PPC_EXC_MIN_FR_OFFSET(f) ((f) * 8 + PPC_EXC_GPR_OFFSET(13))
    #define PPC_EXC_MIN_FPSCR_OFFSET PPC_EXC_MIN_FR_OFFSET(14)
    #define CPU_INTERRUPT_FRAME_SIZE \
      (PPC_EXC_MIN_FR_OFFSET(16) + PPC_STACK_RED_ZONE_SIZE)
  #else
    #define PPC_EXC_FRAME_SIZE PPC_EXC_GPR_OFFSET(33)
    #define CPU_INTERRUPT_FRAME_SIZE \
      (PPC_EXC_GPR_OFFSET(13) + PPC_STACK_RED_ZONE_SIZE)
  #endif
#else
  #define PPC_EXC_SPEFSCR_OFFSET 44
  #define PPC_EXC_ACC_OFFSET 48
  #define PPC_EXC_GPR_OFFSET(gpr) ((gpr) * PPC_GPR_SIZE + 56)
  #define PPC_EXC_GPR1_PROLOGUE_OFFSET (PPC_EXC_GPR_OFFSET(1) + 4)
  #define PPC_EXC_GPR3_PROLOGUE_OFFSET (PPC_EXC_GPR_OFFSET(3) + 4)
  #define PPC_EXC_GPR4_PROLOGUE_OFFSET (PPC_EXC_GPR_OFFSET(4) + 4)
  #define CPU_INTERRUPT_FRAME_SIZE (160 + PPC_STACK_RED_ZONE_SIZE)
  #define PPC_EXC_FRAME_SIZE 320
#endif

#define GPR0_OFFSET PPC_EXC_GPR_OFFSET(0)
#define GPR1_OFFSET PPC_EXC_GPR_OFFSET(1)
#define GPR2_OFFSET PPC_EXC_GPR_OFFSET(2)
#define GPR3_OFFSET PPC_EXC_GPR_OFFSET(3)
#define GPR4_OFFSET PPC_EXC_GPR_OFFSET(4)
#define GPR5_OFFSET PPC_EXC_GPR_OFFSET(5)
#define GPR6_OFFSET PPC_EXC_GPR_OFFSET(6)
#define GPR7_OFFSET PPC_EXC_GPR_OFFSET(7)
#define GPR8_OFFSET PPC_EXC_GPR_OFFSET(8)
#define GPR9_OFFSET PPC_EXC_GPR_OFFSET(9)
#define GPR10_OFFSET PPC_EXC_GPR_OFFSET(10)
#define GPR11_OFFSET PPC_EXC_GPR_OFFSET(11)
#define GPR12_OFFSET PPC_EXC_GPR_OFFSET(12)
#define GPR13_OFFSET PPC_EXC_GPR_OFFSET(13)
#define GPR14_OFFSET PPC_EXC_GPR_OFFSET(14)
#define GPR15_OFFSET PPC_EXC_GPR_OFFSET(15)
#define GPR16_OFFSET PPC_EXC_GPR_OFFSET(16)
#define GPR17_OFFSET PPC_EXC_GPR_OFFSET(17)
#define GPR18_OFFSET PPC_EXC_GPR_OFFSET(18)
#define GPR19_OFFSET PPC_EXC_GPR_OFFSET(19)
#define GPR20_OFFSET PPC_EXC_GPR_OFFSET(20)
#define GPR21_OFFSET PPC_EXC_GPR_OFFSET(21)
#define GPR22_OFFSET PPC_EXC_GPR_OFFSET(22)
#define GPR23_OFFSET PPC_EXC_GPR_OFFSET(23)
#define GPR24_OFFSET PPC_EXC_GPR_OFFSET(24)
#define GPR25_OFFSET PPC_EXC_GPR_OFFSET(25)
#define GPR26_OFFSET PPC_EXC_GPR_OFFSET(26)
#define GPR27_OFFSET PPC_EXC_GPR_OFFSET(27)
#define GPR28_OFFSET PPC_EXC_GPR_OFFSET(28)
#define GPR29_OFFSET PPC_EXC_GPR_OFFSET(29)
#define GPR30_OFFSET PPC_EXC_GPR_OFFSET(30)
#define GPR31_OFFSET PPC_EXC_GPR_OFFSET(31)

#define CPU_PER_CPU_CONTROL_SIZE 0

#define CPU_THREAD_LOCAL_STORAGE_VARIANT 10

#ifdef RTEMS_SMP

/* Use SPRG0 for the per-CPU control of the current processor */
#define PPC_PER_CPU_CONTROL_REGISTER 272

#endif /* RTEMS_SMP */

#ifndef ASM

#include <rtems/score/floating-point-options.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  uintptr_t FRAME_SP;
  #ifdef __powerpc64__
    uint32_t FRAME_CR;
    uint32_t FRAME_RESERVED;
  #endif
  uintptr_t FRAME_LR;
  #ifdef __powerpc64__
    uintptr_t FRAME_TOC;
  #endif
  uintptr_t EXC_SRR0;
  uintptr_t EXC_SRR1;
  uint32_t RESERVED_FOR_ALIGNMENT_0;
  uint32_t EXC_INTERRUPT_ENTRY_INSTANT;
  uint32_t EXC_CR;
  uint32_t EXC_XER;
  uintptr_t EXC_CTR;
  uintptr_t EXC_LR;
  uintptr_t EXC_INTERRUPT_FRAME;
  #ifdef __SPE__
    uint32_t EXC_SPEFSCR;
    uint64_t EXC_ACC;
  #endif
  PPC_GPR_TYPE GPR0;
  PPC_GPR_TYPE GPR1;
  PPC_GPR_TYPE GPR2;
  PPC_GPR_TYPE GPR3;
  PPC_GPR_TYPE GPR4;
  PPC_GPR_TYPE GPR5;
  PPC_GPR_TYPE GPR6;
  PPC_GPR_TYPE GPR7;
  PPC_GPR_TYPE GPR8;
  PPC_GPR_TYPE GPR9;
  PPC_GPR_TYPE GPR10;
  PPC_GPR_TYPE GPR11;
  PPC_GPR_TYPE GPR12;
  #ifdef PPC_MULTILIB_ALTIVEC
    /* This field must take stvewx/lvewx requirements into account */
    uint32_t RESERVED_FOR_ALIGNMENT_3[3];
    uint32_t VSCR;

    uint8_t V0[16];
    uint8_t V1[16];
    uint8_t V2[16];
    uint8_t V3[16];
    uint8_t V4[16];
    uint8_t V5[16];
    uint8_t V6[16];
    uint8_t V7[16];
    uint8_t V8[16];
    uint8_t V9[16];
    uint8_t V10[16];
    uint8_t V11[16];
    uint8_t V12[16];
    uint8_t V13[16];
    uint8_t V14[16];
    uint8_t V15[16];
    uint8_t V16[16];
    uint8_t V17[16];
    uint8_t V18[16];
    uint8_t V19[16];
  #endif
  #ifdef PPC_MULTILIB_FPU
    double F0;
    double F1;
    double F2;
    double F3;
    double F4;
    double F5;
    double F6;
    double F7;
    double F8;
    double F9;
    double F10;
    double F11;
    double F12;
    double F13;
    uint64_t FPSCR;
    uint64_t RESERVED_FOR_ALIGNMENT_4;
  #endif
  #if PPC_STACK_RED_ZONE_SIZE > 0
    uint8_t RED_ZONE[ PPC_STACK_RED_ZONE_SIZE ];
  #endif
} CPU_Interrupt_frame;

#ifdef RTEMS_SMP

static inline struct Per_CPU_Control *_PPC_Get_current_per_CPU_control( void )
{
  struct Per_CPU_Control *cpu_self;

  __asm__ volatile (
    "mfspr %0, " RTEMS_XSTRING( PPC_PER_CPU_CONTROL_REGISTER )
    : "=r" ( cpu_self )
  );

  return cpu_self;
}

#define _CPU_Get_current_per_CPU_control() _PPC_Get_current_per_CPU_control()

#endif /* RTEMS_SMP */

void _CPU_Context_volatile_clobber( uintptr_t pattern );

void _CPU_Context_validate( uintptr_t pattern );

static inline void _CPU_Instruction_illegal( void )
{
  __asm__ volatile ( ".long 0" );
}

static inline void _CPU_Instruction_no_operation( void )
{
  __asm__ volatile ( "nop" );
}

static inline void _CPU_Use_thread_local_storage(
  const Context_Control *context
)
{
#ifdef __powerpc64__
   register uintptr_t tp __asm__( "13" );
#else
   register uintptr_t tp __asm__( "2" );
#endif

   tp = ppc_get_context( context )->tp;

   /* Make sure that the register assignment is not optimized away */
   __asm__ volatile ( "" : : "r" ( tp ) );
}

static inline void *_CPU_Get_TLS_thread_pointer(
  const Context_Control *context
)
{
  return (void *) ppc_get_context( context )->tp;
}

RTEMS_NO_RETURN void _CPU_Exception_resume( const CPU_Exception_frame *frame );

static inline void *_CPU_Exception_get_program_counter(
  const CPU_Exception_frame *frame
)
{
  return (void *) frame->EXC_SRR0;
}

static inline void _CPU_Exception_set_program_counter(
  CPU_Exception_frame *frame,
  const void *program_counter
)
{
  frame->EXC_SRR0 = (uintptr_t) program_counter;
}

static inline bool _CPU_Exception_are_interrupts_enabled(
  const CPU_Exception_frame *frame
)
{
  return ( frame->EXC_SRR1 & MSR_EE ) != 0;
}

#define PPC_FPSCR_FX 0x80000000U
#define PPC_FPSCR_FEX 0x40000000U
#define PPC_FPSCR_VE 0x00000080U
#define PPC_FPSCR_OE 0x00000040U
#define PPC_FPSCR_UE 0x00000020U
#define PPC_FPSCR_ZE 0x00000010U
#define PPC_FPSCR_XE 0x00000008U
#define PPC_FPSCR_OX 0x10000000U
#define PPC_FPSCR_UX 0x08000000U
#define PPC_FPSCR_ZX 0x04000000U
#define PPC_FPSCR_XX 0x02000000U

/* This mask contains the invalid operation exception bits of the FPSCR */
#define PPC_FPSCR_VX_ALL 0x01f80700U

/*
 * This mask contains the exception summary bits and the exception bits of
 * the FPSCR.
 */
#define PPC_FPSCR_EXCEPTIONS 0xfff80700U

#if defined(__SPE__)
#define PPC_SPE_FLOATING_POINT_VECTORS \
  ( ( UINT64_C( 1 ) << 0x19 ) | ( UINT64_C( 1 ) << 0x1a ) | \
    ( UINT64_C( 1 ) << 33 ) | ( UINT64_C( 1 ) << 34 ) )
#endif

#if CPU_HAS_FLOATING_POINT_EXCEPTION_TRAP == TRUE
static inline bool _CPU_Exception_is_floating_point_exception(
  const CPU_Exception_frame *frame
)
{
#if defined(__SPE__)
  /*
   * The QorIQ prologues store the IVOR number 33 or 34 of the embedded
   * floating-point data and round interrupts.  The generic prologues store
   * the vector index 0x19 or 0x1a of these interrupts.  No other interrupt
   * uses one of these four numbers.
   */
  return ( ( PPC_SPE_FLOATING_POINT_VECTORS >>
    ( frame->_EXC_number & 63 ) ) & 1 ) != 0;
#elif defined(PPC_MULTILIB_FPU)
  /*
   * A floating-point enabled exception raises the program interrupt, which
   * has the IVOR number 6.  The program interrupt also serves illegal
   * instructions, privileged instructions and traps.  An enabled exception
   * raises it only while MSR[FE0, FE1] is set.
   */
  return frame->_EXC_number == 6 &&
    ( frame->EXC_SRR1 & ( MSR_FE0 | MSR_FE1 ) ) != 0 &&
    ( frame->FPSCR & PPC_FPSCR_FEX ) != 0;
#endif
}
#endif

#if defined(PPC_MULTILIB_FPU) && !defined(__SPE__)

static inline void _PPC_Set_floating_point_options( uint32_t options )
{
  union {
    double   value;
    uint64_t bits;
  } fpscr;
  uint32_t enable;
  uint32_t exception;
  uint32_t msr;

  enable = 0;
  exception = 0;

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_INEXACT ) != 0 ) {
    enable |= PPC_FPSCR_XE;
    exception |= PPC_FPSCR_XX;
  }

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_INVALID ) != 0 ) {
    enable |= PPC_FPSCR_VE;
    exception |= PPC_FPSCR_VX_ALL;
  }

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO ) != 0 ) {
    enable |= PPC_FPSCR_ZE;
    exception |= PPC_FPSCR_ZX;
  }

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW ) != 0 ) {
    enable |= PPC_FPSCR_UE;
    exception |= PPC_FPSCR_UX;
  }

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW ) != 0 ) {
    enable |= PPC_FPSCR_OE;
    exception |= PPC_FPSCR_OX;
  }

  /*
   * An enabled exception bit which is already set would raise the interrupt
   * at once.
   */
  __asm__ volatile ( "mffs %0" : "=f" ( fpscr.value ) );
  fpscr.bits &= ~(uint64_t) ( PPC_FPSCR_VE | PPC_FPSCR_OE | PPC_FPSCR_UE |
    PPC_FPSCR_ZE | PPC_FPSCR_XE | exception );
  fpscr.bits |= enable;
  __asm__ volatile ( "mtfsf 0xff, %0" : : "f" ( fpscr.value ) );

  /* The precise mode raises the interrupt at the trapping instruction */
  _CPU_MSR_GET( msr );

  if ( enable != 0 ) {
    msr |= MSR_FE0 | MSR_FE1;
  } else {
    msr &= ~( MSR_FE0 | MSR_FE1 );
  }

  _CPU_MSR_SET( msr );
}

#define _CPU_Set_floating_point_options( options ) \
  _PPC_Set_floating_point_options( options )

/*
 * The interrupt clears MSR[FE0, FE1].  An FPSCR with FEX set raises the
 * interrupt again, when the return from the interrupt sets these bits.
 */
#define _CPU_Exception_clear_floating_point_exception( frame ) \
  do { \
    ( frame )->FPSCR &= ~(uint64_t) PPC_FPSCR_EXCEPTIONS; \
  } while ( 0 )

#endif

#ifdef __SPE__

/*
 * Only an arithmetic instruction which sets an enabled SPEFSCR status bit
 * raises the interrupt, see section 5.7.15 of the e500 Core Family Reference
 * Manual.  The return from the interrupt raises no interrupt.
 */
#define _CPU_Exception_clear_floating_point_exception( frame ) \
  ( (void) ( frame ) )

#define SPEFSCR_FINXE 0x00000040U
#define SPEFSCR_FINVE 0x00000020U
#define SPEFSCR_FDBZE 0x00000010U
#define SPEFSCR_FUNFE 0x00000008U
#define SPEFSCR_FOVFE 0x00000004U

#define PPC_SPEFSCR_ENABLES ( SPEFSCR_FINXE | SPEFSCR_FINVE | SPEFSCR_FDBZE | \
  SPEFSCR_FUNFE | SPEFSCR_FOVFE )

static inline void _PPC_Set_FPSCR( uint32_t fpscr )
{
  __asm__ volatile( "mtspr 512, %0; isync" : : "r" ( fpscr ) );
}

static inline uint32_t _PPC_Get_FPSCR( void )
{
  uint32_t fpscr;

  __asm__ volatile( "mfspr %0, 512" : "=r" ( fpscr ) );
  return fpscr;
}

static inline uint32_t _PPC_Options_to_FPSCR( uint32_t options )
{
  uint32_t fpscr = 0;

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_INEXACT ) != 0 ) {
    fpscr |= SPEFSCR_FINXE;
  }

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_INVALID ) != 0 ) {
    fpscr |= SPEFSCR_FINVE;
  }

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO ) != 0 ) {
    fpscr |= SPEFSCR_FDBZE;
  }

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW ) != 0 ) {
    fpscr |= SPEFSCR_FUNFE;
  }

  if ( ( options & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW ) != 0 ) {
    fpscr |= SPEFSCR_FOVFE;
  }

  return fpscr;
}

static inline void _PPC_Set_floating_point_options( uint32_t options )
{
  uint32_t fpscr;

  fpscr = _PPC_Get_FPSCR();
  fpscr &= ~PPC_SPEFSCR_ENABLES;
  fpscr |= _PPC_Options_to_FPSCR( options );
  _PPC_Set_FPSCR( fpscr );
}

#define _CPU_Set_floating_point_options( options ) \
  _PPC_Set_floating_point_options( options )

#endif

#ifdef __cplusplus
}
#endif

#endif /* ASM */

/** @} */

#endif /* _RTEMS_SCORE_CPUIMPL_H */
