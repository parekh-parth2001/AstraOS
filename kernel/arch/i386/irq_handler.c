#include <stdio.h>
#include <stdint.h>
#include <kernel/pic.h>
#include <kernel/ports.h>
#include <kernel/keyboard.h>
#include <kernel/tty.h>

static uint32_t timer_ticks = 0;

struct irq_registers
{
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t irq;
    uint32_t eip, cs, eflags;
};

void irq_handler(struct irq_registers *regs)
{
    switch (regs->irq)
    {
        case 0:
            timer_ticks++;
            break;

        case 1:
            // terminal_putchar('K');
            keyboard_handler();
            break;

        default:
            printf("Unknown IRQ: %u\n", regs->irq);
            break;
    }

    pic_send_eoi(regs->irq);
}