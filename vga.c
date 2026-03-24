#include "vga.h"
#include "port.h"
char* video = (char*) 0xB8000;
char buffer[12];
int cursor_column = 1;
int cursor_row = 0;
void hide_cursor() {
    outb(0x3D4, 0x0A);
    outb(0x3D5, 0x20);
}
void print(int column, int row, char* text, char color) {
    int offset = (row * 80 + column) * 2;
    int i = 0;
    while (text[i] != 0) {
        video[offset]     = text[i];
        video[offset + 1] = color;
        offset += 2;
        i++;
    }
}
void println(char* text, char color) {
    print(0, cursor_row, text, color);
    cursor_row++;
}
char* inttostr(int num){
    int i = 0;
    if (num == 0) {
        buffer[i++] = '0';
    } else {
        while (num > 0) {
            buffer[i++] = (num % 10) + '0'; // Converte o dígito para caractere
            num /= 10;
        }
    }
    buffer[i] = '\0'; // Termina a string
    // Inverte a string para obter a representação correta
    for (int j = 0; j < i / 2; j++) {
        char temp = buffer[j];
        buffer[j] = buffer[i - j - 1];
        buffer[i - j - 1] = temp;
    }
    return buffer;
}
void clear_screen(char color) {
    cursor_row = 0;
    for (int i = 0; i < 80 * 25 * 2; i += 2) {
        video[i]     = ' ';
        video[i + 1] = color;
    }
}
void taping(char* key) {
    print(cursor_column, cursor_row, key, 0x0A);
    cursor_column ++;
    couterRowsColumns();
}
void couterRowsColumns(){
    if (cursor_column >= 80) {
        cursor_column = 1;
        cursor_row++;
    }
    if (cursor_row >= 25) {
        cursor_row = 0;
        clear_screen(0x0F);
    }
}
char* tohex(unsigned char value) {
    static char hex[5];
    static const char digits[] = "0123456789ABCDEF"; // ← static resolve

    hex[0] = '0';
    hex[1] = 'x';
    hex[2] = digits[(value >> 4) & 0xF];
    hex[3] = digits[value & 0xF];
    hex[4] = '\0';

    return hex;
}
void defineRowColumn(int column, int row) {
    cursor_column = column;
    cursor_row = row;
}
int getRow() {
    return cursor_row;
}
int getColumn() {
    return cursor_column;
}
// Variáveis de estado do cursor
static int cursor_visible = 0;
static char saved_char = ' ';
static char saved_color = 0x0F;
static int last_cursor_column = 1;
static int last_cursor_row = 0;

void restaurar_cursor() {
    if (cursor_visible) {
        int offset = (last_cursor_row * 80 + last_cursor_column) * 2;
        video[offset + 1] = saved_color;  // restaura a cor original
        cursor_visible = 0;
    }
}

void aplicar_cursor() {
    int offset = (cursor_row * 80 + cursor_column) * 2;
    
    // Salva o que está na posição atual
    saved_char = video[offset];
    saved_color = video[offset + 1];
    
    // Inverte as cores
    char inverted = ((saved_color & 0x02) << 4) | ((saved_color & 0x20) >> 4);
    video[offset + 1] = inverted;
    
    // Atualiza posição
    last_cursor_column = cursor_column;
    last_cursor_row = cursor_row;
    cursor_visible = 1;
}

void blink_cursor() {
    static int blink_counter = 0;
    blink_counter++;
    
    if (blink_counter >= 20000) {
        blink_counter = 0;
        
        if (cursor_visible) {
            restaurar_cursor();
        } else {
            aplicar_cursor();
        }
    }
}