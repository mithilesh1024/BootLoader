#include "e820.h"
#include "stdio.h"

uint64_t maxMemory = 0;

void e820_print_map(void)
{
    volatile uint16_t *count_ptr = (volatile uint16_t *)E820_COUNT_ADDR;
    struct e820_entry *entries = (struct e820_entry *)E820_BUFFER_ADDR;

    uint16_t count = *count_ptr;

    printf("E820 Entry Count: %d\n", count);

    uint32_t start = (uint32_t)&kernel_start;
    uint32_t end   = (uint32_t)&kernel_end;

    printf("Kernel start: %x | Kernel end: %x\n",start,end);

    for (uint16_t i = 0; i < count; i++) {

        printf("Entry: %d | Base Address: %x | Length: %x | Type: %d | Attributes: %x\n",
                i,
                (uint32_t)entries[i].base_address, 
                (uint32_t)entries[i].length,
                entries[i].type,
                entries[i].attributes);
    }
}

uint16_t getE820EntryCount(void)
{
    volatile uint16_t *count_ptr = (volatile uint16_t *)E820_COUNT_ADDR;

    return *count_ptr;
}