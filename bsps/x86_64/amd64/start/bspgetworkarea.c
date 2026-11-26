/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSBSPsX8664AMD64
 *
 * @brief Implementation of _Memory_Get().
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

#include <bootinfo.h>
#include <bsp.h>

#include <rtems/score/memory.h>
#include <rtems/sysinit.h>

/* The kernel image splits at most one RAM region */
#define AMD64_MEMORY_AREA_MAX ( AMD64_BOOT_RAM_REGION_MAX + 1 )

/*
 * The first MiB holds the real mode memory and the trampoline page of the
 * application processors.
 */
#define AMD64_MEMORY_HEAP_BEGIN 0x100000

#define AMD64_MEMORY_HEAP_END ( (uint64_t) AMD64_MEMORY_HEAP_END_GIB << 30 )

extern char __executable_start[];
extern char WorkAreaBase[];
extern char RamEnd[];

static Memory_Area _Memory_Areas[ AMD64_MEMORY_AREA_MAX ];

static size_t amd64_memory_add_area(
  size_t   count,
  uint64_t begin,
  uint64_t end
)
{
  if ( begin >= end ) {
    return count;
  }

  _Memory_Initialize(
    &_Memory_Areas[ count ],
    (void *) (uintptr_t) begin,
    (void *) (uintptr_t) end
  );
  return count + 1;
}

static void amd64_memory_initialize( void )
{
  uint64_t image_begin;
  uint64_t image_end;
  size_t   count;
  size_t   i;

  image_begin = (uint64_t) (uintptr_t) __executable_start;
  image_end = (uint64_t) (uintptr_t) WorkAreaBase;
  count = 0;

  for ( i = 0; i < amd64_boot_ram_count; ++i ) {
    uint64_t begin;
    uint64_t end;

    begin = amd64_boot_ram[ i ].begin;
    end = amd64_boot_ram[ i ].end;

    if ( begin < AMD64_MEMORY_HEAP_BEGIN ) {
      begin = AMD64_MEMORY_HEAP_BEGIN;
    }

    if ( end > AMD64_MEMORY_HEAP_END ) {
      end = AMD64_MEMORY_HEAP_END;
    }

    if ( begin < image_end && end > image_begin ) {
      count = amd64_memory_add_area( count, begin, image_begin );
      begin = image_end;
    }

    count = amd64_memory_add_area( count, begin, end );
  }

  if ( count == 0 ) {
    _Memory_Initialize( &_Memory_Areas[ 0 ], WorkAreaBase, RamEnd );
  }
}

RTEMS_SYSINIT_ITEM(
  amd64_memory_initialize,
  RTEMS_SYSINIT_MEMORY,
  RTEMS_SYSINIT_ORDER_MIDDLE
);

static const Memory_Information _Memory_Information =
  MEMORY_INFORMATION_INITIALIZER( _Memory_Areas );

const Memory_Information *_Memory_Get( void )
{
  return &_Memory_Information;
}
