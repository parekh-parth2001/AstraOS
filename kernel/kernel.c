#include <stdio.h>

#include <kernel/tty.h>
#include <kernel/gdt.h>
#include <kernel/ports.h>
#include <kernel/idt.h>

void kernel_main(void)
{
    terminal_initialize();

    printf("Initializing GDT...\n");

    gdt_init();

    printf("GDT initialized!\n");

    printf("Hello,World!\n");

    printf("Initializing IDT...\n");
    
    idt_init();

    printf("IDT initialized!\n");

    cli();
    printf("Interrupts disabled\n");

    // sti();
    // printf("Interrupts enabled\n");

    while (1)
    {
        __asm__ volatile ("nop");
    }
}