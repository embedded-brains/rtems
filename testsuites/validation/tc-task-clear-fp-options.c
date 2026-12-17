/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RtemsTaskReqClearFpOptions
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

#include <fenv.h>
#include <rtems.h>

#include <rtems/test.h>

/**
 * @defgroup RtemsTaskReqClearFpOptions spec:/rtems/task/req/clear-fp-options
 *
 * @ingroup TestsuitesValidationFpu
 *
 * @brief Tests the action requirement of
 *   rtems_task_clear_floating_point_options().
 *
 * @{
 */

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_Yes,
  RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_No,
  RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_NA
} RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_Yes,
  RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_No,
  RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_NA
} RtemsTaskReqClearFpOptions_Pre_ClearDivByZero;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_CurrentInexact_Yes,
  RtemsTaskReqClearFpOptions_Pre_CurrentInexact_No,
  RtemsTaskReqClearFpOptions_Pre_CurrentInexact_NA
} RtemsTaskReqClearFpOptions_Pre_CurrentInexact;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_ClearInexact_Yes,
  RtemsTaskReqClearFpOptions_Pre_ClearInexact_No,
  RtemsTaskReqClearFpOptions_Pre_ClearInexact_NA
} RtemsTaskReqClearFpOptions_Pre_ClearInexact;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_Yes,
  RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_No,
  RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_NA
} RtemsTaskReqClearFpOptions_Pre_CurrentInvalid;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_ClearInvalid_Yes,
  RtemsTaskReqClearFpOptions_Pre_ClearInvalid_No,
  RtemsTaskReqClearFpOptions_Pre_ClearInvalid_NA
} RtemsTaskReqClearFpOptions_Pre_ClearInvalid;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_Yes,
  RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_No,
  RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_NA
} RtemsTaskReqClearFpOptions_Pre_CurrentOverflow;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_ClearOverflow_Yes,
  RtemsTaskReqClearFpOptions_Pre_ClearOverflow_No,
  RtemsTaskReqClearFpOptions_Pre_ClearOverflow_NA
} RtemsTaskReqClearFpOptions_Pre_ClearOverflow;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_Yes,
  RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_No,
  RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_NA
} RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow;

typedef enum {
  RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_Yes,
  RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_No,
  RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_NA
} RtemsTaskReqClearFpOptions_Pre_ClearUnderflow;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
  RtemsTaskReqClearFpOptions_Post_DivByZero_No,
  RtemsTaskReqClearFpOptions_Post_DivByZero_NA
} RtemsTaskReqClearFpOptions_Post_DivByZero;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
  RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
  RtemsTaskReqClearFpOptions_Post_PrevDivByZero_NA
} RtemsTaskReqClearFpOptions_Post_PrevDivByZero;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
  RtemsTaskReqClearFpOptions_Post_Inexact_No,
  RtemsTaskReqClearFpOptions_Post_Inexact_NA
} RtemsTaskReqClearFpOptions_Post_Inexact;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
  RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
  RtemsTaskReqClearFpOptions_Post_PrevInexact_NA
} RtemsTaskReqClearFpOptions_Post_PrevInexact;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
  RtemsTaskReqClearFpOptions_Post_Invalid_No,
  RtemsTaskReqClearFpOptions_Post_Invalid_NA
} RtemsTaskReqClearFpOptions_Post_Invalid;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
  RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
  RtemsTaskReqClearFpOptions_Post_PrevInvalid_NA
} RtemsTaskReqClearFpOptions_Post_PrevInvalid;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
  RtemsTaskReqClearFpOptions_Post_Overflow_No,
  RtemsTaskReqClearFpOptions_Post_Overflow_NA
} RtemsTaskReqClearFpOptions_Post_Overflow;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
  RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
  RtemsTaskReqClearFpOptions_Post_PrevOverflow_NA
} RtemsTaskReqClearFpOptions_Post_PrevOverflow;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
  RtemsTaskReqClearFpOptions_Post_Underflow_No,
  RtemsTaskReqClearFpOptions_Post_Underflow_NA
} RtemsTaskReqClearFpOptions_Post_Underflow;

typedef enum {
  RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes,
  RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No,
  RtemsTaskReqClearFpOptions_Post_PrevUnderflow_NA
} RtemsTaskReqClearFpOptions_Post_PrevUnderflow;

typedef struct {
  uint32_t Skip : 1;
  uint32_t Pre_CurrentDivByZero_NA : 1;
  uint32_t Pre_ClearDivByZero_NA : 1;
  uint32_t Pre_CurrentInexact_NA : 1;
  uint32_t Pre_ClearInexact_NA : 1;
  uint32_t Pre_CurrentInvalid_NA : 1;
  uint32_t Pre_ClearInvalid_NA : 1;
  uint32_t Pre_CurrentOverflow_NA : 1;
  uint32_t Pre_ClearOverflow_NA : 1;
  uint32_t Pre_CurrentUnderflow_NA : 1;
  uint32_t Pre_ClearUnderflow_NA : 1;
  uint32_t Post_DivByZero : 2;
  uint32_t Post_PrevDivByZero : 2;
  uint32_t Post_Inexact : 2;
  uint32_t Post_PrevInexact : 2;
  uint32_t Post_Invalid : 2;
  uint32_t Post_PrevInvalid : 2;
  uint32_t Post_Overflow : 2;
  uint32_t Post_PrevOverflow : 2;
  uint32_t Post_Underflow : 2;
  uint32_t Post_PrevUnderflow : 2;
} RtemsTaskReqClearFpOptions_Entry;

/**
 * @brief Test context for spec:/rtems/task/req/clear-fp-options test case.
 */
typedef struct {
  /**
   * @brief This member specifies the current set of floating-point options set
   *   for the current task.
   */
  uint32_t current_options;

  /**
   * @brief This member provides the `options` parameter value.
   */
  uint32_t options;

  /**
   * @brief This member contains the return value of
   *   rtems_task_clear_floating_point_options().
   */
  uint32_t status;

  /**
   * @brief This member provides the new set of floating-point options set for
   *   the current task.
   */
  uint32_t new_options;

  struct {
    /**
     * @brief This member defines the pre-condition states for the next action.
     */
    size_t pcs[ 10 ];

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
    RtemsTaskReqClearFpOptions_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} RtemsTaskReqClearFpOptions_Context;

static RtemsTaskReqClearFpOptions_Context RtemsTaskReqClearFpOptions_Instance;

static const char *const
  RtemsTaskReqClearFpOptions_PreDesc_CurrentDivByZero[] =
    { "Yes", "No", "NA" };

static const char *const RtemsTaskReqClearFpOptions_PreDesc_ClearDivByZero[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqClearFpOptions_PreDesc_CurrentInexact[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqClearFpOptions_PreDesc_ClearInexact[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqClearFpOptions_PreDesc_CurrentInvalid[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqClearFpOptions_PreDesc_ClearInvalid[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqClearFpOptions_PreDesc_CurrentOverflow[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqClearFpOptions_PreDesc_ClearOverflow[] =
  { "Yes", "No", "NA" };

static const char *const
  RtemsTaskReqClearFpOptions_PreDesc_CurrentUnderflow[] =
    { "Yes", "No", "NA" };

static const char *const RtemsTaskReqClearFpOptions_PreDesc_ClearUnderflow[] =
  { "Yes", "No", "NA" };

static const char *const *const RtemsTaskReqClearFpOptions_PreDesc[] = {
  RtemsTaskReqClearFpOptions_PreDesc_CurrentDivByZero,
  RtemsTaskReqClearFpOptions_PreDesc_ClearDivByZero,
  RtemsTaskReqClearFpOptions_PreDesc_CurrentInexact,
  RtemsTaskReqClearFpOptions_PreDesc_ClearInexact,
  RtemsTaskReqClearFpOptions_PreDesc_CurrentInvalid,
  RtemsTaskReqClearFpOptions_PreDesc_ClearInvalid,
  RtemsTaskReqClearFpOptions_PreDesc_CurrentOverflow,
  RtemsTaskReqClearFpOptions_PreDesc_ClearOverflow,
  RtemsTaskReqClearFpOptions_PreDesc_CurrentUnderflow,
  RtemsTaskReqClearFpOptions_PreDesc_ClearUnderflow,
  NULL
};

static void RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_Prepare(
  RtemsTaskReqClearFpOptions_Context             *ctx,
  RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option is set for
       * the current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option is cleared
       * for the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_Prepare(
  RtemsTaskReqClearFpOptions_Context           *ctx,
  RtemsTaskReqClearFpOptions_Pre_ClearDivByZero state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option is cleared in
       * the `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_CurrentInexact_Prepare(
  RtemsTaskReqClearFpOptions_Context           *ctx,
  RtemsTaskReqClearFpOptions_Pre_CurrentInexact state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_CurrentInexact_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INEXACT option is set for the
       * current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_INEXACT;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentInexact_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INEXACT option is cleared for
       * the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_INEXACT;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentInexact_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_ClearInexact_Prepare(
  RtemsTaskReqClearFpOptions_Context         *ctx,
  RtemsTaskReqClearFpOptions_Pre_ClearInexact state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_ClearInexact_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INEXACT option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_INEXACT;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearInexact_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INEXACT option is cleared in the
       * `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_INEXACT;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearInexact_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_Prepare(
  RtemsTaskReqClearFpOptions_Context           *ctx,
  RtemsTaskReqClearFpOptions_Pre_CurrentInvalid state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INVALID option is set for the
       * current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_INVALID;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INVALID option is cleared for
       * the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_INVALID;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_ClearInvalid_Prepare(
  RtemsTaskReqClearFpOptions_Context         *ctx,
  RtemsTaskReqClearFpOptions_Pre_ClearInvalid state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_ClearInvalid_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INVALID option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_INVALID;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearInvalid_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INVALID option is cleared in the
       * `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_INVALID;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearInvalid_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_Prepare(
  RtemsTaskReqClearFpOptions_Context            *ctx,
  RtemsTaskReqClearFpOptions_Pre_CurrentOverflow state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option is set for the
       * current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option is cleared for
       * the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_ClearOverflow_Prepare(
  RtemsTaskReqClearFpOptions_Context          *ctx,
  RtemsTaskReqClearFpOptions_Pre_ClearOverflow state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_ClearOverflow_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearOverflow_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option is cleared in
       * the `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearOverflow_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_Prepare(
  RtemsTaskReqClearFpOptions_Context             *ctx,
  RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option is set for the
       * current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option is cleared for
       * the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_Prepare(
  RtemsTaskReqClearFpOptions_Context           *ctx,
  RtemsTaskReqClearFpOptions_Pre_ClearUnderflow state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option is cleared in
       * the `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW;
      break;
    }

    case RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_DivByZero_Check(
  RtemsTaskReqClearFpOptions_Context       *ctx,
  RtemsTaskReqClearFpOptions_Post_DivByZero state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_DivByZero_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option shall be set for
       * the current task.
       */
      T_ne_u32(
        ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO,
        0
      );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_DivByZero_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option shall be cleared
       * for the current task.
       */
      T_eq_u32(
        ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO,
        0
      );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_DivByZero_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Check(
  RtemsTaskReqClearFpOptions_Context           *ctx,
  RtemsTaskReqClearFpOptions_Post_PrevDivByZero state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option shall be set in the
       * return value of rtems_task_clear_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option shall be cleared in
       * the return value of rtems_task_clear_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevDivByZero_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_Inexact_Check(
  RtemsTaskReqClearFpOptions_Context     *ctx,
  RtemsTaskReqClearFpOptions_Post_Inexact state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_Inexact_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INEXACT option shall be set for the
       * current task.
       */
      T_ne_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_INEXACT, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_Inexact_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INEXACT option shall be cleared for
       * the current task.
       */
      T_eq_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_INEXACT, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_Inexact_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_PrevInexact_Check(
  RtemsTaskReqClearFpOptions_Context         *ctx,
  RtemsTaskReqClearFpOptions_Post_PrevInexact state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INEXACT option shall be set in the
       * return value of rtems_task_clear_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_INEXACT, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevInexact_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INEXACT option shall be cleared in the
       * return value of rtems_task_clear_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_INEXACT, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevInexact_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_Invalid_Check(
  RtemsTaskReqClearFpOptions_Context     *ctx,
  RtemsTaskReqClearFpOptions_Post_Invalid state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_Invalid_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INVALID option shall be set for the
       * current task.
       */
      T_ne_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_INVALID, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_Invalid_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INVALID option shall be cleared for
       * the current task.
       */
      T_eq_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_INVALID, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_Invalid_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_PrevInvalid_Check(
  RtemsTaskReqClearFpOptions_Context         *ctx,
  RtemsTaskReqClearFpOptions_Post_PrevInvalid state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INVALID option shall be set in the
       * return value of rtems_task_clear_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_INVALID, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevInvalid_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INVALID option shall be cleared in the
       * return value of rtems_task_clear_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_INVALID, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevInvalid_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_Overflow_Check(
  RtemsTaskReqClearFpOptions_Context      *ctx,
  RtemsTaskReqClearFpOptions_Post_Overflow state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_Overflow_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option shall be set for the
       * current task.
       */
      T_ne_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_Overflow_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option shall be cleared for
       * the current task.
       */
      T_eq_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_Overflow_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_PrevOverflow_Check(
  RtemsTaskReqClearFpOptions_Context          *ctx,
  RtemsTaskReqClearFpOptions_Post_PrevOverflow state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option shall be set in the
       * return value of rtems_task_clear_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevOverflow_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option shall be cleared in
       * the return value of rtems_task_clear_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevOverflow_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_Underflow_Check(
  RtemsTaskReqClearFpOptions_Context       *ctx,
  RtemsTaskReqClearFpOptions_Post_Underflow state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_Underflow_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option shall be set for the
       * current task.
       */
      T_ne_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_Underflow_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option shall be cleared for
       * the current task.
       */
      T_eq_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_Underflow_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Check(
  RtemsTaskReqClearFpOptions_Context           *ctx,
  RtemsTaskReqClearFpOptions_Post_PrevUnderflow state
)
{
  switch ( state ) {
    case RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option shall be set in the
       * return value of rtems_task_clear_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option shall be cleared in
       * the return value of rtems_task_clear_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW, 0 );
      break;
    }

    case RtemsTaskReqClearFpOptions_Post_PrevUnderflow_NA:
      break;
  }
}

static void RtemsTaskReqClearFpOptions_Teardown( void )
{
  (void) rtems_task_clear_floating_point_options(
    RTEMS_FLOATING_POINT_SIGNAL_ALL
  );
}

static void RtemsTaskReqClearFpOptions_Teardown_Wrap( void *arg )
{
  RtemsTaskReqClearFpOptions_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  RtemsTaskReqClearFpOptions_Teardown();
}

static void RtemsTaskReqClearFpOptions_Prepare(
  RtemsTaskReqClearFpOptions_Context *ctx
)
{
  ctx->current_options = 0;
  ctx->options = 0;
}

static void RtemsTaskReqClearFpOptions_Action(
  RtemsTaskReqClearFpOptions_Context *ctx
)
{
  (void) rtems_task_clear_floating_point_options(
    RTEMS_FLOATING_POINT_SIGNAL_ALL
  );
  (void) rtems_task_set_floating_point_options( ctx->current_options );
  ctx->status = rtems_task_clear_floating_point_options( ctx->options );
  ctx->new_options = rtems_task_set_floating_point_options( 0 );
}

/* clang-format off */

static const RtemsTaskReqClearFpOptions_Entry
RtemsTaskReqClearFpOptions_Entries[] = {
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_No,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_No,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_No,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_No,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_No,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqClearFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqClearFpOptions_Post_Inexact_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqClearFpOptions_Post_Invalid_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqClearFpOptions_Post_Overflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqClearFpOptions_Post_Underflow_Yes,
    RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Yes }
};

static const uint8_t
RtemsTaskReqClearFpOptions_Map[] = {
  211, 212, 131, 131, 213, 214, 132, 132, 133, 134, 51, 51, 133, 134, 51, 51,
  215, 216, 135, 135, 217, 218, 136, 136, 137, 138, 52, 52, 137, 138, 52, 52,
  139, 140, 53, 53, 141, 142, 54, 54, 55, 56, 11, 11, 55, 56, 11, 11, 139, 140,
  53, 53, 141, 142, 54, 54, 55, 56, 11, 11, 55, 56, 11, 11, 219, 220, 143, 143,
  221, 222, 144, 144, 145, 146, 57, 57, 145, 146, 57, 57, 223, 224, 147, 147,
  225, 226, 148, 148, 149, 150, 58, 58, 149, 150, 58, 58, 151, 152, 59, 59,
  153, 154, 60, 60, 61, 62, 12, 12, 61, 62, 12, 12, 151, 152, 59, 59, 153, 154,
  60, 60, 61, 62, 12, 12, 61, 62, 12, 12, 155, 156, 63, 63, 157, 158, 64, 64,
  65, 66, 13, 13, 65, 66, 13, 13, 159, 160, 67, 67, 161, 162, 68, 68, 69, 70,
  14, 14, 69, 70, 14, 14, 71, 72, 15, 15, 73, 74, 16, 16, 17, 18, 1, 1, 17, 18,
  1, 1, 71, 72, 15, 15, 73, 74, 16, 16, 17, 18, 1, 1, 17, 18, 1, 1, 155, 156,
  63, 63, 157, 158, 64, 64, 65, 66, 13, 13, 65, 66, 13, 13, 159, 160, 67, 67,
  161, 162, 68, 68, 69, 70, 14, 14, 69, 70, 14, 14, 71, 72, 15, 15, 73, 74, 16,
  16, 17, 18, 1, 1, 17, 18, 1, 1, 71, 72, 15, 15, 73, 74, 16, 16, 17, 18, 1, 1,
  17, 18, 1, 1, 227, 228, 163, 163, 229, 230, 164, 164, 165, 166, 75, 75, 165,
  166, 75, 75, 231, 232, 167, 167, 233, 234, 168, 168, 169, 170, 76, 76, 169,
  170, 76, 76, 171, 172, 77, 77, 173, 174, 78, 78, 79, 80, 19, 19, 79, 80, 19,
  19, 171, 172, 77, 77, 173, 174, 78, 78, 79, 80, 19, 19, 79, 80, 19, 19, 235,
  236, 175, 175, 237, 238, 176, 176, 177, 178, 81, 81, 177, 178, 81, 81, 239,
  240, 179, 179, 241, 242, 180, 180, 181, 182, 82, 82, 181, 182, 82, 82, 183,
  184, 83, 83, 185, 186, 84, 84, 85, 86, 20, 20, 85, 86, 20, 20, 183, 184, 83,
  83, 185, 186, 84, 84, 85, 86, 20, 20, 85, 86, 20, 20, 187, 188, 87, 87, 189,
  190, 88, 88, 89, 90, 21, 21, 89, 90, 21, 21, 191, 192, 91, 91, 193, 194, 92,
  92, 93, 94, 22, 22, 93, 94, 22, 22, 95, 96, 23, 23, 97, 98, 24, 24, 25, 26,
  2, 2, 25, 26, 2, 2, 95, 96, 23, 23, 97, 98, 24, 24, 25, 26, 2, 2, 25, 26, 2,
  2, 187, 188, 87, 87, 189, 190, 88, 88, 89, 90, 21, 21, 89, 90, 21, 21, 191,
  192, 91, 91, 193, 194, 92, 92, 93, 94, 22, 22, 93, 94, 22, 22, 95, 96, 23,
  23, 97, 98, 24, 24, 25, 26, 2, 2, 25, 26, 2, 2, 95, 96, 23, 23, 97, 98, 24,
  24, 25, 26, 2, 2, 25, 26, 2, 2, 195, 196, 99, 99, 197, 198, 100, 100, 101,
  102, 27, 27, 101, 102, 27, 27, 199, 200, 103, 103, 201, 202, 104, 104, 105,
  106, 28, 28, 105, 106, 28, 28, 107, 108, 29, 29, 109, 110, 30, 30, 31, 32, 3,
  3, 31, 32, 3, 3, 107, 108, 29, 29, 109, 110, 30, 30, 31, 32, 3, 3, 31, 32, 3,
  3, 203, 204, 111, 111, 205, 206, 112, 112, 113, 114, 33, 33, 113, 114, 33,
  33, 207, 208, 115, 115, 209, 210, 116, 116, 117, 118, 34, 34, 117, 118, 34,
  34, 119, 120, 35, 35, 121, 122, 36, 36, 37, 38, 4, 4, 37, 38, 4, 4, 119, 120,
  35, 35, 121, 122, 36, 36, 37, 38, 4, 4, 37, 38, 4, 4, 123, 124, 39, 39, 125,
  126, 40, 40, 41, 42, 5, 5, 41, 42, 5, 5, 127, 128, 43, 43, 129, 130, 44, 44,
  45, 46, 6, 6, 45, 46, 6, 6, 47, 48, 7, 7, 49, 50, 8, 8, 9, 10, 0, 0, 9, 10,
  0, 0, 47, 48, 7, 7, 49, 50, 8, 8, 9, 10, 0, 0, 9, 10, 0, 0, 123, 124, 39, 39,
  125, 126, 40, 40, 41, 42, 5, 5, 41, 42, 5, 5, 127, 128, 43, 43, 129, 130, 44,
  44, 45, 46, 6, 6, 45, 46, 6, 6, 47, 48, 7, 7, 49, 50, 8, 8, 9, 10, 0, 0, 9,
  10, 0, 0, 47, 48, 7, 7, 49, 50, 8, 8, 9, 10, 0, 0, 9, 10, 0, 0, 195, 196, 99,
  99, 197, 198, 100, 100, 101, 102, 27, 27, 101, 102, 27, 27, 199, 200, 103,
  103, 201, 202, 104, 104, 105, 106, 28, 28, 105, 106, 28, 28, 107, 108, 29,
  29, 109, 110, 30, 30, 31, 32, 3, 3, 31, 32, 3, 3, 107, 108, 29, 29, 109, 110,
  30, 30, 31, 32, 3, 3, 31, 32, 3, 3, 203, 204, 111, 111, 205, 206, 112, 112,
  113, 114, 33, 33, 113, 114, 33, 33, 207, 208, 115, 115, 209, 210, 116, 116,
  117, 118, 34, 34, 117, 118, 34, 34, 119, 120, 35, 35, 121, 122, 36, 36, 37,
  38, 4, 4, 37, 38, 4, 4, 119, 120, 35, 35, 121, 122, 36, 36, 37, 38, 4, 4, 37,
  38, 4, 4, 123, 124, 39, 39, 125, 126, 40, 40, 41, 42, 5, 5, 41, 42, 5, 5,
  127, 128, 43, 43, 129, 130, 44, 44, 45, 46, 6, 6, 45, 46, 6, 6, 47, 48, 7, 7,
  49, 50, 8, 8, 9, 10, 0, 0, 9, 10, 0, 0, 47, 48, 7, 7, 49, 50, 8, 8, 9, 10, 0,
  0, 9, 10, 0, 0, 123, 124, 39, 39, 125, 126, 40, 40, 41, 42, 5, 5, 41, 42, 5,
  5, 127, 128, 43, 43, 129, 130, 44, 44, 45, 46, 6, 6, 45, 46, 6, 6, 47, 48, 7,
  7, 49, 50, 8, 8, 9, 10, 0, 0, 9, 10, 0, 0, 47, 48, 7, 7, 49, 50, 8, 8, 9, 10,
  0, 0, 9, 10, 0, 0
};

/* clang-format on */

static size_t RtemsTaskReqClearFpOptions_Scope(
  void  *arg,
  char  *buf,
  size_t n
)
{
  RtemsTaskReqClearFpOptions_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope(
      RtemsTaskReqClearFpOptions_PreDesc,
      buf,
      n,
      ctx->Map.pcs
    );
  }

  return 0;
}

static T_fixture RtemsTaskReqClearFpOptions_Fixture = {
  .setup = NULL,
  .stop = NULL,
  .teardown = RtemsTaskReqClearFpOptions_Teardown_Wrap,
  .scope = RtemsTaskReqClearFpOptions_Scope,
  .initial_context = &RtemsTaskReqClearFpOptions_Instance
};

static inline RtemsTaskReqClearFpOptions_Entry
RtemsTaskReqClearFpOptions_PopEntry( RtemsTaskReqClearFpOptions_Context *ctx )
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return RtemsTaskReqClearFpOptions_Entries
    [ RtemsTaskReqClearFpOptions_Map[ index ] ];
}

static void RtemsTaskReqClearFpOptions_TestVariant(
  RtemsTaskReqClearFpOptions_Context *ctx
)
{
  RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_Prepare(
    ctx,
    ctx->Map.pcs[ 0 ]
  );
  RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_Prepare(
    ctx,
    ctx->Map.pcs[ 1 ]
  );
  RtemsTaskReqClearFpOptions_Pre_CurrentInexact_Prepare(
    ctx,
    ctx->Map.pcs[ 2 ]
  );
  RtemsTaskReqClearFpOptions_Pre_ClearInexact_Prepare(
    ctx,
    ctx->Map.pcs[ 3 ]
  );
  RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_Prepare(
    ctx,
    ctx->Map.pcs[ 4 ]
  );
  RtemsTaskReqClearFpOptions_Pre_ClearInvalid_Prepare(
    ctx,
    ctx->Map.pcs[ 5 ]
  );
  RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_Prepare(
    ctx,
    ctx->Map.pcs[ 6 ]
  );
  RtemsTaskReqClearFpOptions_Pre_ClearOverflow_Prepare(
    ctx,
    ctx->Map.pcs[ 7 ]
  );
  RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_Prepare(
    ctx,
    ctx->Map.pcs[ 8 ]
  );
  RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_Prepare(
    ctx,
    ctx->Map.pcs[ 9 ]
  );
  RtemsTaskReqClearFpOptions_Action( ctx );
  RtemsTaskReqClearFpOptions_Post_DivByZero_Check(
    ctx,
    ctx->Map.entry.Post_DivByZero
  );
  RtemsTaskReqClearFpOptions_Post_PrevDivByZero_Check(
    ctx,
    ctx->Map.entry.Post_PrevDivByZero
  );
  RtemsTaskReqClearFpOptions_Post_Inexact_Check(
    ctx,
    ctx->Map.entry.Post_Inexact
  );
  RtemsTaskReqClearFpOptions_Post_PrevInexact_Check(
    ctx,
    ctx->Map.entry.Post_PrevInexact
  );
  RtemsTaskReqClearFpOptions_Post_Invalid_Check(
    ctx,
    ctx->Map.entry.Post_Invalid
  );
  RtemsTaskReqClearFpOptions_Post_PrevInvalid_Check(
    ctx,
    ctx->Map.entry.Post_PrevInvalid
  );
  RtemsTaskReqClearFpOptions_Post_Overflow_Check(
    ctx,
    ctx->Map.entry.Post_Overflow
  );
  RtemsTaskReqClearFpOptions_Post_PrevOverflow_Check(
    ctx,
    ctx->Map.entry.Post_PrevOverflow
  );
  RtemsTaskReqClearFpOptions_Post_Underflow_Check(
    ctx,
    ctx->Map.entry.Post_Underflow
  );
  RtemsTaskReqClearFpOptions_Post_PrevUnderflow_Check(
    ctx,
    ctx->Map.entry.Post_PrevUnderflow
  );
}

/**
 * @fn void T_case_body_RtemsTaskReqClearFpOptions( void )
 */
T_TEST_CASE_FIXTURE(
  RtemsTaskReqClearFpOptions,
  &RtemsTaskReqClearFpOptions_Fixture
)
{
  RtemsTaskReqClearFpOptions_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pcs[ 0 ] = RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_Yes;
    ctx->Map.pcs[ 0 ] < RtemsTaskReqClearFpOptions_Pre_CurrentDivByZero_NA;
    ++ctx->Map.pcs[ 0 ]
  ) {
    for (
      ctx->Map.pcs[ 1 ] = RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_Yes;
      ctx->Map.pcs[ 1 ] < RtemsTaskReqClearFpOptions_Pre_ClearDivByZero_NA;
      ++ctx->Map.pcs[ 1 ]
    ) {
      for (
        ctx->Map.pcs[ 2 ] = RtemsTaskReqClearFpOptions_Pre_CurrentInexact_Yes;
        ctx->Map.pcs[ 2 ] < RtemsTaskReqClearFpOptions_Pre_CurrentInexact_NA;
        ++ctx->Map.pcs[ 2 ]
      ) {
        for (
          ctx->Map.pcs[ 3 ] = RtemsTaskReqClearFpOptions_Pre_ClearInexact_Yes;
          ctx->Map.pcs[ 3 ] < RtemsTaskReqClearFpOptions_Pre_ClearInexact_NA;
          ++ctx->Map.pcs[ 3 ]
        ) {
          for (
            ctx->Map.pcs[ 4 ] =
              RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_Yes;
            ctx->Map.pcs[ 4 ] <
            RtemsTaskReqClearFpOptions_Pre_CurrentInvalid_NA;
            ++ctx->Map.pcs[ 4 ]
          ) {
            for (
              ctx->Map.pcs[ 5 ] =
                RtemsTaskReqClearFpOptions_Pre_ClearInvalid_Yes;
              ctx->Map.pcs[ 5 ] <
              RtemsTaskReqClearFpOptions_Pre_ClearInvalid_NA;
              ++ctx->Map.pcs[ 5 ]
            ) {
              for (
                ctx->Map.pcs[ 6 ] =
                  RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_Yes;
                ctx->Map.pcs[ 6 ] <
                RtemsTaskReqClearFpOptions_Pre_CurrentOverflow_NA;
                ++ctx->Map.pcs[ 6 ]
              ) {
                for (
                  ctx->Map.pcs[ 7 ] =
                    RtemsTaskReqClearFpOptions_Pre_ClearOverflow_Yes;
                  ctx->Map.pcs[ 7 ] <
                  RtemsTaskReqClearFpOptions_Pre_ClearOverflow_NA;
                  ++ctx->Map.pcs[ 7 ]
                ) {
                  for (
                    ctx->Map.pcs[ 8 ] =
                      RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_Yes;
                    ctx->Map.pcs[ 8 ] <
                    RtemsTaskReqClearFpOptions_Pre_CurrentUnderflow_NA;
                    ++ctx->Map.pcs[ 8 ]
                  ) {
                    for (
                      ctx->Map.pcs[ 9 ] =
                        RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_Yes;
                      ctx->Map.pcs[ 9 ] <
                      RtemsTaskReqClearFpOptions_Pre_ClearUnderflow_NA;
                      ++ctx->Map.pcs[ 9 ]
                    ) {
                      ctx->Map.entry = RtemsTaskReqClearFpOptions_PopEntry(
                        ctx
                      );
                      RtemsTaskReqClearFpOptions_Prepare( ctx );
                      RtemsTaskReqClearFpOptions_TestVariant( ctx );
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  }
}

/** @} */
