BITS 32

section .multiboot
align 8

mb_header:
    dd 0xE85250D6
    dd 0
    dd mb_end - mb_header
    dd -(0xE85250D6 + (mb_end - mb_header))

    dw 0
    dw 0
    dd 8

mb_end:


section .text

global _start
extern kernel_main


_start:
    cli

    mov esp, stack_top

    ; Checkpoint: 32-bit entry reached
    mov edi,0xb8000
    mov byte [edi],'B'
    mov byte [edi+2],'O'
    mov byte [edi+4],'O'


    call check_long_mode


    call setup_page_tables


    ; Enable PAE
    mov eax,cr4
    or eax,1 << 5
    mov cr4,eax


    ; Load PML4
    mov eax,pml4_table
    mov cr3,eax


    ; Enable long mode
    mov ecx,0xC0000080
    rdmsr

    or eax,1 << 8
    wrmsr


    ; Enable paging
    mov eax,cr0
    or eax,1 << 31
    mov cr0,eax


    lgdt [gdt64_pointer]

    jmp 0x08:long_mode_start



[BITS 64]

long_mode_start:

    mov ax,0x10
    mov ds,ax
    mov ss,ax
    mov es,ax
    mov fs,ax
    mov gs,ax


    mov rsp,stack_top


    ; Checkpoint: long mode reached
    mov rdi,0xb8000+160
    mov byte [rdi],'L'
    mov byte [rdi+2],'M'


    call kernel_main


.hang:
    cli
    hlt
    jmp .hang



[BITS 32]

setup_page_tables:

    ; PML4[0] -> PDPT
    mov eax, pdpt_table
    or eax, 0x3
    mov [pml4_table], eax

    ; PDPT[0] -> Page Directory
    mov eax, pd_table
    or eax, 0x3
    mov [pdpt_table], eax

    ; Identity map first 16 MiB using 2 MiB pages

    mov eax, 0x83
    mov [pd_table + 0], eax

    mov eax, 0x200083
    mov [pd_table + 8], eax

    mov eax, 0x400083
    mov [pd_table + 16], eax

    mov eax, 0x600083
    mov [pd_table + 24], eax

    mov eax, 0x800083
    mov [pd_table + 32], eax

    mov eax, 0xA00083
    mov [pd_table + 40], eax

    mov eax, 0xC00083
    mov [pd_table + 48], eax

    mov eax, 0xE00083
    mov [pd_table + 56], eax

    ret



check_long_mode:

    mov eax,0x80000000
    cpuid

    cmp eax,0x80000001
    jb no_long_mode


    mov eax,0x80000001
    cpuid

    test edx,(1<<29)
    jz no_long_mode


    ret



no_long_mode:

    cli
    hlt
    jmp $



[BITS 64]

align 8

gdt64:

dq 0x0000000000000000

; code
dq 0x00AF9A000000FFFF

; data
dq 0x00CF92000000FFFF


gdt64_end:


gdt64_pointer:

dw gdt64_end-gdt64-1
dq gdt64



align 4096

pml4_table:
times 512 dq 0


align 4096

pdpt_table:
times 512 dq 0


align 4096

pd_table:
times 512 dq 0



align 16

stack_bottom:

times 16384 db 0

stack_top:

