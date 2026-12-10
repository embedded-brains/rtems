/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RtemsMallocReqHeapAllocateAlignedWithBoundary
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

#include <stdint.h>
#include <rtems/malloc.h>

#include "tx-heap.h"

#include <rtems/test.h>

/**
 * @defgroup RtemsMallocReqHeapAllocateAlignedWithBoundary \
 *   spec:/rtems/malloc/req/heap-allocate-aligned-with-boundary
 *
 * @ingroup TestsuitesValidation0
 *
 * @brief Tests the action requirement of
 *   rtems_heap_allocate_aligned_with_boundary().
 *
 * @{
 */

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_Zero,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Zero,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Zero,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Static,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_SysInit,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Task,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Isr,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Fatal,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Block,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Null,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Heap,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Parameter,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_Valid,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_Valid,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Allocated,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Nop,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_NA
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap;

typedef struct {
  uint16_t Skip : 1;
  uint16_t Pre_Size_NA : 1;
  uint16_t Pre_Alignment_NA : 1;
  uint16_t Pre_Boundary_NA : 1;
  uint16_t Pre_Fit_NA : 1;
  uint16_t Pre_Context_NA : 1;
  uint16_t Post_Status : 2;
  uint16_t Post_Alignment : 2;
  uint16_t Post_Boundary : 1;
  uint16_t Post_Size : 1;
  uint16_t Post_Heap : 2;
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Entry;

/**
 * @brief Test context for
 *   spec:/rtems/malloc/req/heap-allocate-aligned-with-boundary test case.
 */
typedef struct {
  /**
   * @brief This member contains the heap of the test.
   */
  HeapContext heap;

  /**
   * @brief This member contains the snapshot of the heap before the call.
   */
  HeapSnapshot before;

  /**
   * @brief This member contains the snapshot of the heap after the call.
   */
  HeapSnapshot after;

  /**
   * @brief This member contains the return value of the
   *   rtems_heap_allocate_aligned_with_boundary() call.
   */
  void *ptr;

  /**
   * @brief This member specifies the `size` parameter value.
   */
  size_t size;

  /**
   * @brief This member specifies the `alignment` parameter value.
   */
  uintptr_t alignment;

  /**
   * @brief This member specifies the `boundary` parameter value.
   */
  uintptr_t boundary;

  /**
   * @brief This member specifies the calling context of the call.
   */
  HeapCallContext call_context;

  struct {
    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 5 ];

    /**
     * @brief This member defines the representative index for the next action.
     */
    size_t rep;

    /**
     * @brief If this member is true, then the current run of the
     *   representatives should be skipped.
     */
    bool skip_rep;

    /**
     * @brief This member records the representatives which ran.
     */
    bool rep_ran[ 46 ];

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
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Context;

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Context
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Instance;

static const char *const
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Size[] = {
    "Zero",
    "NonZeroOne",
    "NonZeroMinMinusOne",
    "NonZeroMin",
    "NonZeroMinPlusOne",
    "NonZeroUnitMinusOne",
    "NonZeroUnit",
    "NonZeroUnitPlusOne",
    "NonZeroSlab",
    "NonZeroMax",
    "NonZeroAboveMax",
    "NonZeroSizeMax",
    "NA"
};

static const char *const
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Alignment[] = {
    "Zero",
    "NotPower2Three",
    "NotPower2PointerPlusOne",
    "NotPower2HeapPlusOne",
    "NotPower2TwiceHeapMinusOne",
    "NotPower2UintptrMax",
    "Power2One",
    "Power2Two",
    "Power2Pointer",
    "Power2Heap",
    "Power2TwiceHeap",
    "Power2Slab",
    "NA"
};

static const char *const
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Boundary[] = {
    "Zero",
    "NotPower2Three",
    "NotPower2HeapPlusOne",
    "NotPower2UintptrMax",
    "BelowAlignmentGreatest",
    "BelowSizeLeast",
    "FitsLeast",
    "NA"
};

static const char *const
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Fit[] =
    { "YesEmpty", "YesExact", "YesOffset", "NoExhausted", "NoShort", "NA" };

static const char *const
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Context[] =
    { "Static", "SysInit", "Task", "Isr", "Fatal", "NA" };

static const char *const *const
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc[] = {
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Size,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Alignment,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Boundary,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Fit,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc_Context,
    NULL
};

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_One,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_MinMinusOne,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Min,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_MinPlusOne,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_UnitMinusOne,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Unit,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_UnitPlusOne,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Slab,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Max,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_AboveMax,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_SizeMax
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Rep;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_Three,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_PointerPlusOne,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_HeapPlusOne,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_TwiceHeapMinusOne,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_UintptrMax
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_Rep;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_One,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Two,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Pointer,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Heap,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_TwiceHeap,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Slab
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Rep;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_Three,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_HeapPlusOne,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_UintptrMax
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_Rep;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment_Greatest
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment_Rep;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize_Least
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize_Rep;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits_Least
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits_Rep;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Empty,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Exact,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Offset
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Rep;

typedef enum {
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_Exhausted,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_Short
} RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_Rep;

static const uint8_t
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Size[] =
    { 0, 1, 12, 13 };

static const uint8_t
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Alignment[] =
    { 0, 1, 6, 12, 13 };

static const uint8_t
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Boundary[] =
    { 0, 1, 4, 5, 6, 7, 8 };

static const uint8_t
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Fit[] =
    { 0, 3, 5, 6 };

static const uint8_t
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Context[] =
    { 0, 1, 2, 3, 4, 5, 6 };

static const uint8_t *const
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset[] = {
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Size,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Alignment,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Boundary,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Fit,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset_Context
};

static size_t
RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx,
  size_t                                                       index
)
{
  const uint8_t *offsets;
  size_t         state;

  offsets =
    RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset[ index ];
  state = ctx->Map.pcs[ index ];

  return offsets[ state + 1 ] - offsets[ state ];
}

static size_t RtemsMallocReqHeapAllocateAlignedWithBoundary_GetProductCount_0(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
           ctx,
           0
         ) *
         RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
           ctx,
           1
         ) *
         RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
           ctx,
           2
         ) *
         RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
           ctx,
           3
         );
}

static size_t RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx,
  size_t                                                       index
)
{
  size_t rep;
  size_t count;

  rep = ctx->Map.rep;

  switch ( index ) {
    case 0:
      count = RtemsMallocReqHeapAllocateAlignedWithBoundary_GetProductCount_0(
        ctx
      );

      if ( rep >= count ) {
        rep = count - 1;
      }

      return rep /
             ( RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
                 ctx,
                 1
               ) *
               RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
                 ctx,
                 2
               ) *
               RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
                 ctx,
                 3
               ) );

    case 1:
      count = RtemsMallocReqHeapAllocateAlignedWithBoundary_GetProductCount_0(
        ctx
      );

      if ( rep >= count ) {
        rep = count - 1;
      }

      return ( rep /
               ( RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
                   ctx,
                   2
                 ) *
                 RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
                   ctx,
                   3
                 ) ) ) %
             RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
               ctx,
               1
             );

    case 2:
      count = RtemsMallocReqHeapAllocateAlignedWithBoundary_GetProductCount_0(
        ctx
      );

      if ( rep >= count ) {
        rep = count - 1;
      }

      return ( rep /
               RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
                 ctx,
                 3
               ) ) %
             RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
               ctx,
               2
             );

    case 3:
      count = RtemsMallocReqHeapAllocateAlignedWithBoundary_GetProductCount_0(
        ctx
      );

      if ( rep >= count ) {
        rep = count - 1;
      }

      return rep %
             RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
               ctx,
               3
             );

    default:
      break;
  }

  count =
    RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
      ctx,
      index
    );

  if ( rep < count ) {
    return rep;
  }

  return count - 1;
}

static size_t
RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCount(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  size_t count;
  size_t i;

  count = 1;

  for ( i = 0; i < 5; ++i ) {
    size_t count_of_condition;

    count_of_condition =
      RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCountOf(
        ctx,
        i
      );

    if ( count_of_condition > count ) {
      count = count_of_condition;
    }
  }

  if (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_GetProductCount_0( ctx ) >
    count
  ) {
    count = RtemsMallocReqHeapAllocateAlignedWithBoundary_GetProductCount_0(
      ctx
    );
  }

  return count;
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 0 );
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 1 );
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 1 );
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 2 );
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 2 );
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 2 );
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 2 );
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 3 );
}

static RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_Rep
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_GetRepresentative(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return (
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_Rep
  ) RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative( ctx, 3 );
}

static const uint8_t
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepBase[] =
    { 0, 13, 26, 34, 40 };

static const uint8_t
  RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepStates[] =
    { 2, 3, 5, 2, 5 };

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_ResetRepresentatives(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  size_t i;

  for ( i = 0; i < 46; ++i ) {
    ctx->Map.rep_ran[ i ] = false;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_MarkRepresentatives(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  size_t i;

  if ( ctx->Map.skip_rep ) {
    return;
  }

  for ( i = 0; i < 5; ++i ) {
    size_t rep;

    rep = RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepBase[ i ] +
          RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset
            [ i ][ ctx->Map.pcs[ i ] ] +
          RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative(
            ctx,
            i
          );
    ctx->Map.rep_ran[ rep ] = true;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_CheckRepresentatives(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  size_t i;

  for ( i = 0; i < 5; ++i ) {
    const uint8_t *offsets;
    const bool    *ran;
    size_t         state;

    offsets = RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset[ i ];
    ran = &ctx->Map.rep_ran
             [ RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepBase[ i ] ];

    for (
      state = 0;
      state < RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepStates[ i ];
      ++state
    ) {
      size_t k;
      bool   any;

      any = false;

      for ( k = offsets[ state ]; k < offsets[ state + 1 ]; ++k ) {
        any = any || ran[ k ];
      }

      if ( any ) {
        for ( k = offsets[ state ]; k < offsets[ state + 1 ]; ++k ) {
          T_quiet_true(
            ran[ k ],
            "representative %s did not run",
            RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc[ i ][ k ]
          );
        }
      }
    }
  }
}

static uintptr_t Maximum( uintptr_t a, uintptr_t b )
{
  return a > b ? a : b;
}

/* Returns the least power of two not less than the value, else zero. */
static uintptr_t PowerOfTwoAtLeast( uintptr_t value )
{
  uintptr_t power;

  power = 1;

  while ( power < value ) {
    if ( power > UINTPTR_MAX / 2 ) {
      return 0;
    }

    power *= 2;
  }

  return power;
}

/* Returns the greatest power of two less than the value, else zero. */
static uintptr_t PowerOfTwoBelow( uintptr_t value )
{
  uintptr_t power;

  if ( value <= 1 ) {
    return 0;
  }

  power = 1;

  while ( power <= ( value - 1 ) / 2 ) {
    power *= 2;
  }

  return power;
}

/* Returns the alignment, if the heap accepts it, else zero. */
static uintptr_t ValidAlignment(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  if ( ( ctx->alignment & ( ctx->alignment - 1 ) ) != 0 ) {
    return 0;
  }

  return ctx->alignment;
}

/* Returns the boundary, if the heap accepts it, else zero. */
static uintptr_t ValidBoundary(
  const RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  return HeapFitBoundary( ctx->boundary, ValidAlignment( ctx ), ctx->size );
}

/*
 * Exhausts the heap except one free block of the size.  The block satisfies
 * a request with the alignment and the boundary, if the heap accepts them.
 */
static void LeaveFreeBlock(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx,
  uintptr_t                                              size
)
{
  void *block;

  block = _RBHeap_Allocate_aligned_with_boundary(
    &_Malloc_Heap,
    size,
    ValidAlignment( ctx ),
    ValidBoundary( ctx )
  );
  HeapExhaust( &_Malloc_Heap );

  if ( block != NULL ) {
    T_quiet_true( _RBHeap_Free( &_Malloc_Heap, block ) );
  }
}

static void CallAction( void *arg )
{
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx;

  ctx = arg;
  HeapTakeSnapshot( &_Malloc_Heap, &ctx->before );
  ctx->ptr = rtems_heap_allocate_aligned_with_boundary(
    ctx->size,
    ctx->alignment,
    ctx->boundary
  );
  HeapTakeSnapshot( &_Malloc_Heap, &ctx->after );
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_Prepare(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size state
)
{
  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_Zero: {
      /*
       * While the `size` parameter is equal to zero.
       */
      ctx->size = 0;
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero: {
      /*
       * While the `size` parameter is not equal to zero.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_One: {
          ctx->size = 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_MinMinusOne: {
          ctx->size = RBHEAP_MIN_SIZE - 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Min: {
          ctx->size = RBHEAP_MIN_SIZE;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_MinPlusOne: {
          ctx->size = RBHEAP_MIN_SIZE + 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_UnitMinusOne: {
          ctx->size = RBHEAP_MIN_SIZE + RBHEAP_ALIGNMENT - 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Unit: {
          ctx->size = RBHEAP_MIN_SIZE + RBHEAP_ALIGNMENT;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_UnitPlusOne: {
          ctx->size = RBHEAP_MIN_SIZE + RBHEAP_ALIGNMENT + 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Slab: {
          ctx->size = RBHEAP_SLAB_SIZE;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_Max: {
          ctx->size = RBHEAP_MAX_SIZE;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_AboveMax: {
          ctx->size = RBHEAP_MAX_SIZE + 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NonZero_SizeMax: {
          ctx->size = SIZE_MAX;
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NA:
      break;
  }
}

static void
RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Prepare(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context      *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment state
)
{
  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Zero: {
      /*
       * While the `alignment` parameter is equal to zero.
       */
      ctx->alignment = 0;
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2: {
      /*
       * While the `alignment` parameter is not equal to zero, while the
       * `alignment` parameter is not a power of two.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_Three: {
          ctx->alignment = 3;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_PointerPlusOne: {
          ctx->alignment = sizeof( void * ) + 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_HeapPlusOne: {
          ctx->alignment = RBHEAP_ALIGNMENT + 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_TwiceHeapMinusOne: {
          ctx->alignment = 2 * RBHEAP_ALIGNMENT - 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NotPower2_UintptrMax: {
          ctx->alignment = UINTPTR_MAX;
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2: {
      /*
       * While the `alignment` parameter is a power of two.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_One: {
          ctx->alignment = 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Two: {
          ctx->alignment = 2;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Pointer: {
          ctx->alignment = sizeof( void * );
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Heap: {
          ctx->alignment = RBHEAP_ALIGNMENT;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_TwiceHeap: {
          ctx->alignment = 2 * RBHEAP_ALIGNMENT;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Power2_Slab: {
          ctx->alignment = RBHEAP_SLAB_SIZE;
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Prepare(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context     *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary state
)
{
  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Zero: {
      /*
       * While the `boundary` parameter is equal to zero.
       */
      ctx->boundary = 0;
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2: {
      /*
       * While the `boundary` parameter is not equal to zero, while the
       * `boundary` parameter is not a power of two.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_Three: {
          ctx->boundary = 3;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_HeapPlusOne: {
          ctx->boundary = RBHEAP_ALIGNMENT + 1;
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NotPower2_UintptrMax: {
          ctx->boundary = UINTPTR_MAX;
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment: {
      /*
       * While the `boundary` parameter is a power of two, while the `boundary`
       * parameter is less than the `alignment` parameter.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowAlignment_Greatest: {
          ctx->boundary = PowerOfTwoBelow( ctx->alignment );

          if ( ctx->boundary == 0 ) {
            ctx->Map.skip_rep = true;
          }
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize: {
      /*
       * While the `boundary` parameter is a power of two, while the `boundary`
       * parameter is greater than or equal to the `alignment` parameter, while
       * the `boundary` parameter is less than the `size` parameter.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_BelowSize_Least: {
          ctx->boundary = PowerOfTwoAtLeast( Maximum( ctx->alignment, 1 ) );

          if ( ctx->boundary == 0 || ctx->boundary >= ctx->size ) {
            ctx->Map.skip_rep = true;
          }
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits: {
      /*
       * While the `boundary` parameter is a power of two, while the `boundary`
       * parameter is greater than or equal to the `alignment` parameter, while
       * the `boundary` parameter is greater than or equal to the `size`
       * parameter.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Fits_Least: {
          ctx->boundary = PowerOfTwoAtLeast(
            Maximum( Maximum( ctx->alignment, 1 ), ctx->size )
          );

          if ( ctx->boundary == 0 ) {
            ctx->Map.skip_rep = true;
          }
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Prepare(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit  state
)
{
  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes: {
      /*
       * While the search of the C Program Heap for the request finds a free
       * block which satisfies the request.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Empty: {
          if ( ctx->size > HeapGetLargestAllocatableSize( &_Malloc_Heap ) ) {
            ctx->Map.skip_rep = true;
          }
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Exact: {
          if ( ctx->size > HeapGetLargestAllocatableSize( &_Malloc_Heap ) ) {
            ctx->Map.skip_rep = true;
          } else {
            LeaveFreeBlock( ctx, ctx->size );
          }
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes_Offset: {
          if ( !HeapLeaveOffsetFreeBlock(
                 &_Malloc_Heap,
                 ctx->size,
                 ValidAlignment( ctx ),
                 ValidBoundary( ctx )
               ) ) {
            ctx->Map.skip_rep = true;
          }
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No: {
      /*
       * While the search of the C Program Heap for the request finds no free
       * block which satisfies the request.
       */
      switch (
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_GetRepresentative(
          ctx
        )
      ) {
        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_Exhausted: {
          HeapExhaust( &_Malloc_Heap );
          break;
        }

        case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_No_Short: {
          if (
            ctx->size >= RBHEAP_MIN_SIZE + RBHEAP_ALIGNMENT &&
            ctx->size <= HeapGetLargestAllocatableSize( &_Malloc_Heap )
          ) {
            LeaveFreeBlock( ctx, ctx->size - RBHEAP_ALIGNMENT );
          } else {
            HeapExhaust( &_Malloc_Heap );
          }
          break;
        }
      }
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Prepare(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context    *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context state
)
{
  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Static: {
      /*
       * While the function is called from within system initialization
       * context, while the system initialization did not initialize the C
       * Program Heap.
       */
      ctx->call_context = HEAP_CALL_STATIC;
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_SysInit: {
      /*
       * While the function is called from within system initialization
       * context, while the system initialization initialized the C Program
       * Heap.
       */
      ctx->call_context = HEAP_CALL_SYSINIT;
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Task: {
      /*
       * While the function is called from within task context.
       */
      ctx->call_context = HEAP_CALL_TASK;
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Isr: {
      /*
       * While the function is called from within interrupt context.
       */
      ctx->call_context = HEAP_CALL_ISR;
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Fatal: {
      /*
       * While the function is called from within fatal context.
       */
      ctx->call_context = HEAP_CALL_FATAL;
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Check(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context    *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status state
)
{
  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Block: {
      /*
       * The return value of rtems_heap_allocate_aligned_with_boundary() shall
       * be the begin address of a used block of the C Program Heap.
       */
      T_not_null( ctx->ptr );
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Null: {
      /*
       * The return value of rtems_heap_allocate_aligned_with_boundary() shall
       * be equal to NULL.
       */
      T_null( ctx->ptr );
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Check(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context       *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment state
)
{
  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Heap: {
      /*
       * The begin address of the used block shall be an integral multiple of
       * the heap alignment of the target architecture.
       */
      T_eq_uptr( (uintptr_t) ctx->ptr % CPU_HEAP_ALIGNMENT, 0 );
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Parameter: {
      /*
       * The begin address of the used block shall be an integral multiple of
       * the `alignment` parameter and of the heap alignment of the target
       * architecture.
       */
      T_eq_uptr( (uintptr_t) ctx->ptr % ctx->alignment, 0 );
      T_eq_uptr( (uintptr_t) ctx->ptr % CPU_HEAP_ALIGNMENT, 0 );
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_Check(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context      *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary state
)
{
  uintptr_t begin;
  uintptr_t next;

  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_Valid: {
      /*
       * The begin address of the used block plus the `size` parameter shall be
       * less than or equal to the least integral multiple of the `boundary`
       * parameter which is greater than the begin address.
       */
      begin = (uintptr_t) ctx->ptr;
      next = ( begin / ctx->boundary + 1 ) * ctx->boundary;
      T_le_uptr( begin + ctx->size, next );
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_Check(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context  *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size state
)
{
  uintptr_t size;

  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_Valid: {
      /*
       * The size of the used block shall be greater than or equal to the
       * `size` parameter.
       */
      T_true( _RBHeap_Size_of_block( &_Malloc_Heap, ctx->ptr, &size ) );
      T_ge_uptr( size, ctx->size );
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Check(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context  *ctx,
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap state
)
{
  switch ( state ) {
    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Allocated: {
      /*
       * The C Program Heap shall have one more used block.
       */
      T_eq_u32( ctx->after.used_blocks, ctx->before.used_blocks + 1 );
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Nop: {
      /*
       * The used blocks and the free blocks of the C Program Heap shall not be
       * changed by the rtems_heap_allocate_aligned_with_boundary() call.
       */
      T_eq_u32( ctx->after.used_blocks, ctx->before.used_blocks );
      T_eq_u32( ctx->after.free_blocks, ctx->before.free_blocks );
      T_eq_uptr( ctx->after.free_size, ctx->before.free_size );
      break;
    }

    case RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_NA:
      break;
  }
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Setup(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  HeapInstall( &ctx->heap );
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Setup_Wrap(
  void *arg
)
{
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Setup( ctx );
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Teardown(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  HeapRestore( &ctx->heap );
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Teardown_Wrap(
  void *arg
)
{
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Teardown( ctx );
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Prepare(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  HeapReset( &ctx->heap );
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_Action(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  HeapCallInContext( ctx->call_context, CallAction, ctx );
}

/* clang-format off */

static const RtemsMallocReqHeapAllocateAlignedWithBoundary_Entry
RtemsMallocReqHeapAllocateAlignedWithBoundary_Entries[] = {
  { 0, 0, 0, 0, 0, 0,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Null,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Nop },
  { 1, 0, 0, 0, 0, 0,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_NA },
  { 1, 0, 0, 0, 0, 0,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_NA },
  { 0, 0, 0, 0, 0, 0,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Block,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Heap,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_Valid,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Allocated },
  { 0, 0, 0, 0, 0, 0,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Block,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Heap,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_Valid,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_Valid,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Allocated },
  { 0, 0, 0, 0, 0, 0,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Block,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Parameter,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_NA,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_Valid,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Allocated },
  { 0, 0, 0, 0, 0, 0,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Block,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Parameter,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_Valid,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_Valid,
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Allocated }
};

static const uint8_t
RtemsMallocReqHeapAllocateAlignedWithBoundary_Map[] = {
  0, 3, 3, 3, 3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2,
  2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 5,
  5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 6, 6, 6, 6, 0, 0, 0, 0, 0, 0, 3, 3, 3, 3, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 4, 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 5, 5, 5, 5, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
  0, 0, 0, 0, 0, 6, 6, 6, 6, 0, 0, 0, 0, 0
};

/* clang-format on */

static size_t RtemsMallocReqHeapAllocateAlignedWithBoundary_Scope(
  void  *arg,
  char  *buf,
  size_t n
)
{
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    size_t pcd[ 5 ];
    size_t i;

    for ( i = 0; i < 5; ++i ) {
      pcd[ i ] =
        RtemsMallocReqHeapAllocateAlignedWithBoundary_PreRepOffset
          [ i ][ ctx->Map.pcs[ i ] ] +
        RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentative(
          ctx,
          i
        );
    }

    return T_get_scope(
      RtemsMallocReqHeapAllocateAlignedWithBoundary_PreDesc,
      buf,
      n,
      pcd
    );
  }

  return 0;
}

static T_fixture RtemsMallocReqHeapAllocateAlignedWithBoundary_Fixture = {
  .setup = RtemsMallocReqHeapAllocateAlignedWithBoundary_Setup_Wrap,
  .stop = NULL,
  .teardown = RtemsMallocReqHeapAllocateAlignedWithBoundary_Teardown_Wrap,
  .scope = RtemsMallocReqHeapAllocateAlignedWithBoundary_Scope,
  .initial_context = &RtemsMallocReqHeapAllocateAlignedWithBoundary_Instance
};

static inline RtemsMallocReqHeapAllocateAlignedWithBoundary_Entry
RtemsMallocReqHeapAllocateAlignedWithBoundary_PopEntry(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return RtemsMallocReqHeapAllocateAlignedWithBoundary_Entries
    [ RtemsMallocReqHeapAllocateAlignedWithBoundary_Map[ index ] ];
}

static void RtemsMallocReqHeapAllocateAlignedWithBoundary_TestVariant(
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx
)
{
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_Prepare(
    ctx,
    ctx->Map.pcs[ 0 ]
  );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Prepare(
    ctx,
    ctx->Map.pcs[ 1 ]
  );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Prepare(
    ctx,
    ctx->Map.pcs[ 2 ]
  );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Prepare(
    ctx,
    ctx->Map.pcs[ 3 ]
  );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Prepare(
    ctx,
    ctx->Map.pcs[ 4 ]
  );

  if ( ctx->Map.skip_rep ) {
    return;
  }

  RtemsMallocReqHeapAllocateAlignedWithBoundary_Action( ctx );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Status_Check(
    ctx,
    ctx->Map.entry.Post_Status
  );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Alignment_Check(
    ctx,
    ctx->Map.entry.Post_Alignment
  );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Boundary_Check(
    ctx,
    ctx->Map.entry.Post_Boundary
  );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Size_Check(
    ctx,
    ctx->Map.entry.Post_Size
  );
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Post_Heap_Check(
    ctx,
    ctx->Map.entry.Post_Heap
  );
}

/**
 * @fn void T_case_body_RtemsMallocReqHeapAllocateAlignedWithBoundary( void )
 */
T_TEST_CASE_FIXTURE(
  RtemsMallocReqHeapAllocateAlignedWithBoundary,
  &RtemsMallocReqHeapAllocateAlignedWithBoundary_Fixture
)
{
  RtemsMallocReqHeapAllocateAlignedWithBoundary_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;
  RtemsMallocReqHeapAllocateAlignedWithBoundary_ResetRepresentatives( ctx );

  for (
    ctx->Map.pcs[ 0 ] =
      RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_Zero;
    ctx->Map.pcs[ 0 ] <
    RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Size_NA;
    ++ctx->Map.pcs[ 0 ]
  ) {
    for (
      ctx->Map.pcs[ 1 ] =
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_Zero;
      ctx->Map.pcs[ 1 ] <
      RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Alignment_NA;
      ++ctx->Map.pcs[ 1 ]
    ) {
      for (
        ctx->Map.pcs[ 2 ] =
          RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_Zero;
        ctx->Map.pcs[ 2 ] <
        RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Boundary_NA;
        ++ctx->Map.pcs[ 2 ]
      ) {
        for (
          ctx->Map.pcs[ 3 ] =
            RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_Yes;
          ctx->Map.pcs[ 3 ] <
          RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Fit_NA;
          ++ctx->Map.pcs[ 3 ]
        ) {
          for (
            ctx->Map.pcs[ 4 ] =
              RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_Static;
            ctx->Map.pcs[ 4 ] <
            RtemsMallocReqHeapAllocateAlignedWithBoundary_Pre_Context_NA;
            ++ctx->Map.pcs[ 4 ]
          ) {
            ctx->Map.entry =
              RtemsMallocReqHeapAllocateAlignedWithBoundary_PopEntry( ctx );

            if ( ctx->Map.entry.Skip ) {
              continue;
            }

            for (
              ctx->Map.rep = 0;
              ctx->Map.rep <
              RtemsMallocReqHeapAllocateAlignedWithBoundary_GetRepresentativeCount(
                ctx
              );
              ++ctx->Map.rep
            ) {
              ctx->Map.skip_rep = false;
              RtemsMallocReqHeapAllocateAlignedWithBoundary_Prepare( ctx );
              RtemsMallocReqHeapAllocateAlignedWithBoundary_TestVariant( ctx );

              RtemsMallocReqHeapAllocateAlignedWithBoundary_MarkRepresentatives(
                ctx
              );
            }
          }
        }
      }
    }
  }

  RtemsMallocReqHeapAllocateAlignedWithBoundary_CheckRepresentatives( ctx );
}

/** @} */
