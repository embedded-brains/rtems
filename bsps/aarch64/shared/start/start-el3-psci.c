/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSBSPsAArch64Shared
 *
 * @brief This source file contains the dispatcher of the PSCI service in EL3.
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

#include <bsp.h>
#include <bsp/start.h>
#include <rtems/score/interr.h>

#ifdef BSP_START_ENABLE_EL3_PSCI

#define ESR_EC_SHIFT 26

#define ESR_EC_MASK 0x3f

#define ESR_EC_SMC64 0x17

#define ESR_ISS_IMM16_MASK 0xffff

#define PSCI_CPU_ON_64 0xc4000003

#define PSCI_SYSTEM_RESET 0x84000009

void _AArch64_Exception_el3_psci_dispatch( CPU_Exception_frame *frame );

void _AArch64_Exception_el3_psci_dispatch( CPU_Exception_frame *frame )
{
  uint64_t esr;

  esr = frame->register_syndrome;

  if (
    ( ( esr >> ESR_EC_SHIFT ) & ESR_EC_MASK ) == ESR_EC_SMC64 &&
    ( esr & ESR_ISS_IMM16_MASK ) == 0
  ) {
    switch ( (uint32_t) frame->register_x0 ) {
      case PSCI_CPU_ON_64:
        if ( frame->register_x2 == (uint64_t) (uintptr_t) _start ) {
          frame->register_x0 =
            (uint64_t) (int64_t) bsp_start_el3_psci_cpu_on( frame->register_x1 );
          return;
        }
        break;
      case PSCI_SYSTEM_RESET:
        bsp_start_el3_psci_system_reset();
      default:
        break;
    }
  }

  _Terminate( RTEMS_FATAL_SOURCE_EXCEPTION, (Internal_errors_t) frame );
}

#endif /* BSP_START_ENABLE_EL3_PSCI */
