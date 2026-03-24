global start_kernel 
extern main
[bits 16]

start_kernel:
    cld
    mov si, msg_real_mode
    call print_string_16 

    cli
    lgdt [gdt_descriptor]

    mov eax, cr0
    or eax, 0x1
    mov cr0, eax

    jmp 0x08:init_32bit

[bits 32]
init_32bit:
    mov ax, 0x10
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov esp, 0x90000

    ; --- CONFIGURAR IDT EM 0x10000 (fora do binário, RAM livre) ---
    ; Isso evita inflar o kernel.bin com 2048 bytes extras,
    ; o que fazia o 'call main' pular além da área carregada do disco.
    call setup_idt
    lidt [idt_descriptor]

    ; --- LIMPAR A TELA ---
    
    mov edi, 0xB8000
    mov ecx, 80 * 25
    mov ax, 0x0F20
.clear_loop:
    mov [edi], ax
    add edi, 2
    loop .clear_loop

    ; --- IMPRIMIR MENSAGEM 32-BIT ---
    mov edi, 0xB8000
    mov esi, msg_kernel_32
    call print_string_32

    call main
    jmp $

; -------------------------------------------------------------------
; setup_idt: preenche 256 entradas na IDT em 0x10000
; Cada entrada é um Interrupt Gate de 8 bytes apontando para isr_stub
; Não ocupa espaço no binário - escreve direto na RAM
; -------------------------------------------------------------------
setup_idt:
    mov ecx, 256
    mov edi, 0x10000        ; IDT começa aqui (RAM livre, fora do kernel)
.fill_loop:
    mov eax, isr_stub
    mov word [edi],     ax  ; offset 15:0
    mov word [edi + 2], 0x08; seletor de código
    mov byte [edi + 4], 0x00; reservado
    mov byte [edi + 5], 0x8E; Present | DPL=0 | Interrupt Gate 32-bit
    shr eax, 16
    mov word [edi + 6], ax  ; offset 31:16
    add edi, 8
    dec ecx
    jnz .fill_loop
    ret

; Handler genérico: ignora interrupções/exceções silenciosamente.
; Evita Triple Fault em hardware real (NMI, SMM do chipset, etc.)
isr_stub:
    iret

; --- FUNÇÃO PRINT 32-BIT ---
print_string_32:
    mov ah, 0x0F
.loop_32:
    lodsb
    test al, al
    jz .done_32
    mov [edi], ax
    add edi, 2
    jmp .loop_32
.done_32:
    ret

; --- FUNÇÃO PRINT 16-BIT ---
print_string_16:
    mov ah, 0x0e
.loop_16:
    lodsb
    test al, al
    jz .done_16
    int 0x10
    jmp .loop_16
.done_16:
    ret

; --- GDT ---
align 16
gdt_start:
    dq 0x0
gdt_code:
    dw 0xffff, 0x0000
    db 0x00, 0x9a, 0xcf, 0x00
gdt_data:
    dw 0xffff, 0x0000
    db 0x00, 0x92, 0xcf, 0x00
gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1
    dd gdt_start

; IDT aponta para 0x10000 onde setup_idt escreveu as entradas
idt_descriptor:
    dw 256 * 8 - 1   ; limite = 2047
    dd 0x10000        ; endereço físico da IDT (RAM, não no binário)

; --- DADOS ---
msg_real_mode: db 'Trocando para 32-bit...', 13, 10, 0
msg_kernel_32: db '32-bits acessado', 0