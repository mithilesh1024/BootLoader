#ifndef PMM_H
#define PMM_H

#include <stdint.h>
#include "e820.h"
#include <stdio.h>

#define PMM_PAGE_SIZE                   4096ULL
#define PMM_MAX_MEMORY                  0x100000000ULL

#define PMM_TOTAL_PAGES                 (PMM_MAX_MEMORY / PMM_PAGE_SIZE)
#define PMM_BITMAP_SIZE                 (PMM_TOTAL_PAGES / 8)
#define PMM_MIN_ALLOCATABLE_ADDRESS     0x100000ULL

void clearBit(uint32_t byteIndex, uint8_t bitIndex);
void setBit(uint32_t byteIndex, uint8_t bitIndex);
uint8_t testBit(uint32_t byteIndex, uint8_t bitIndex);

void pmm_init(void);
void pmm_debug(void);
uint32_t pmm_alloc_page(void);
int pmm_free_page(uint32_t physicalAddress);
void pmm_debug_set_search_page(uint32_t page);

#endif