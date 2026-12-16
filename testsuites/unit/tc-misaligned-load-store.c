/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup TestsuitesUnitNoClock0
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

#include <rtems.h>

#include "../validation/tx-support.h"

#include <rtems/test.h>

static void Check(
  rtems_fatal_source source,
  rtems_fatal_code   code,
  void              *arg
)
{
  T_eq_int( source, RTEMS_FATAL_SOURCE_EXCEPTION );
  T_ne_ulong( code, 0 );
  T_not_null( arg );
}

static void Store8( void *arg )
{
  *(uint8_t *) arg = 0x12;
}

static void Load8( void *arg )
{
  T_eq_u8( *(uint8_t *) arg, 0x12 );
}

static void Store16( void *arg )
{
  *(uint16_t *) arg = UINT16_C( 0x1234 );
}

static void Load16( void *arg )
{
  T_eq_u16( *(uint16_t *) arg, UINT16_C( 0x1234 ) );
}

static void Store32( void *arg )
{
  *(uint32_t *) arg = UINT32_C( 0x12345678 );
}

static void Load32( void *arg )
{
  T_eq_u32( *(uint32_t *) arg, UINT32_C( 0x12345678 ) );
}

static void Store64( void *arg )
{
  *(uint64_t *) arg = UINT64_C( 0x123456789abcdef0 );
}

static void Load64( void *arg )
{
  T_eq_u64( *(uint64_t *) arg, UINT64_C( 0x123456789abcdef0 ) );
}

T_TEST_CASE(MisalignedLoadStore)
{
  uint8_t buf[ 16 ];
  void *p;
  bool fatal_error;

  p = &buf[ 0 ];
  p = (void *)((uintptr_t) p | 1);
  RTEMS_OBFUSCATE_VARIABLE( p );

  fatal_error = MaybeProduceAndCheckFatalError( Store8, Check, p );

  if ( fatal_error ) {
    T_printf("misaligned 8-bit store triggers an exception\n");
  }

  fatal_error = MaybeProduceAndCheckFatalError( Load8, Check, p );

  if ( fatal_error ) {
    T_printf("misaligned 8-bit load triggers an exception\n");
  }

  fatal_error = MaybeProduceAndCheckFatalError( Store16, Check, p );

  if ( fatal_error ) {
    T_printf("misaligned 16-bit store triggers an exception\n");
  }

  fatal_error = MaybeProduceAndCheckFatalError( Load16, Check, p );

  if ( fatal_error ) {
    T_printf("misaligned 16-bit load triggers an exception\n");
  }

  fatal_error = MaybeProduceAndCheckFatalError( Store32, Check, p );

  if ( fatal_error ) {
    T_printf("misaligned 32-bit store triggers an exception\n");
  }

  fatal_error = MaybeProduceAndCheckFatalError( Load32, Check, p );

  if ( fatal_error ) {
    T_printf("misaligned 32-bit load triggers an exception\n");
  }

  fatal_error = MaybeProduceAndCheckFatalError( Store64, Check, p );

  if ( fatal_error ) {
    T_printf("misaligned 64-bit store triggers an exception\n");
  }

  fatal_error = MaybeProduceAndCheckFatalError( Load64, Check, p );

  if ( fatal_error ) {
    T_printf("misaligned 64-bit load triggers an exception\n");
  }
}
