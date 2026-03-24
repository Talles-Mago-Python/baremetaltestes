#ifndef KEYBOARD_H
#define KEYBOARD_H

#define KEY_ESC       0x01
#define KEY_BACKSPACE 0x0E
#define KEY_TAB       0x0F
#define KEY_ENTER     0x1C
#define KEY_CTRL      0x1D
#define KEY_SHIFT_ESQ 0x2A
#define KEY_SHIFT_DIR 0x36
#define KEY_ALT       0x38
#define KEY_CAPS      0x3A
#define KEY_F1        0x3B
#define KEY_F2        0x3C
#define KEY_F3        0x3D
#define KEY_F4        0x3E
#define KEY_F5        0x3F
#define KEY_F6        0x40
#define KEY_F7        0x41
#define KEY_F8        0x42
#define KEY_F9        0x43
#define KEY_F10       0x44
#define KEY_F11       0x57
#define KEY_F12       0x58
#define KEY_UP        0x48
#define KEY_DOWN      0x50
#define KEY_LEFT      0x4B
#define KEY_RIGHT     0x4D
static unsigned char try_read_key();
unsigned char read_key();
char* keymap(unsigned char key);
int is_shift();
int pressed_key();
void backSpace();
void keyLeft();
void keyRight();
#endif