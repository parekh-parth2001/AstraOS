#include <stdio.h>
#include <stdint.h>

struct registers
{
    uint32_t edi, esi, ebp, esp, ebx, edx, ecx, eax;
    uint32_t int_no, err_code;
    uint32_t eip, cs, eflags;
};

void isr_handler(struct registers* regs)
{
    switch (regs->int_no)
    {
        case 0:
            printf("\nEXCEPTION: Divide By Zero\n");
            break;

        case 13:
            printf("\nEXCEPTION: General Protection Fault\n");
            break;

        case 14:
            printf("\nEXCEPTION: Page Fault\n");
            break;

        default:
            printf("\nEXCEPTION: Unknown (%u)\n", regs->int_no);
            break;
    }

    printf("System Halted.\n");

    while (1)
    {
        __asm__ volatile ("cli; hlt");
    }
}