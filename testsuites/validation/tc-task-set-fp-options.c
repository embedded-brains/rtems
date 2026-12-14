/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RtemsTaskReqSetFpOptions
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
 * @defgroup RtemsTaskReqSetFpOptions spec:/rtems/task/req/set-fp-options
 *
 * @ingroup TestsuitesValidationFpu
 *
 * @brief Tests the action requirement of
 *   rtems_task_set_floating_point_options().
 *
 * @{
 */

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_Yes,
  RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_No,
  RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_NA
} RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_SetDivByZero_Yes,
  RtemsTaskReqSetFpOptions_Pre_SetDivByZero_No,
  RtemsTaskReqSetFpOptions_Pre_SetDivByZero_NA
} RtemsTaskReqSetFpOptions_Pre_SetDivByZero;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_CurrentInexact_Yes,
  RtemsTaskReqSetFpOptions_Pre_CurrentInexact_No,
  RtemsTaskReqSetFpOptions_Pre_CurrentInexact_NA
} RtemsTaskReqSetFpOptions_Pre_CurrentInexact;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_SetInexact_Yes,
  RtemsTaskReqSetFpOptions_Pre_SetInexact_No,
  RtemsTaskReqSetFpOptions_Pre_SetInexact_NA
} RtemsTaskReqSetFpOptions_Pre_SetInexact;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_Yes,
  RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_No,
  RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_NA
} RtemsTaskReqSetFpOptions_Pre_CurrentInvalid;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_SetInvalid_Yes,
  RtemsTaskReqSetFpOptions_Pre_SetInvalid_No,
  RtemsTaskReqSetFpOptions_Pre_SetInvalid_NA
} RtemsTaskReqSetFpOptions_Pre_SetInvalid;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_Yes,
  RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_No,
  RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_NA
} RtemsTaskReqSetFpOptions_Pre_CurrentOverflow;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_SetOverflow_Yes,
  RtemsTaskReqSetFpOptions_Pre_SetOverflow_No,
  RtemsTaskReqSetFpOptions_Pre_SetOverflow_NA
} RtemsTaskReqSetFpOptions_Pre_SetOverflow;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_Yes,
  RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_No,
  RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_NA
} RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow;

typedef enum {
  RtemsTaskReqSetFpOptions_Pre_SetUnderflow_Yes,
  RtemsTaskReqSetFpOptions_Pre_SetUnderflow_No,
  RtemsTaskReqSetFpOptions_Pre_SetUnderflow_NA
} RtemsTaskReqSetFpOptions_Pre_SetUnderflow;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
  RtemsTaskReqSetFpOptions_Post_DivByZero_No,
  RtemsTaskReqSetFpOptions_Post_DivByZero_NA
} RtemsTaskReqSetFpOptions_Post_DivByZero;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
  RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
  RtemsTaskReqSetFpOptions_Post_PrevDivByZero_NA
} RtemsTaskReqSetFpOptions_Post_PrevDivByZero;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
  RtemsTaskReqSetFpOptions_Post_Inexact_No,
  RtemsTaskReqSetFpOptions_Post_Inexact_NA
} RtemsTaskReqSetFpOptions_Post_Inexact;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
  RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
  RtemsTaskReqSetFpOptions_Post_PrevInexact_NA
} RtemsTaskReqSetFpOptions_Post_PrevInexact;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
  RtemsTaskReqSetFpOptions_Post_Invalid_No,
  RtemsTaskReqSetFpOptions_Post_Invalid_NA
} RtemsTaskReqSetFpOptions_Post_Invalid;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
  RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
  RtemsTaskReqSetFpOptions_Post_PrevInvalid_NA
} RtemsTaskReqSetFpOptions_Post_PrevInvalid;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
  RtemsTaskReqSetFpOptions_Post_Overflow_No,
  RtemsTaskReqSetFpOptions_Post_Overflow_NA
} RtemsTaskReqSetFpOptions_Post_Overflow;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
  RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
  RtemsTaskReqSetFpOptions_Post_PrevOverflow_NA
} RtemsTaskReqSetFpOptions_Post_PrevOverflow;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
  RtemsTaskReqSetFpOptions_Post_Underflow_No,
  RtemsTaskReqSetFpOptions_Post_Underflow_NA
} RtemsTaskReqSetFpOptions_Post_Underflow;

typedef enum {
  RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes,
  RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No,
  RtemsTaskReqSetFpOptions_Post_PrevUnderflow_NA
} RtemsTaskReqSetFpOptions_Post_PrevUnderflow;

typedef struct {
  uint32_t Skip : 1;
  uint32_t Pre_CurrentDivByZero_NA : 1;
  uint32_t Pre_SetDivByZero_NA : 1;
  uint32_t Pre_CurrentInexact_NA : 1;
  uint32_t Pre_SetInexact_NA : 1;
  uint32_t Pre_CurrentInvalid_NA : 1;
  uint32_t Pre_SetInvalid_NA : 1;
  uint32_t Pre_CurrentOverflow_NA : 1;
  uint32_t Pre_SetOverflow_NA : 1;
  uint32_t Pre_CurrentUnderflow_NA : 1;
  uint32_t Pre_SetUnderflow_NA : 1;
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
} RtemsTaskReqSetFpOptions_Entry;

/**
 * @brief Test context for spec:/rtems/task/req/set-fp-options test case.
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
   *   rtems_task_set_floating_point_options().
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
    RtemsTaskReqSetFpOptions_Entry entry;

    /**
     * @brief If this member is true, then the current transition variant
     *   should be skipped.
     */
    bool skip;
  } Map;
} RtemsTaskReqSetFpOptions_Context;

static RtemsTaskReqSetFpOptions_Context RtemsTaskReqSetFpOptions_Instance;

static const char *const RtemsTaskReqSetFpOptions_PreDesc_CurrentDivByZero[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_SetDivByZero[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_CurrentInexact[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_SetInexact[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_CurrentInvalid[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_SetInvalid[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_CurrentOverflow[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_SetOverflow[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_CurrentUnderflow[] =
  { "Yes", "No", "NA" };

static const char *const RtemsTaskReqSetFpOptions_PreDesc_SetUnderflow[] =
  { "Yes", "No", "NA" };

static const char *const *const RtemsTaskReqSetFpOptions_PreDesc[] = {
  RtemsTaskReqSetFpOptions_PreDesc_CurrentDivByZero,
  RtemsTaskReqSetFpOptions_PreDesc_SetDivByZero,
  RtemsTaskReqSetFpOptions_PreDesc_CurrentInexact,
  RtemsTaskReqSetFpOptions_PreDesc_SetInexact,
  RtemsTaskReqSetFpOptions_PreDesc_CurrentInvalid,
  RtemsTaskReqSetFpOptions_PreDesc_SetInvalid,
  RtemsTaskReqSetFpOptions_PreDesc_CurrentOverflow,
  RtemsTaskReqSetFpOptions_PreDesc_SetOverflow,
  RtemsTaskReqSetFpOptions_PreDesc_CurrentUnderflow,
  RtemsTaskReqSetFpOptions_PreDesc_SetUnderflow,
  NULL
};

static void RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_Prepare(
  RtemsTaskReqSetFpOptions_Context             *ctx,
  RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option is set for
       * the current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option is cleared
       * for the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_SetDivByZero_Prepare(
  RtemsTaskReqSetFpOptions_Context         *ctx,
  RtemsTaskReqSetFpOptions_Pre_SetDivByZero state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_SetDivByZero_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetDivByZero_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option is cleared in
       * the `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetDivByZero_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_CurrentInexact_Prepare(
  RtemsTaskReqSetFpOptions_Context           *ctx,
  RtemsTaskReqSetFpOptions_Pre_CurrentInexact state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_CurrentInexact_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INEXACT option is set for the
       * current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_INEXACT;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentInexact_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INEXACT option is cleared for
       * the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_INEXACT;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentInexact_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_SetInexact_Prepare(
  RtemsTaskReqSetFpOptions_Context       *ctx,
  RtemsTaskReqSetFpOptions_Pre_SetInexact state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_SetInexact_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INEXACT option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_INEXACT;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetInexact_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INEXACT option is cleared in the
       * `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_INEXACT;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetInexact_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_Prepare(
  RtemsTaskReqSetFpOptions_Context           *ctx,
  RtemsTaskReqSetFpOptions_Pre_CurrentInvalid state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INVALID option is set for the
       * current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_INVALID;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INVALID option is cleared for
       * the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_INVALID;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_SetInvalid_Prepare(
  RtemsTaskReqSetFpOptions_Context       *ctx,
  RtemsTaskReqSetFpOptions_Pre_SetInvalid state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_SetInvalid_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INVALID option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_INVALID;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetInvalid_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_INVALID option is cleared in the
       * `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_INVALID;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetInvalid_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_Prepare(
  RtemsTaskReqSetFpOptions_Context            *ctx,
  RtemsTaskReqSetFpOptions_Pre_CurrentOverflow state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option is set for the
       * current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option is cleared for
       * the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_SetOverflow_Prepare(
  RtemsTaskReqSetFpOptions_Context        *ctx,
  RtemsTaskReqSetFpOptions_Pre_SetOverflow state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_SetOverflow_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetOverflow_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option is cleared in
       * the `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetOverflow_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_Prepare(
  RtemsTaskReqSetFpOptions_Context             *ctx,
  RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option is set for the
       * current task.
       */
      ctx->current_options |= RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option is cleared for
       * the current task.
       */
      ctx->current_options &= ~RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Pre_SetUnderflow_Prepare(
  RtemsTaskReqSetFpOptions_Context         *ctx,
  RtemsTaskReqSetFpOptions_Pre_SetUnderflow state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Pre_SetUnderflow_Yes: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option is set in the
       * `options` parameter.
       */
      ctx->options |= RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetUnderflow_No: {
      /*
       * While the RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option is cleared in
       * the `options` parameter.
       */
      ctx->options &= ~RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW;
      break;
    }

    case RtemsTaskReqSetFpOptions_Pre_SetUnderflow_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_DivByZero_Check(
  RtemsTaskReqSetFpOptions_Context       *ctx,
  RtemsTaskReqSetFpOptions_Post_DivByZero state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_DivByZero_Yes: {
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

    case RtemsTaskReqSetFpOptions_Post_DivByZero_No: {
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

    case RtemsTaskReqSetFpOptions_Post_DivByZero_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Check(
  RtemsTaskReqSetFpOptions_Context           *ctx,
  RtemsTaskReqSetFpOptions_Post_PrevDivByZero state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option shall be set in the
       * return value of rtems_task_set_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO option shall be cleared in
       * the return value of rtems_task_set_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_DIV_BY_ZERO, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevDivByZero_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_Inexact_Check(
  RtemsTaskReqSetFpOptions_Context     *ctx,
  RtemsTaskReqSetFpOptions_Post_Inexact state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_Inexact_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INEXACT option shall be set for the
       * current task.
       */
      T_ne_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_INEXACT, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_Inexact_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INEXACT option shall be cleared for
       * the current task.
       */
      T_eq_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_INEXACT, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_Inexact_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_PrevInexact_Check(
  RtemsTaskReqSetFpOptions_Context         *ctx,
  RtemsTaskReqSetFpOptions_Post_PrevInexact state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INEXACT option shall be set in the
       * return value of rtems_task_set_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_INEXACT, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevInexact_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INEXACT option shall be cleared in the
       * return value of rtems_task_set_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_INEXACT, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevInexact_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_Invalid_Check(
  RtemsTaskReqSetFpOptions_Context     *ctx,
  RtemsTaskReqSetFpOptions_Post_Invalid state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_Invalid_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INVALID option shall be set for the
       * current task.
       */
      T_ne_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_INVALID, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_Invalid_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INVALID option shall be cleared for
       * the current task.
       */
      T_eq_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_INVALID, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_Invalid_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_PrevInvalid_Check(
  RtemsTaskReqSetFpOptions_Context         *ctx,
  RtemsTaskReqSetFpOptions_Post_PrevInvalid state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INVALID option shall be set in the
       * return value of rtems_task_set_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_INVALID, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevInvalid_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_INVALID option shall be cleared in the
       * return value of rtems_task_set_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_INVALID, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevInvalid_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_Overflow_Check(
  RtemsTaskReqSetFpOptions_Context      *ctx,
  RtemsTaskReqSetFpOptions_Post_Overflow state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_Overflow_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option shall be set for the
       * current task.
       */
      T_ne_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_Overflow_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option shall be cleared for
       * the current task.
       */
      T_eq_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_Overflow_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_PrevOverflow_Check(
  RtemsTaskReqSetFpOptions_Context          *ctx,
  RtemsTaskReqSetFpOptions_Post_PrevOverflow state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option shall be set in the
       * return value of rtems_task_set_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevOverflow_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW option shall be cleared in
       * the return value of rtems_task_set_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_OVERFLOW, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevOverflow_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_Underflow_Check(
  RtemsTaskReqSetFpOptions_Context       *ctx,
  RtemsTaskReqSetFpOptions_Post_Underflow state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_Underflow_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option shall be set for the
       * current task.
       */
      T_ne_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_Underflow_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option shall be cleared for
       * the current task.
       */
      T_eq_u32( ctx->new_options & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_Underflow_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Check(
  RtemsTaskReqSetFpOptions_Context           *ctx,
  RtemsTaskReqSetFpOptions_Post_PrevUnderflow state
)
{
  switch ( state ) {
    case RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option shall be set in the
       * return value of rtems_task_set_floating_point_options().
       */
      T_ne_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No: {
      /*
       * The RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW option shall be cleared in
       * the return value of rtems_task_set_floating_point_options().
       */
      T_eq_u32( ctx->status & RTEMS_FLOATING_POINT_SIGNAL_UNDERFLOW, 0 );
      break;
    }

    case RtemsTaskReqSetFpOptions_Post_PrevUnderflow_NA:
      break;
  }
}

static void RtemsTaskReqSetFpOptions_Teardown( void )
{
  (void) rtems_task_clear_floating_point_options(
    RTEMS_FLOATING_POINT_SIGNAL_ALL
  );
}

static void RtemsTaskReqSetFpOptions_Teardown_Wrap( void *arg )
{
  RtemsTaskReqSetFpOptions_Context *ctx;

  ctx = arg;
  ctx->Map.in_action_loop = false;
  RtemsTaskReqSetFpOptions_Teardown();
}

static void RtemsTaskReqSetFpOptions_Prepare(
  RtemsTaskReqSetFpOptions_Context *ctx
)
{
  ctx->current_options = 0;
  ctx->options = 0;
}

static void RtemsTaskReqSetFpOptions_Action(
  RtemsTaskReqSetFpOptions_Context *ctx
)
{
  (void) rtems_task_clear_floating_point_options(
    RTEMS_FLOATING_POINT_SIGNAL_ALL
  );
  (void) rtems_task_set_floating_point_options( ctx->current_options );
  ctx->status = rtems_task_set_floating_point_options( ctx->options );
  ctx->new_options = rtems_task_set_floating_point_options( 0 );
}

/* clang-format off */

static const RtemsTaskReqSetFpOptions_Entry
RtemsTaskReqSetFpOptions_Entries[] = {
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_Yes,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_Yes,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_Yes,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Yes },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_Yes,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No },
  { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    RtemsTaskReqSetFpOptions_Post_DivByZero_No,
    RtemsTaskReqSetFpOptions_Post_PrevDivByZero_No,
    RtemsTaskReqSetFpOptions_Post_Inexact_No,
    RtemsTaskReqSetFpOptions_Post_PrevInexact_No,
    RtemsTaskReqSetFpOptions_Post_Invalid_No,
    RtemsTaskReqSetFpOptions_Post_PrevInvalid_No,
    RtemsTaskReqSetFpOptions_Post_Overflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevOverflow_No,
    RtemsTaskReqSetFpOptions_Post_Underflow_No,
    RtemsTaskReqSetFpOptions_Post_PrevUnderflow_No }
};

static const uint8_t
RtemsTaskReqSetFpOptions_Map[] = {
  0, 0, 1, 2, 0, 0, 1, 2, 3, 3, 11, 12, 4, 4, 13, 14, 0, 0, 1, 2, 0, 0, 1, 2,
  3, 3, 11, 12, 4, 4, 13, 14, 5, 5, 15, 16, 5, 5, 15, 16, 17, 17, 51, 52, 18,
  18, 53, 54, 6, 6, 19, 20, 6, 6, 19, 20, 21, 21, 55, 56, 22, 22, 57, 58, 0, 0,
  1, 2, 0, 0, 1, 2, 3, 3, 11, 12, 4, 4, 13, 14, 0, 0, 1, 2, 0, 0, 1, 2, 3, 3,
  11, 12, 4, 4, 13, 14, 5, 5, 15, 16, 5, 5, 15, 16, 17, 17, 51, 52, 18, 18, 53,
  54, 6, 6, 19, 20, 6, 6, 19, 20, 21, 21, 55, 56, 22, 22, 57, 58, 7, 7, 23, 24,
  7, 7, 23, 24, 25, 25, 59, 60, 26, 26, 61, 62, 7, 7, 23, 24, 7, 7, 23, 24, 25,
  25, 59, 60, 26, 26, 61, 62, 27, 27, 63, 64, 27, 27, 63, 64, 65, 65, 131, 132,
  66, 66, 133, 134, 28, 28, 67, 68, 28, 28, 67, 68, 69, 69, 135, 136, 70, 70,
  137, 138, 8, 8, 29, 30, 8, 8, 29, 30, 31, 31, 71, 72, 32, 32, 73, 74, 8, 8,
  29, 30, 8, 8, 29, 30, 31, 31, 71, 72, 32, 32, 73, 74, 33, 33, 75, 76, 33, 33,
  75, 76, 77, 77, 139, 140, 78, 78, 141, 142, 34, 34, 79, 80, 34, 34, 79, 80,
  81, 81, 143, 144, 82, 82, 145, 146, 0, 0, 1, 2, 0, 0, 1, 2, 3, 3, 11, 12, 4,
  4, 13, 14, 0, 0, 1, 2, 0, 0, 1, 2, 3, 3, 11, 12, 4, 4, 13, 14, 5, 5, 15, 16,
  5, 5, 15, 16, 17, 17, 51, 52, 18, 18, 53, 54, 6, 6, 19, 20, 6, 6, 19, 20, 21,
  21, 55, 56, 22, 22, 57, 58, 0, 0, 1, 2, 0, 0, 1, 2, 3, 3, 11, 12, 4, 4, 13,
  14, 0, 0, 1, 2, 0, 0, 1, 2, 3, 3, 11, 12, 4, 4, 13, 14, 5, 5, 15, 16, 5, 5,
  15, 16, 17, 17, 51, 52, 18, 18, 53, 54, 6, 6, 19, 20, 6, 6, 19, 20, 21, 21,
  55, 56, 22, 22, 57, 58, 7, 7, 23, 24, 7, 7, 23, 24, 25, 25, 59, 60, 26, 26,
  61, 62, 7, 7, 23, 24, 7, 7, 23, 24, 25, 25, 59, 60, 26, 26, 61, 62, 27, 27,
  63, 64, 27, 27, 63, 64, 65, 65, 131, 132, 66, 66, 133, 134, 28, 28, 67, 68,
  28, 28, 67, 68, 69, 69, 135, 136, 70, 70, 137, 138, 8, 8, 29, 30, 8, 8, 29,
  30, 31, 31, 71, 72, 32, 32, 73, 74, 8, 8, 29, 30, 8, 8, 29, 30, 31, 31, 71,
  72, 32, 32, 73, 74, 33, 33, 75, 76, 33, 33, 75, 76, 77, 77, 139, 140, 78, 78,
  141, 142, 34, 34, 79, 80, 34, 34, 79, 80, 81, 81, 143, 144, 82, 82, 145, 146,
  9, 9, 35, 36, 9, 9, 35, 36, 37, 37, 83, 84, 38, 38, 85, 86, 9, 9, 35, 36, 9,
  9, 35, 36, 37, 37, 83, 84, 38, 38, 85, 86, 39, 39, 87, 88, 39, 39, 87, 88,
  89, 89, 147, 148, 90, 90, 149, 150, 40, 40, 91, 92, 40, 40, 91, 92, 93, 93,
  151, 152, 94, 94, 153, 154, 9, 9, 35, 36, 9, 9, 35, 36, 37, 37, 83, 84, 38,
  38, 85, 86, 9, 9, 35, 36, 9, 9, 35, 36, 37, 37, 83, 84, 38, 38, 85, 86, 39,
  39, 87, 88, 39, 39, 87, 88, 89, 89, 147, 148, 90, 90, 149, 150, 40, 40, 91,
  92, 40, 40, 91, 92, 93, 93, 151, 152, 94, 94, 153, 154, 41, 41, 95, 96, 41,
  41, 95, 96, 97, 97, 155, 156, 98, 98, 157, 158, 41, 41, 95, 96, 41, 41, 95,
  96, 97, 97, 155, 156, 98, 98, 157, 158, 99, 99, 159, 160, 99, 99, 159, 160,
  161, 161, 211, 212, 162, 162, 213, 214, 100, 100, 163, 164, 100, 100, 163,
  164, 165, 165, 215, 216, 166, 166, 217, 218, 42, 42, 101, 102, 42, 42, 101,
  102, 103, 103, 167, 168, 104, 104, 169, 170, 42, 42, 101, 102, 42, 42, 101,
  102, 103, 103, 167, 168, 104, 104, 169, 170, 105, 105, 171, 172, 105, 105,
  171, 172, 173, 173, 219, 220, 174, 174, 221, 222, 106, 106, 175, 176, 106,
  106, 175, 176, 177, 177, 223, 224, 178, 178, 225, 226, 10, 10, 43, 44, 10,
  10, 43, 44, 45, 45, 107, 108, 46, 46, 109, 110, 10, 10, 43, 44, 10, 10, 43,
  44, 45, 45, 107, 108, 46, 46, 109, 110, 47, 47, 111, 112, 47, 47, 111, 112,
  113, 113, 179, 180, 114, 114, 181, 182, 48, 48, 115, 116, 48, 48, 115, 116,
  117, 117, 183, 184, 118, 118, 185, 186, 10, 10, 43, 44, 10, 10, 43, 44, 45,
  45, 107, 108, 46, 46, 109, 110, 10, 10, 43, 44, 10, 10, 43, 44, 45, 45, 107,
  108, 46, 46, 109, 110, 47, 47, 111, 112, 47, 47, 111, 112, 113, 113, 179,
  180, 114, 114, 181, 182, 48, 48, 115, 116, 48, 48, 115, 116, 117, 117, 183,
  184, 118, 118, 185, 186, 49, 49, 119, 120, 49, 49, 119, 120, 121, 121, 187,
  188, 122, 122, 189, 190, 49, 49, 119, 120, 49, 49, 119, 120, 121, 121, 187,
  188, 122, 122, 189, 190, 123, 123, 191, 192, 123, 123, 191, 192, 193, 193,
  227, 228, 194, 194, 229, 230, 124, 124, 195, 196, 124, 124, 195, 196, 197,
  197, 231, 232, 198, 198, 233, 234, 50, 50, 125, 126, 50, 50, 125, 126, 127,
  127, 199, 200, 128, 128, 201, 202, 50, 50, 125, 126, 50, 50, 125, 126, 127,
  127, 199, 200, 128, 128, 201, 202, 129, 129, 203, 204, 129, 129, 203, 204,
  205, 205, 235, 236, 206, 206, 237, 238, 130, 130, 207, 208, 130, 130, 207,
  208, 209, 209, 239, 240, 210, 210, 241, 242
};

/* clang-format on */

static size_t RtemsTaskReqSetFpOptions_Scope( void *arg, char *buf, size_t n )
{
  RtemsTaskReqSetFpOptions_Context *ctx;

  ctx = arg;

  if ( ctx->Map.in_action_loop ) {
    return T_get_scope(
      RtemsTaskReqSetFpOptions_PreDesc,
      buf,
      n,
      ctx->Map.pcs
    );
  }

  return 0;
}

static T_fixture RtemsTaskReqSetFpOptions_Fixture = {
  .setup = NULL,
  .stop = NULL,
  .teardown = RtemsTaskReqSetFpOptions_Teardown_Wrap,
  .scope = RtemsTaskReqSetFpOptions_Scope,
  .initial_context = &RtemsTaskReqSetFpOptions_Instance
};

static inline RtemsTaskReqSetFpOptions_Entry RtemsTaskReqSetFpOptions_PopEntry(
  RtemsTaskReqSetFpOptions_Context *ctx
)
{
  size_t index;

  index = ctx->Map.index;
  ctx->Map.index = index + 1;
  return RtemsTaskReqSetFpOptions_Entries
    [ RtemsTaskReqSetFpOptions_Map[ index ] ];
}

static void RtemsTaskReqSetFpOptions_TestVariant(
  RtemsTaskReqSetFpOptions_Context *ctx
)
{
  RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_Prepare(
    ctx,
    ctx->Map.pcs[ 0 ]
  );
  RtemsTaskReqSetFpOptions_Pre_SetDivByZero_Prepare( ctx, ctx->Map.pcs[ 1 ] );
  RtemsTaskReqSetFpOptions_Pre_CurrentInexact_Prepare(
    ctx,
    ctx->Map.pcs[ 2 ]
  );
  RtemsTaskReqSetFpOptions_Pre_SetInexact_Prepare( ctx, ctx->Map.pcs[ 3 ] );
  RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_Prepare(
    ctx,
    ctx->Map.pcs[ 4 ]
  );
  RtemsTaskReqSetFpOptions_Pre_SetInvalid_Prepare( ctx, ctx->Map.pcs[ 5 ] );
  RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_Prepare(
    ctx,
    ctx->Map.pcs[ 6 ]
  );
  RtemsTaskReqSetFpOptions_Pre_SetOverflow_Prepare( ctx, ctx->Map.pcs[ 7 ] );
  RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_Prepare(
    ctx,
    ctx->Map.pcs[ 8 ]
  );
  RtemsTaskReqSetFpOptions_Pre_SetUnderflow_Prepare( ctx, ctx->Map.pcs[ 9 ] );
  RtemsTaskReqSetFpOptions_Action( ctx );
  RtemsTaskReqSetFpOptions_Post_DivByZero_Check(
    ctx,
    ctx->Map.entry.Post_DivByZero
  );
  RtemsTaskReqSetFpOptions_Post_PrevDivByZero_Check(
    ctx,
    ctx->Map.entry.Post_PrevDivByZero
  );
  RtemsTaskReqSetFpOptions_Post_Inexact_Check(
    ctx,
    ctx->Map.entry.Post_Inexact
  );
  RtemsTaskReqSetFpOptions_Post_PrevInexact_Check(
    ctx,
    ctx->Map.entry.Post_PrevInexact
  );
  RtemsTaskReqSetFpOptions_Post_Invalid_Check(
    ctx,
    ctx->Map.entry.Post_Invalid
  );
  RtemsTaskReqSetFpOptions_Post_PrevInvalid_Check(
    ctx,
    ctx->Map.entry.Post_PrevInvalid
  );
  RtemsTaskReqSetFpOptions_Post_Overflow_Check(
    ctx,
    ctx->Map.entry.Post_Overflow
  );
  RtemsTaskReqSetFpOptions_Post_PrevOverflow_Check(
    ctx,
    ctx->Map.entry.Post_PrevOverflow
  );
  RtemsTaskReqSetFpOptions_Post_Underflow_Check(
    ctx,
    ctx->Map.entry.Post_Underflow
  );
  RtemsTaskReqSetFpOptions_Post_PrevUnderflow_Check(
    ctx,
    ctx->Map.entry.Post_PrevUnderflow
  );
}

/**
 * @fn void T_case_body_RtemsTaskReqSetFpOptions( void )
 */
T_TEST_CASE_FIXTURE(
  RtemsTaskReqSetFpOptions,
  &RtemsTaskReqSetFpOptions_Fixture
)
{
  RtemsTaskReqSetFpOptions_Context *ctx;

  ctx = T_fixture_context();
  ctx->Map.in_action_loop = true;
  ctx->Map.index = 0;

  for (
    ctx->Map.pcs[ 0 ] = RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_Yes;
    ctx->Map.pcs[ 0 ] < RtemsTaskReqSetFpOptions_Pre_CurrentDivByZero_NA;
    ++ctx->Map.pcs[ 0 ]
  ) {
    for (
      ctx->Map.pcs[ 1 ] = RtemsTaskReqSetFpOptions_Pre_SetDivByZero_Yes;
      ctx->Map.pcs[ 1 ] < RtemsTaskReqSetFpOptions_Pre_SetDivByZero_NA;
      ++ctx->Map.pcs[ 1 ]
    ) {
      for (
        ctx->Map.pcs[ 2 ] = RtemsTaskReqSetFpOptions_Pre_CurrentInexact_Yes;
        ctx->Map.pcs[ 2 ] < RtemsTaskReqSetFpOptions_Pre_CurrentInexact_NA;
        ++ctx->Map.pcs[ 2 ]
      ) {
        for (
          ctx->Map.pcs[ 3 ] = RtemsTaskReqSetFpOptions_Pre_SetInexact_Yes;
          ctx->Map.pcs[ 3 ] < RtemsTaskReqSetFpOptions_Pre_SetInexact_NA;
          ++ctx->Map.pcs[ 3 ]
        ) {
          for (
            ctx->Map.pcs[ 4 ] =
              RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_Yes;
            ctx->Map.pcs[ 4 ] < RtemsTaskReqSetFpOptions_Pre_CurrentInvalid_NA;
            ++ctx->Map.pcs[ 4 ]
          ) {
            for (
              ctx->Map.pcs[ 5 ] = RtemsTaskReqSetFpOptions_Pre_SetInvalid_Yes;
              ctx->Map.pcs[ 5 ] < RtemsTaskReqSetFpOptions_Pre_SetInvalid_NA;
              ++ctx->Map.pcs[ 5 ]
            ) {
              for (
                ctx->Map.pcs[ 6 ] =
                  RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_Yes;
                ctx->Map.pcs[ 6 ] <
                RtemsTaskReqSetFpOptions_Pre_CurrentOverflow_NA;
                ++ctx->Map.pcs[ 6 ]
              ) {
                for (
                  ctx->Map.pcs[ 7 ] =
                    RtemsTaskReqSetFpOptions_Pre_SetOverflow_Yes;
                  ctx->Map.pcs[ 7 ] <
                  RtemsTaskReqSetFpOptions_Pre_SetOverflow_NA;
                  ++ctx->Map.pcs[ 7 ]
                ) {
                  for (
                    ctx->Map.pcs[ 8 ] =
                      RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_Yes;
                    ctx->Map.pcs[ 8 ] <
                    RtemsTaskReqSetFpOptions_Pre_CurrentUnderflow_NA;
                    ++ctx->Map.pcs[ 8 ]
                  ) {
                    for (
                      ctx->Map.pcs[ 9 ] =
                        RtemsTaskReqSetFpOptions_Pre_SetUnderflow_Yes;
                      ctx->Map.pcs[ 9 ] <
                      RtemsTaskReqSetFpOptions_Pre_SetUnderflow_NA;
                      ++ctx->Map.pcs[ 9 ]
                    ) {
                      ctx->Map.entry = RtemsTaskReqSetFpOptions_PopEntry(
                        ctx
                      );
                      RtemsTaskReqSetFpOptions_Prepare( ctx );
                      RtemsTaskReqSetFpOptions_TestVariant( ctx );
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
