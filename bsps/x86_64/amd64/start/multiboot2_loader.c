/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSBSPsX8664AMD64
 *
 * @brief Evaluation of the multiboot2 boot information.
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

#include <acpi/acpi.h>
#include <bootinfo.h>
#include <multiboot2.h>

#include <stddef.h>
#include <string.h>

/* The boot information starts with its total size and a reserved field */
#define MULTIBOOT2_INFO_HEADER_SIZE 8

/* Size of an ACPI 2.0 RSDP */
#define MULTIBOOT2_RSDP_SIZE 36

static uint8_t multiboot2_rsdp[ MULTIBOOT2_RSDP_SIZE ];

static void multiboot2_retrieve_memory_map(
  const struct multiboot_tag_mmap *tag
)
{
  const char *current;
  const char *end;

  if ( tag->entry_size < sizeof( struct multiboot_mmap_entry ) ) {
    return;
  }

  current = (const char *) &tag->entries[ 0 ];
  end = (const char *) tag + tag->size;

  while ( current + tag->entry_size <= end ) {
    const struct multiboot_mmap_entry *entry;

    entry = (const struct multiboot_mmap_entry *) current;

    if ( entry->type == AMD64_E820_RAM ) {
      amd64_boot_add_ram( entry->addr, entry->addr + entry->len );
    }

    current += tag->entry_size;
  }
}

/* The tag contains a copy of the RSDP and not its address */
static void multiboot2_retrieve_rsdp( const uint8_t *rsdp, size_t size )
{
  if ( size > sizeof( multiboot2_rsdp ) ) {
    size = sizeof( multiboot2_rsdp );
  }

  memcpy( multiboot2_rsdp, rsdp, size );
  acpi_rsdp_addr = (uint64_t) (uintptr_t) &multiboot2_rsdp[ 0 ];
}

void amd64_multiboot2_retrieve_boot_information( void )
{
  const char                          *current;
  const char                          *end;
  const struct multiboot_tag_mmap     *mmap;
  const struct multiboot_tag_efi_mmap *efi_mmap;
  const struct multiboot_tag_old_acpi *old_acpi;
  const struct multiboot_tag_new_acpi *new_acpi;

  if ( amd64_multiboot2_info_address == 0 ) {
    return;
  }

  current = (const char *) (uintptr_t) amd64_multiboot2_info_address;
  end = current + *(const uint32_t *) current;
  current += MULTIBOOT2_INFO_HEADER_SIZE;
  mmap = NULL;
  efi_mmap = NULL;
  old_acpi = NULL;
  new_acpi = NULL;

  while ( current + sizeof( struct multiboot_tag ) <= end ) {
    const struct multiboot_tag *tag;

    tag = (const struct multiboot_tag *) current;

    if (
      tag->type == MULTIBOOT_TAG_TYPE_END ||
      tag->size < sizeof( *tag ) ||
      current + tag->size > end
    ) {
      break;
    }

    switch ( tag->type ) {
      case MULTIBOOT_TAG_TYPE_MMAP:
        mmap = (const struct multiboot_tag_mmap *) tag;
        break;
      case MULTIBOOT_TAG_TYPE_EFI_MMAP:
        efi_mmap = (const struct multiboot_tag_efi_mmap *) tag;
        break;
      case MULTIBOOT_TAG_TYPE_ACPI_OLD:
        old_acpi = (const struct multiboot_tag_old_acpi *) tag;
        break;
      case MULTIBOOT_TAG_TYPE_ACPI_NEW:
        new_acpi = (const struct multiboot_tag_new_acpi *) tag;
        break;
      default:
        break;
    }

    current += ( tag->size + MULTIBOOT_TAG_ALIGN - 1 ) &
      ~( (uint32_t) MULTIBOOT_TAG_ALIGN - 1 );
  }

  /* The EFI memory map distinguishes the memory of the boot services */
  if ( efi_mmap != NULL ) {
    amd64_boot_add_efi_memory_map(
      &efi_mmap->efi_mmap[ 0 ],
      efi_mmap->size - offsetof( struct multiboot_tag_efi_mmap, efi_mmap ),
      efi_mmap->descr_size
    );
  } else if ( mmap != NULL ) {
    multiboot2_retrieve_memory_map( mmap );
  }

  if ( new_acpi != NULL ) {
    multiboot2_retrieve_rsdp(
      &new_acpi->rsdp[ 0 ],
      new_acpi->size - offsetof( struct multiboot_tag_new_acpi, rsdp )
    );
  } else if ( old_acpi != NULL ) {
    multiboot2_retrieve_rsdp(
      &old_acpi->rsdp[ 0 ],
      old_acpi->size - offsetof( struct multiboot_tag_old_acpi, rsdp )
    );
  }
}
