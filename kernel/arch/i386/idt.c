#include <stdint.h>
#include <kernel/idt.h>

extern void idt_flush(uint32_t);

extern void isr0(void);
extern void isr13(void);
extern void isr14(void);

extern void irq0(void);
extern void irq1(void);

// idt with entries
static struct idt_entry idt[256];

// pointer to lidt
static struct idt_ptr idtp;


// to set IDT entry
static void idt_set_gate(uint8_t num, uint32_t base,
                         uint16_t selector, uint8_t flags)
{
    idt[num].base_low  = base & 0xFFFF;
    idt[num].base_high = (base >> 16) & 0xFFFF;

    idt[num].selector = selector;
    idt[num].always0  = 0;
    idt[num].flags    = flags;
}


// to initialize the idt
void idt_init(void)
{
    idtp.limit = sizeof(struct idt_entry) * 256 - 1;
    idtp.base  = (uint32_t)&idt;

    // Clear all entries 
    for (int i = 0; i < 256; i++)
    {
        idt_set_gate(i, 0, 0, 0);
    }

    idt_set_gate(0,  (uint32_t)isr0,  0x08, 0x8E);
    idt_set_gate(13, (uint32_t)isr13, 0x08, 0x8E);
    idt_set_gate(14, (uint32_t)isr14, 0x08, 0x8E);

    idt_set_gate(32, (uint32_t)irq0, 0x08, 0x8E);
    idt_set_gate(33, (uint32_t)irq1, 0x08, 0x8E);
    
    idt_flush((uint32_t)&idtp);
}
