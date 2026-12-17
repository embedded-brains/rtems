/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSImplClassicSignal
 *
 * @brief This source file contains the implementation of
 *   rtems_configuration_get_floating_point_exception_signal_set() and
 *   _ASR_Signal_floating_point_exceptions().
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

#include <rtems/rtems/asrdata.h>

#include <rtems/config.h>
#include <rtems/rtems/signal.h>
#include <rtems/score/cpuimpl.h>
#include <rtems/score/threadimpl.h>
#include <rtems/score/percpu.h>

rtems_signal_set rtems_configuration_get_floating_point_exception_signal_set(
  void
)
{
  return _ASR_Floating_point_exception_signal_set;
}

#if CPU_HAS_FLOATING_POINT_EXCEPTION_TRAP == TRUE
static void _ASR_Deliver_floating_point_exception_signal_set( void )
{
  Per_CPU_Control *cpu_self;

  cpu_self = _Per_CPU_Get();
  (void) rtems_signal_send(
    _Per_CPU_Get_executing( cpu_self )->Object.id,
    _ASR_Floating_point_exception_signal_set
  );
  _Thread_Dispatch_direct( cpu_self );
  _Internal_error( INTERNAL_ERROR_SIGNAL_HANDLING_RETURNED );
}

void _ASR_Signal_floating_point_exceptions(
  Internal_errors_Source source,
  bool                   always_set_to_false,
  Internal_errors_t      code
)
{
  CPU_Exception_frame *frame;
  Per_CPU_Control     *cpu_self;

  (void) always_set_to_false;

  if ( source != RTEMS_FATAL_SOURCE_EXCEPTION ) {
    return;
  }

  frame = (CPU_Exception_frame *) code;

  if ( !_CPU_Exception_is_floating_point_exception( frame ) ) {
    return;
  }

  if ( !_CPU_Exception_are_interrupts_enabled( frame ) ) {
    return;
  }

  cpu_self = _Per_CPU_Get();

  if ( cpu_self->thread_dispatch_disable_level != 0 ) {
    return;
  }

  cpu_self->thread_dispatch_disable_level = 1;
  _CPU_Exception_clear_floating_point_exception( frame );
  _CPU_Exception_set_program_counter(
    frame,
    _ASR_Deliver_floating_point_exception_signal_set
  );
  _CPU_Exception_resume( frame );
}
#endif
