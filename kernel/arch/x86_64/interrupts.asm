BITS 64

SECTION .text

GLOBAL isr_unhandled
GLOBAL isr_divide_by_zero

EXTERN exception_unhandled
EXTERN exception_divide_by_zero

isr_unhandled:
    cli
    cld

    and rsp, -16
    call exception_unhandled

.halt_unhandled:
    cli
    hlt
    jmp .halt_unhandled

isr_divide_by_zero:
    cli
    cld

    and rsp, -16
    call exception_divide_by_zero

.halt_divide:
    cli
    hlt
    jmp .halt_divide
