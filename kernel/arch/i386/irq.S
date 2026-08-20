.section .text

.global irq0
.global irq1

.extern irq_handler

irq0:
    pushl $0
    jmp irq_common_stub

irq1:
    pushl $1
    jmp irq_common_stub

irq_common_stub:
    pusha

    pushl %esp
    call irq_handler
    add $4, %esp

    popa

    add $4, %esp
    iret
    