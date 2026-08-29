#include <stdio.h>

#include <kernel/tty.h>
#include <kernel/gdt.h>
#include <kernel/ports.h>
#include <kernel/idt.h>
#include <kernel/pic.h>
#include <kernel/pit.h>
#include <kernel/keyboard.h>

void kernel_main(void)
{
    terminal_initialize();

    // printf("Initializing GDT...\n");

    gdt_init();

    // printf("GDT initialized!\n");

    // printf("Hello, World!\n");

    // printf("Initializing IDT...\n");

    idt_init();

    // printf("IDT initialized!\n");

    cli();
    // printf("Interrupts disabled\n");

    // printf("Remapping PIC...\n");

    pic_remap();

    // printf("PIC remapped!\n");

    pic_clear_mask(0);   // Timer
    pic_clear_mask(1);   // Keyboard

    // printf("Initializing PIT...\n");

    pit_init(100);

    // printf("Enabling interrupts...\n");

    sti();

    // printf("Interrupts enabled\n");

    while (1)
    {
        char c = keyboard_getchar();
        terminal_putchar(c);
    }
}