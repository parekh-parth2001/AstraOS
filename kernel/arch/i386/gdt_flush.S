.section .text

.global gdt_flush
.type gdt_flush, @function

gdt_flush:
    # Argument: pointer to struct gdt_ptr
    movl 4(%esp), %eax

    # Load GDTR
    lgdt (%eax)

    # Reload CS using the new GDT
    ljmp $0x08, $reload_cs

reload_cs:
    # Reload all data segments
    movw $0x10, %ax

    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss

    ret

.size gdt_flush, . - gdt_flush