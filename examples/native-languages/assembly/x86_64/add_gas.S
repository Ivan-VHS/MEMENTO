.text
.globl ivhs_asm_add_gas
.type ivhs_asm_add_gas, @function
ivhs_asm_add_gas:
    leaq (%rdi, %rsi), %rax
    ret
.size ivhs_asm_add_gas, .-ivhs_asm_add_gas

.globl ivhs_asm_sub_gas
.type ivhs_asm_sub_gas, @function
ivhs_asm_sub_gas:
    movq %rdi, %rax
    subq %rsi, %rax
    ret
.size ivhs_asm_sub_gas, .-ivhs_asm_sub_gas

.globl ivhs_asm_mul_gas
.type ivhs_asm_mul_gas, @function
ivhs_asm_mul_gas:
    movq %rdi, %rax
    imulq %rsi, %rax
    ret
.size ivhs_asm_mul_gas, .-ivhs_asm_mul_gas

.section .note.GNU-stack,"",@progbits
