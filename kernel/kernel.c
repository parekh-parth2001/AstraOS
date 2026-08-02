#include <stdio.h>

#include <kernel/tty.h>
#include <kernel/gdt.h>

void kernel_main(void)
{
    terminal_initialize();

    printf("Initializing GDT...\n");

    gdt_init();

    printf("GDT initialized!\n");

    printf("Hello,World!\n");

    while (1)
    {
    }
}