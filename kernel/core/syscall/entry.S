global syscall_entry

extern titan_syscall_handler

section .text

syscall_entry:

    push rcx
    push r11

    call titan_syscall_handler

    pop r11
    pop rcx

    sysretq
