#ifndef _KERNEL_IDT_H
#define _KERNEL_IDT_H

#include <stdint.h>

// One IDT entry (8 bytes) 
struct idt_entry
{
    uint16_t base_low;   // Lower 16 bits of handler address 
    uint16_t selector;   // Code segment selector in GDT 
    uint8_t  always0;    // Must be zero 
    uint8_t  flags;      // Type and attributes 
    uint16_t base_high;  // Upper 16 bits of handler address 
} __attribute__((packed));

// Pointer passed to lidt 
struct idt_ptr
{
    uint16_t limit;
    uint32_t base;
} __attribute__((packed));

// Initialize the IDT 
void idt_init(void);

#endif