.section .text

.global isr0
.global isr13
.global isr14

.extern isr_handler

/* Divide by zero */
isr0:
    pushl $0
    pushl $0
    jmp isr_common_stub

/* General Protection Fault */
isr13:
    pushl $13
    jmp isr_common_stub

/* Page Fault */
isr14:
    pushl $14
    jmp isr_common_stub

isr_common_stub:
    pusha

    pushl %esp
    call isr_handler
    add $4, %esp

    popa

    add $8, %esp
    iret