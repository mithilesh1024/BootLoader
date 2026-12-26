#ifndef E820_H
#define E820_H

#include <stdint.h>

#define E820_BUFFER_ADDR 0x500
#define E820_COUNT_ADDR  0x800

extern uint8_t kernel_start;
extern uint8_t kernel_end;

struct e820_entry {
    uint64_t base_address;
    uint64_t length;
    uint32_t type;
    uint32_t attributes;
} __attribute__((packed));

#define E820_ENTRIES ((struct e820_entry *)E820_BUFFER_ADDR)

void e820_print_map(void);
uint16_t getE820EntryCount(void);

#endif