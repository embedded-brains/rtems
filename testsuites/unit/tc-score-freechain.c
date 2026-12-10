/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup ScoreFreechainUnitFreechain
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

#include <rtems/score/freechainimpl.h>

#include <rtems/test.h>

/**
 * @defgroup ScoreFreechainUnitFreechain spec:/score/freechain/unit/freechain
 *
 * @ingroup TestsuitesUnitNoClock0
 *
 * @brief Unit tests for the free chain implementation.
 *
 * The free chain provides the key value pairs of the thread-specific data
 * keys.
 *
 * This test case performs the following actions:
 *
 * - Initialize a free chain with two nodes and get three nodes without an
 *   extension of the free chain.
 *
 *   - Check that the free chain provided the initial nodes in their order.
 *
 *   - Check that the empty free chain provided no node, since the number of
 *     nodes to extend was zero.
 *
 * - Put NULL onto the empty free chain.
 *
 *   - Check that the free chain is still empty.
 *
 * - Put a node onto the empty free chain and get a node.
 *
 *   - Check that the free chain provided the node which was put onto it.
 *
 * - Get a node from the empty free chain where the allocation of the extension
 *   fails.
 *
 *   - Check that the free chain requested the memory of the extension.
 *
 *   - Check that the free chain provided no node and is still empty.
 *
 * - Get two nodes from the empty free chain where the allocation of the
 *   extension succeeds.
 *
 *   - Check that the free chain requested the memory of the extension.
 *
 *   - Check that the free chain provided the nodes of the extension in their
 *     order and is empty afterwards.
 *
 * @{
 */

typedef struct {
  Chain_Node node;
  int        data;
} TestNode;

static Freechain_Control freechain;

static TestNode initial_nodes[ 2 ];

static TestNode extension_nodes[ 2 ];

static bool allocation_fails;

static size_t allocated_size;

static void *Allocate( size_t size )
{
  allocated_size = size;

  if ( allocation_fails ) {
    return NULL;
  }

  return extension_nodes;
}

/**
 * @brief Initialize a free chain with two nodes and get three nodes without an
 *   extension of the free chain.
 */
static void ScoreFreechainUnitFreechain_Action_0( void )
{
  void *first;
  void *second;
  void *third;

  _Freechain_Initialize(
    &freechain,
    initial_nodes,
    RTEMS_ARRAY_SIZE( initial_nodes ),
    sizeof( initial_nodes[ 0 ] )
  );
  first = _Freechain_Get( &freechain, Allocate, 0, sizeof( TestNode ) );
  second = _Freechain_Get( &freechain, Allocate, 0, sizeof( TestNode ) );
  third = _Freechain_Get( &freechain, Allocate, 0, sizeof( TestNode ) );

  /*
   * Check that the free chain provided the initial nodes in their order.
   */
  T_eq_ptr( first, &initial_nodes[ 0 ] );
  T_eq_ptr( second, &initial_nodes[ 1 ] );

  /*
   * Check that the empty free chain provided no node, since the number of
   * nodes to extend was zero.
   */
  T_null( third );
  T_true( _Freechain_Is_empty( &freechain ) );
}

/**
 * @brief Put NULL onto the empty free chain.
 */
static void ScoreFreechainUnitFreechain_Action_1( void )
{
  _Freechain_Put( &freechain, NULL );

  /*
   * Check that the free chain is still empty.
   */
  T_true( _Freechain_Is_empty( &freechain ) );
}

/**
 * @brief Put a node onto the empty free chain and get a node.
 */
static void ScoreFreechainUnitFreechain_Action_2( void )
{
  void *first;

  _Freechain_Put( &freechain, &initial_nodes[ 1 ] );
  first = _Freechain_Get( &freechain, Allocate, 0, sizeof( TestNode ) );

  /*
   * Check that the free chain provided the node which was put onto it.
   */
  T_eq_ptr( first, &initial_nodes[ 1 ] );
  T_true( _Freechain_Is_empty( &freechain ) );
}

/**
 * @brief Get a node from the empty free chain where the allocation of the
 *   extension fails.
 */
static void ScoreFreechainUnitFreechain_Action_3( void )
{
  void *first;

  allocation_fails = true;
  first = _Freechain_Get(
    &freechain,
    Allocate,
    RTEMS_ARRAY_SIZE( extension_nodes ),
    sizeof( TestNode )
  );

  /*
   * Check that the free chain requested the memory of the extension.
   */
  T_eq_sz( allocated_size, sizeof( extension_nodes ) );

  /*
   * Check that the free chain provided no node and is still empty.
   */
  T_null( first );
  T_true( _Freechain_Is_empty( &freechain ) );
}

/**
 * @brief Get two nodes from the empty free chain where the allocation of the
 *   extension succeeds.
 */
static void ScoreFreechainUnitFreechain_Action_4( void )
{
  void *first;
  void *second;

  allocation_fails = false;
  allocated_size = 0;
  first = _Freechain_Get(
    &freechain,
    Allocate,
    RTEMS_ARRAY_SIZE( extension_nodes ),
    sizeof( TestNode )
  );
  second = _Freechain_Get( &freechain, Allocate, 0, sizeof( TestNode ) );

  /*
   * Check that the free chain requested the memory of the extension.
   */
  T_eq_sz( allocated_size, sizeof( extension_nodes ) );

  /*
   * Check that the free chain provided the nodes of the extension in their
   * order and is empty afterwards.
   */
  T_eq_ptr( first, &extension_nodes[ 0 ] );
  T_eq_ptr( second, &extension_nodes[ 1 ] );
  T_true( _Freechain_Is_empty( &freechain ) );
}

/**
 * @fn void T_case_body_ScoreFreechainUnitFreechain( void )
 */
T_TEST_CASE( ScoreFreechainUnitFreechain )
{
  ScoreFreechainUnitFreechain_Action_0();
  ScoreFreechainUnitFreechain_Action_1();
  ScoreFreechainUnitFreechain_Action_2();
  ScoreFreechainUnitFreechain_Action_3();
  ScoreFreechainUnitFreechain_Action_4();
}

/** @} */
