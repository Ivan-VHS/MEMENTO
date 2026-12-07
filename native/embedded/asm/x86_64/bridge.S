.text
.globl memento_find_byte_x86_64
.type memento_find_byte_x86_64,@function
memento_find_byte_x86_64:
    testq %rdi, %rdi
    je .Lnone_memento
    testq %rsi, %rsi
    je .Lnone_memento
    movq %rdi, %r8
    movq %rsi, %rcx
    movzbl %dl, %eax
    repne scasb
    jne .Lnone_memento
    leaq -1(%rdi), %rax
    subq %r8, %rax
    ret
.Lnone_memento:
    movq $-1, %rax
    ret
.size memento_find_byte_x86_64, .-memento_find_byte_x86_64
.section .note.GNU-stack,"",@progbits
