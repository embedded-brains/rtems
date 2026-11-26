/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSBSPsX8664AMD64
 *
 * @brief RAM regions which the boot loader reports.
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

#include <stdbool.h>

/* Memory types of the UEFI specification */
#define EFI_LOADER_CODE 1
#define EFI_LOADER_DATA 2
#define EFI_BOOT_SERVICES_CODE 3
#define EFI_BOOT_SERVICES_DATA 4
#define EFI_CONVENTIONAL_MEMORY 7
#define EFI_PAGE_SIZE 4096

typedef struct {
  uint32_t type;
  uint32_t pad;
  uint64_t physical_start;
  uint64_t virtual_start;
  uint64_t number_of_pages;
  uint64_t attribute;
} efi_memory_descriptor;

amd64_ram_region amd64_boot_ram[ AMD64_BOOT_RAM_REGION_MAX ];

size_t amd64_boot_ram_count;

void amd64_boot_add_ram( uint64_t begin, uint64_t end )
{
  amd64_ram_region *region;

  if ( begin >= end ) {
    return;
  }

  if ( amd64_boot_ram_count > 0 ) {
    region = &amd64_boot_ram[ amd64_boot_ram_count - 1 ];

    if ( region->end == begin ) {
      region->end = end;
      return;
    }
  }

  if ( amd64_boot_ram_count >= AMD64_BOOT_RAM_REGION_MAX ) {
    return;
  }

  region = &amd64_boot_ram[ amd64_boot_ram_count ];
  region->begin = begin;
  region->end = end;
  ++amd64_boot_ram_count;
}

/*
 * The start code copies the boot information before the heap exists.  The
 * memory of the loader and of the boot services is free RAM afterwards.
 */
static bool efi_is_ram( uint32_t type )
{
  switch ( type ) {
    case EFI_LOADER_CODE:
    case EFI_LOADER_DATA:
    case EFI_BOOT_SERVICES_CODE:
    case EFI_BOOT_SERVICES_DATA:
    case EFI_CONVENTIONAL_MEMORY:
      return true;
    default:
      return false;
  }
}

void amd64_boot_add_efi_memory_map(
  const void *map,
  size_t      map_size,
  size_t      descriptor_size
)
{
  const char *current;
  const char *end;

  if ( descriptor_size < sizeof( efi_memory_descriptor ) ) {
    return;
  }

  current = map;
  end = current + map_size;

  while ( current + descriptor_size <= end ) {
    const efi_memory_descriptor *desc;

    desc = (const efi_memory_descriptor *) current;

    if ( efi_is_ram( desc->type ) ) {
      amd64_boot_add_ram(
        desc->physical_start,
        desc->physical_start + desc->number_of_pages * EFI_PAGE_SIZE
      );
    }

    current += descriptor_size;
  }
}
