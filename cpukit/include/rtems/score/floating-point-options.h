/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSScoreThread
 *
 * @brief This header file provides floating-point options for threads.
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

#ifndef _RTEMS_SCORE_FLOATING_POINT_OPTIONS_H
#define _RTEMS_SCORE_FLOATING_POINT_OPTIONS_H

#include <stdint.h>
#include <sys/cdefs.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @ingroup RTEMSScoreThread
 *
 * @brief This floating-point option enables the floating-point exception
 *   trap of an inexact result.
 */
#define RTEMS_FLOATING_POINT_SIGNAL_INEXACT UINT32_C( 0x1 )

/**
 * @ingroup RTEMSScoreThread
 *
 * @brief This floating-point option enables the floating-point exception
 *   trap of an invalid operation.
 */
#define RTEMS_FLOATING_POINT_SIGNAL_INVALID UINT32_C( 0x2 )

/**
 * @ingroup RTEMSScoreThread
 *
 * @brief This floating-point option enables the floating-point exception
 *   trap of a division by zero.
 */
#define RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO UINT32_C( 0x4 )

/**
 * @ingroup RTEMSScoreThread
 *
 * @brief This floating-point option enables the floating-point exception
 *   trap of an underflow.
 */
#define RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW UINT32_C( 0x8 )

/**
 * @ingroup RTEMSScoreThread
 *
 * @brief This floating-point option enables the floating-point exception
 *   trap of an overflow.
 */
#define RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW UINT32_C( 0x10 )

/**
 * @ingroup RTEMSScoreThread
 *
 * @brief This floating-point option set contains every floating-point option
 *   which enables a floating-point exception trap.
 */
#define RTEMS_FLOATING_POINT_SIGNAL_ALL       \
  ( RTEMS_FLOATING_POINT_SIGNAL_INEXACT |     \
    RTEMS_FLOATING_POINT_SIGNAL_INVALID |     \
    RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO | \
    RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW |   \
    RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW )

/**
 * @ingroup RTEMSScoreThread
 *
 * @brief This thread-local object contains the floating-point options of the
 *   executing thread.
 */
extern _Thread_local uint32_t _Thread_Floating_point_options;

#ifdef __cplusplus
}
#endif

#endif /* _RTEMS_SCORE_FLOATING_POINT_OPTIONS_H */
