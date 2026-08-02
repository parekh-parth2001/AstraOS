#pragma once

#include <stdint.h>

struct gdt_entry {
    // for 32 bit  base address
    // 20 bit for limit
    // 4 bit for limit and 4 bit for flag
    // access byte 8 bit

    uint16_t limit_low;
    uint16_t base_low;
    uint8_t  base_middle;
    uint8_t access;
    uint8_t flags_limit;  
    uint8_t  base_high;
    
} __attribute__((packed));


struct gdt_ptr {
    // TODO
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

void gdt_init(void);