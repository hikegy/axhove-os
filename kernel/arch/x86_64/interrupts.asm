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
    
; --------------------------------------------------
; Hardware IRQ stubs: IRQ0 - IRQ15
; --------------------------------------------------

GLOBAL irq0_stub
GLOBAL irq1_stub
GLOBAL irq2_stub
GLOBAL irq3_stub
GLOBAL irq4_stub
GLOBAL irq5_stub
GLOBAL irq6_stub
GLOBAL irq7_stub
GLOBAL irq8_stub
GLOBAL irq9_stub
GLOBAL irq10_stub
GLOBAL irq11_stub
GLOBAL irq12_stub
GLOBAL irq13_stub
GLOBAL irq14_stub
GLOBAL irq15_stub

EXTERN irq_dispatch

irq0_stub:
    push 0
    jmp irq_common

irq1_stub:
    push 1
    jmp irq_common

irq2_stub:
    push 2
    jmp irq_common

irq3_stub:
    push 3
    jmp irq_common

irq4_stub:
    push 4
    jmp irq_common

irq5_stub:
    push 5
    jmp irq_common

irq6_stub:
    push 6
    jmp irq_common

irq7_stub:
    push 7
    jmp irq_common

irq8_stub:
    push 8
    jmp irq_common

irq9_stub:
    push 9
    jmp irq_common

irq10_stub:
    push 10
    jmp irq_common

irq11_stub:
    push 11
    jmp irq_common

irq12_stub:
    push 12
    jmp irq_common

irq13_stub:
    push 13
    jmp irq_common

irq14_stub:
    push 14
    jmp irq_common

irq15_stub:
    push 15
    jmp irq_common


irq_common:
    cld

    push rax
    push rbx
    push rcx
    push rdx
    push rsi
    push rdi
    push rbp
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15

    mov rdi, [rsp + 120]

    mov r12, rsp
    and rsp, -16
    call irq_dispatch
    mov rsp, r12

    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rbp
    pop rdi
    pop rsi
    pop rdx
    pop rcx
    pop rbx
    pop rax

    add rsp, 8
    iretq
