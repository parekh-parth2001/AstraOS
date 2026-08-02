
#include "gdt.h"

static struct gdt_entry gdt[5];
static struct gdt_ptr gp;

extern void gdt_flush(uint32_t gp);

void gdt_set_gate(uint32_t num, uint32_t base, uint32_t limit, uint8_t access, uint8_t flags)
{
    // if (limit > 0xFFFFF)
    //     panic("GDT limit too large");
    // spilt base into low mid high
    gdt[num].base_low = base & 0xFFFF;
    gdt[num].base_middle = (base>>16) & 0xFF;
    gdt[num].base_high = (base >> 24) & 0xFF;

    //for limit first 16 bit the split flag and remaining 4 bit of limit
    gdt[num].limit_low = limit & 0xFFFF;
    gdt[num].flags_limit = ((limit >> 16) & 0x0F) | ((flags & 0x0F) << 4);
    gdt[num].access = access;

}

void gdt_init()
{
    // Null
    gdt_set_gate(0,0, 0x00000000,0x00,0x0);

    // Kernel Code
    gdt_set_gate(1, 0, 0xFFFFF, 0x9A, 0xC);

    // Kernel Data
    gdt_set_gate(2, 0, 0xFFFFF, 0x92, 0xC);

    // User Code
    gdt_set_gate(3, 0, 0xFFFFF, 0xFA, 0xC);

    // User Data
    gdt_set_gate(4, 0, 0xFFFFF, 0xF2, 0xC);

    // gp.limit
    gp.limit = sizeof(gdt) - 1;
  
    // gp.base
    gp.base = (uint32_t)&gdt[0];

    gdt_flush((uint32_t)&gp);
    
}
