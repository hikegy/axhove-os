
BITS 64

SECTION .text.entry

GLOBAL kernel_entry
EXTERN kernel_main

kernel_entry:
    cli

    lea rsp, [rel stack_top]
    and rsp, -16

    call kernel_main

.halt:
    hlt
    jmp .halt

SECTION .bss

ALIGN 16
stack_bottom:
    resb 65536
stack_top:
