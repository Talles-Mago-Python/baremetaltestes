#ifndef VGA_H
#define VGA_H
extern int cursor_column;
extern int cursor_row;
void clear_screen(char color);
void print(int column, int row, char* text, char color);
void println(char* text, char color);
char* inttostr(int num);
void taping(char* key);
void couterRowsColumns();
char* tohex(unsigned char value);
void defineRowColumn(int column, int row);
int getRow();
int getColumn();
void restaurar_cursor();
void aplicar_cursor();
void blink_cursor();
void hide_cursor();
#endif