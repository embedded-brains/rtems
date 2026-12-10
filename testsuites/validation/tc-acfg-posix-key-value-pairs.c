/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup AcfgValPosixKeyValuePairs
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

#include <rtems/posix/keyimpl.h>

#include <rtems/test.h>

/**
 * @defgroup AcfgValPosixKeyValuePairs spec:/acfg/val/posix-key-value-pairs
 *
 * @ingroup TestsuitesValidationAcfg1
 *
 * @brief Tests the default value of CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS.
 *
 * The test suite defines CONFIGURE_MAXIMUM_POSIX_KEYS and
 * CONFIGURE_MAXIMUM_TASKS to two. It defines neither
 * CONFIGURE_MAXIMUM_POSIX_THREADS nor CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS.
 * No thread associated a value with a key before the test.
 *
 * This test case performs the following actions:
 *
 * - Count the inactive key value pairs of the pool.
 *
 *   - Check that the pool holds a key value pair for each combination of a key
 *     and a task or POSIX thread. This is the default value of
 *     CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS.
 *
 * @{
 */

#define MAX_KEYS 2

#define MAX_TASKS 2

#define MAX_POSIX_THREADS 0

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

/**
 * @brief Count the inactive key value pairs of the pool.
 */
static void AcfgValPosixKeyValuePairs_Action_0( void )
{
  size_t count;

  count = CountFreePairs();

  /*
   * Check that the pool holds a key value pair for each combination of a key
   * and a task or POSIX thread. This is the default value of
   * CONFIGURE_MAXIMUM_POSIX_KEY_VALUE_PAIRS.
   */
  T_eq_sz( count, MAX_KEYS * ( MAX_TASKS + MAX_POSIX_THREADS ) );
}

/**
 * @fn void T_case_body_AcfgValPosixKeyValuePairs( void )
 */
T_TEST_CASE( AcfgValPosixKeyValuePairs )
{
  AcfgValPosixKeyValuePairs_Action_0();
}

/** @} */
