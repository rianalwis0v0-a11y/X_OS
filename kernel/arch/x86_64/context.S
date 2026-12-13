.global titan_context_switch
.type titan_context_switch, @function

titan_context_switch:

    /*
        rdi = entry address
        rsi = stack address

        Switch to new stack
        Call entry
        Halt when it returns
    */

    mov %rsi, %rsp

    xor %rbp, %rbp

    call *%rdi

.hang:
    hlt
    jmp .hang
