#include "pmm.h"

static uint8_t pmm_bitmap[PMM_BITMAP_SIZE];
static uint32_t pmm_next_search_page;

void pmm_debug_set_search_page(uint32_t page)
{
    pmm_next_search_page = page;
}

void clearBit(uint32_t byteIndex, uint8_t bitIndex) {
    pmm_bitmap[byteIndex] &= ~(1 << bitIndex);
}

void setBit(uint32_t byteIndex, uint8_t bitIndex) {
    pmm_bitmap[byteIndex] |= (1 << bitIndex);
}

uint8_t testBit(uint32_t byteIndex, uint8_t bitIndex) {
    return pmm_bitmap[byteIndex] & (1 << bitIndex);
}

void freePageRange(uint32_t startPage, uint32_t endPage)
{
    for (uint32_t page = startPage; page < endPage; page++)
    {
        uint32_t byteIndex = page / 8;
        uint8_t bitIndex = page % 8;

        clearBit(byteIndex, bitIndex);
    }
}

void pmm_init(void) {
    for (uint32_t i = 0; i < PMM_BITMAP_SIZE; i++)
    {
        pmm_bitmap[i] = 0xFF;
    }

    struct e820_entry *entries = E820_ENTRIES;
    uint16_t count = getE820EntryCount();

    for(int i=0; i<count; i++) {
        if(entries[i].type != 1) continue;
        if(!(entries[i].attributes & 1)) continue;

        uint64_t regionStart = entries[i].base_address;
        uint64_t regionEnd = entries[i].base_address + entries[i].length;
        uint64_t startPage = (regionStart + PMM_PAGE_SIZE - 1) / PMM_PAGE_SIZE;
        uint64_t endPage = regionEnd / PMM_PAGE_SIZE;
    
        uint64_t minPage = PMM_MIN_ALLOCATABLE_ADDRESS / PMM_PAGE_SIZE;

        if (startPage < minPage)
            startPage = minPage;

        if (startPage >= PMM_TOTAL_PAGES)
            continue;

        if (endPage > PMM_TOTAL_PAGES)
            endPage = PMM_TOTAL_PAGES;

        if (startPage >= endPage)
            continue;

        freePageRange((uint32_t)startPage, (uint32_t)endPage);
    }

    pmm_next_search_page = (uint32_t)(PMM_MIN_ALLOCATABLE_ADDRESS / PMM_PAGE_SIZE);

}

uint32_t pmm_alloc_page(void) {
    uint32_t firstPage = (uint32_t)(PMM_MIN_ALLOCATABLE_ADDRESS / PMM_PAGE_SIZE);
    uint32_t startPage = pmm_next_search_page;

    // If cursor reaches the end, restart from first allocatable page.
    if (startPage < firstPage || startPage >= PMM_TOTAL_PAGES)
        startPage = firstPage;

    // Pass 1: Search from startPage to the end.
    for(uint32_t page=startPage; page < PMM_TOTAL_PAGES; page++) {
        uint32_t byteIndex = page / 8;
        uint8_t bitIndex = page % 8;

        if(testBit(byteIndex, bitIndex) == 0) {
            setBit(byteIndex, bitIndex);
            pmm_next_search_page = page + 1;
            return (uint32_t)((uint64_t)page * PMM_PAGE_SIZE);
        }
    }

    // Pass 2: Wrap around and search from firstPage.
    for (uint32_t page = firstPage; page < startPage; page++)
    {
        uint32_t byteIndex = page / 8;
        uint8_t bitIndex = page % 8;

        if (testBit(byteIndex, bitIndex) == 0)
        {
            setBit(byteIndex, bitIndex);
            pmm_next_search_page = page + 1;
            return (uint32_t)((uint64_t)page * PMM_PAGE_SIZE);
        }
    }
    return 0;
}

static int pmm_is_usable_page(uint32_t page)
{
    struct e820_entry *entries = E820_ENTRIES;
    uint16_t count = getE820EntryCount();

    for (uint16_t i = 0; i < count; i++)
    {
        if (entries[i].type != 1)
            continue;

        if (!(entries[i].attributes & 1))
            continue;

        uint64_t regionStart = entries[i].base_address;
        uint64_t regionEnd = regionStart + entries[i].length;

        uint64_t startPage = (regionStart + PMM_PAGE_SIZE - 1) / PMM_PAGE_SIZE;
        uint64_t endPage = regionEnd / PMM_PAGE_SIZE;

        if (startPage < PMM_MIN_ALLOCATABLE_ADDRESS / PMM_PAGE_SIZE)
            startPage = PMM_MIN_ALLOCATABLE_ADDRESS / PMM_PAGE_SIZE;

        if (page >= startPage && page < endPage)
            return 1;
    }

    return 0;
}

int pmm_free_page(uint32_t physicalAddress)
{
    if (physicalAddress < PMM_MIN_ALLOCATABLE_ADDRESS)
        return -1;

    if (physicalAddress % PMM_PAGE_SIZE != 0)
        return -1;

    uint32_t page = physicalAddress / PMM_PAGE_SIZE;

    if (page >= PMM_TOTAL_PAGES)
        return -1;

    if (!pmm_is_usable_page(page))
        return -1;

    uint32_t byteIndex = page / 8;
    uint8_t bitIndex = page % 8;

    if (testBit(byteIndex, bitIndex) == 0)
        return -1;

    clearBit(byteIndex, bitIndex);
    if(page < pmm_next_search_page) pmm_next_search_page = page;
    return 0;
}

static void pmm_debug_page(uint32_t page)
{
    if (page >= PMM_TOTAL_PAGES) {
        printf("Page %d: OUT OF RANGE\n", (int)page);
        return;
    }

    uint32_t byteIndex = page / 8;
    uint8_t bitIndex = page % 8;

    if (testBit(byteIndex, bitIndex)) {
        printf("Page %d: RESERVED (byte=%d, bit=%d)\n",
               (int)page, (int)byteIndex, (int)bitIndex);
    } else {
        printf("Page %d: FREE (byte=%d, bit=%d)\n",
               (int)page, (int)byteIndex, (int)bitIndex);
    }
}

void pmm_debug(void)
{
    uint32_t freePages = 0;
    uint32_t reservedPages = 0;

    for (uint32_t page = 0; page < PMM_TOTAL_PAGES; page++) {
        uint32_t byteIndex = page / 8;
        uint8_t bitIndex = page % 8;

        if (testBit(byteIndex, bitIndex)) {
            reservedPages++;
        } else {
            freePages++;
        }
    }

    printf("\n========== PMM DEBUG ==========\n");

    printf("Page size       : %d bytes\n", (int)PMM_PAGE_SIZE);
    printf("Total pages     : %d\n", (int)PMM_TOTAL_PAGES);
    printf("Bitmap size     : %d bytes\n", (int)PMM_BITMAP_SIZE);

    printf("Free pages      : %d\n", (int)freePages);
    printf("Reserved pages  : %d\n", (int)reservedPages);

    printf("Total verified  : %d\n",
           (int)(freePages + reservedPages));

    printf("\n========== PAGE STATUS ==========\n");

    pmm_debug_page(0);
    pmm_debug_page(255);
    pmm_debug_page(256);
    pmm_debug_page(8159);
    pmm_debug_page(8160);
    pmm_debug_page(8191);

    printf("=================================\n");
}