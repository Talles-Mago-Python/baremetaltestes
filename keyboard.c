#include "port.h"
#include "keyboard.h"
#include "vga.h"
int caracterCouter = 0;
static int shift_pressed = 0;
static unsigned char try_read_key() {
    unsigned char status = inb(0x64);
    if (status == 0xFF) return 0;
    if (!(status & 0x01)) return 0;

    return inb(0x60);
}
unsigned char read_key() {
    unsigned char scan = try_read_key();
    if (scan == 0) return 0;
    if (scan == 0x2A || scan == 0x36) { shift_pressed = 1; return 0; }
    if (scan == 0xAA || scan == 0xB6) { shift_pressed = 0; return 0; }
    if (scan & 0x80) return 0;

    return scan;
}
int pressed_key() {
    return try_read_key() != 0;
}
int is_shift() {
    return shift_pressed;
}
char* keymap(unsigned char key) {
    static char result[2];
    if (key == 0) {
        result[0] = '\0';
        return result;
    }

    static const char keys[] = {
        0,    // 0x00
        0,    // 0x01 - ESC
        '1', '2', '3', '4', '5', '6', '7', '8', '9', '0',
        '-', '=',
        0,    // 0x0E - BACKSPACE
        0,    // 0x0F - TAB
        'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p',
        '[', ']',
        0,    // 0x1C - ENTER
        0,    // 0x1D - CTRL
        'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l',
        ';', '\'', '`',
        0,    // 0x2A - SHIFT ESQ
        '\\',
        'z', 'x', 'c', 'v', 'b', 'n', 'm',
        ',', '.', '/',
        0,    // 0x36 - SHIFT DIR
        '*',  // 0x37 - keypad *
        0,    // 0x38 - ALT
        ' ',  // 0x39 - SPACE
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, // 0x3A-0x44 (caps, F1-F10)
        0, 0,                              // 0x45-0x46 (num/scroll lock)
        '7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.', // keypad
        0, 0, 0, 0, 0,                     // 0x54-0x58
    };

    static const char shifted[] = {
        0,
        0,
        '!', '@', '#', '$', '%', '^', '&', '*', '(', ')',
        '_', '+',
        0, 0,
        'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P',
        '{', '}',
        0, 0,
        'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L',
        ':', '"', '~',
        0,
        '|',
        'Z', 'X', 'C', 'V', 'B', 'N', 'M',
        '<', '>', '?',
        0, '*', 0, ' ',
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0,
        '7', '8', '9', '-', '4', '5', '6', '+', '1', '2', '3', '0', '.',
        0, 0, 0, 0, 0,
    };

    if (key < sizeof(keys)) {
        char c = is_shift() ? shifted[key] : keys[key];
        result[0] = (c != 0) ? c : '\0';
        result[1] = '\0';
        return result;
    }

    result[0] = '\0';
    return result;
}
void backSpace(){
    if (getColumn() > 0) {
        taping(" ");
        defineRowColumn(getColumn() - 2, getRow());
        if (getColumn() <= 0) {
            defineRowColumn(0, getRow());
        }
        taping(" ");
        defineRowColumn(getColumn() - 1, getRow());
    }
}
void keyLeft(){
        if (getColumn() > 0) {
        defineRowColumn(getColumn() - 1, getRow());
    }
}
void keyRight(){
    if (getColumn() < 79) {
        defineRowColumn(getColumn() + 1, getRow());
    }
}