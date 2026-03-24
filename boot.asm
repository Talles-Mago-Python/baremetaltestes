[org 0x7c00]

start:
    mov [BOOT_DRIVE], dl
    xor ax, ax
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov sp, 0x7c00

    call clear_screen
    call draw_menu

    mov ah, 0x41
    mov bx, 0x55AA
    mov dl, [BOOT_DRIVE]
    int 0x13
    jc  .use_chs 
    cmp bx, 0xAA55
    jne .use_chs
    mov si, dap
    mov ah, 0x42
    mov dl, [BOOT_DRIVE]
    int 0x13
    jnc .success
    jmp disk_error

.use_chs:
    mov di, 5
.retry:
    mov dl, [BOOT_DRIVE]
    mov ah, 0x00           ; Reset drive
    int 0x13

    mov dl, [BOOT_DRIVE]
    xor ax, ax
    mov es, ax
    mov bx, 0x8000
    mov ah, 0x02
    mov al, 17
    mov ch, 0
    mov dh, 0
    mov cl, 2
    int 0x13
    jnc .success
    dec di
    jnz .retry
    jmp disk_error

.success:
    jc disk_error

; adiciona delays
    mov cx, 0xFFFF
    delay_loop:
    loop delay_loop
    jmp 0x0000:0x8000

disk_error:
    mov si, msg_disk_error
    call print_string
    jmp $ 
clear_screen:
    mov ax, 0x03
    int 0x10
    ret

draw_menu:
    mov si, menu_text
    call print_string
    ret

print_string:
    mov ah, 0x0e
.loop:
    lodsb
    cmp al, 0
    je .done
    int 0x10
    jmp .loop
.done:
    ret
dap:
    db 0x10        ; tamanho do pacote (16 bytes)
    db 0x00        ; reservado
    dw 32          ; número de setores a ler
    dw 0x8000      ; offset do buffer
    dw 0x0000      ; segmento do buffer
    dq 1           ; LBA de início (setor 1 base-0 = segundo setor do disco)

; --- Dados ---
menu_text:      db '--- MEU BOOTLOADER ---', 13, 10
                db '   Carregando...', 13, 10, 0
msg_disk_error: db 13, 10, 'ERRO: falha ao ler disco! Drive=', 0
BOOT_DRIVE db 0
times 510-($-$$) db 0
dw 0xAA55