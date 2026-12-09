default rel
section .text

global ivhs_asm_add_nasm
ivhs_asm_add_nasm:
    lea rax, [rdi + rsi]
    ret

global ivhs_asm_sub_nasm
ivhs_asm_sub_nasm:
    mov rax, rdi
    sub rax, rsi
    ret

global ivhs_asm_mul_nasm
ivhs_asm_mul_nasm:
    mov rax, rdi
    imul rax, rsi
    ret
