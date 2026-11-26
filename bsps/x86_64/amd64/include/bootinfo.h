/* SPDX-License-Identifier: BSD-2-Clause */

/**
 * @file
 *
 * @ingroup RTEMSBSPsX8664AMD64
 *
 * @brief Interfaces for the RAM regions which the boot loader reports, and
 *   for the multiboot2 support.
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

#ifndef LIBBSP_X86_64_AMD64_BOOTINFO_H
#define LIBBSP_X86_64_AMD64_BOOTINFO_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Maximum number of RAM regions.
 */
#define AMD64_BOOT_RAM_REGION_MAX 128

/**
 * @brief Type of RAM in the BIOS E820 memory map.
 */
#define AMD64_E820_RAM 1

/**
 * @brief Range of RAM.
 */
typedef struct {
  /**
   * @brief First address of the region.
   */
  uint64_t begin;

  /**
   * @brief Address after the last byte of the region.
   */
  uint64_t end;
} amd64_ram_region;

/**
 * @brief RAM regions which the boot loader reports.
 */
extern amd64_ram_region amd64_boot_ram[ AMD64_BOOT_RAM_REGION_MAX ];

/**
 * @brief Number of valid entries in amd64_boot_ram.
 */
extern size_t amd64_boot_ram_count;

/**
 * @brief Adds a RAM region.
 *
 * The function extends the last region, if the new region directly follows
 * it.  It ignores the region, if amd64_boot_ram is full.
 *
 * @param begin is the first address of the region.
 *
 * @param end is the address after the last byte of the region.
 */
void amd64_boot_add_ram( uint64_t begin, uint64_t end );

/**
 * @brief Adds the RAM regions of an EFI memory map.
 *
 * @param map is the address of the first descriptor.
 *
 * @param map_size is the size of the map in bytes.
 *
 * @param descriptor_size is the distance between two descriptors in bytes.
 */
void amd64_boot_add_efi_memory_map(
  const void *map,
  size_t      map_size,
  size_t      descriptor_size
);

/**
 * @brief Physical address of the multiboot2 boot information.
 *
 * The start code sets this object.  It is zero if the system was not started
 * through multiboot2.
 */
extern uint32_t amd64_multiboot2_info_address;

/**
 * @brief Evaluates the multiboot2 boot information.
 *
 * The start code calls this function before boot_card().  The function does
 * nothing if the system was not started through multiboot2.
 */
void amd64_multiboot2_retrieve_boot_information( void );

#ifdef __cplusplus
}
#endif

#endif /* LIBBSP_X86_64_AMD64_BOOTINFO_H */
