#include "vga.h"
#include "lib.h"
#include "keyboard.h"
#include "shell.h"
void main() {
    pic_remap();
    hide_cursor();
    clear_screen(0x0D);
    print(22, 14, "Aguarde...", 0x0A);
    for (int i = 0; i <= 100; i++) {
        print(22, 15, progress(i), 0x0A);
        wait(50);
    }

    clear_screen(0x0F);
    while (1) {
        print(0, getRow(), ">", colormap("verde"));
        unsigned char scan = read_key();
        
        if (scan == 0) {
            blink_cursor();  // só pisca quando não tem tecla
            continue;
        }
        
        // Quando tem tecla, controla manualmente
        restaurar_cursor();
        
        if (scan == KEY_ENTER) {
            if (strings_iguais(buffer_command, "clear")) {
                clear_screen(0x0F);
                cursor_row = -1;
                cursor_column = 0;
            } else if(strings_iguais("help",buffer_command)){
                cursor_row++;
                println("clear - limpa a tela",colormap("azul"));
                println("version - exibe a versao do sistema",colormap("azul"));
            }
            buffer_command[0] = '\0';
            pos = 0;
            cursor_row++;
            cursor_column = 1;
        } else if (scan == KEY_BACKSPACE) {
            if (pos > 0 && cursor_column > 1) {
                pos--;
                cursor_column--;
                buffer_command[pos] = '\0';
                print(cursor_column, cursor_row, " ", 0x0F);
            }
            
        } else if (scan == KEY_LEFT) {
            if (cursor_column > 1) {
                cursor_column--;
            }
            
        } else if (scan == KEY_RIGHT) {
            if (cursor_column < pos) {  // não passa do texto
                cursor_column++;
            }
            
        } else {
            char* k = keymap(scan);
            if (k[0] != '\0') {
                buffer_command[pos] = k[0];
                pos++;
                buffer_command[pos] = '\0';
                taping(k);
            }
        }
        
        aplicar_cursor();
    }
}