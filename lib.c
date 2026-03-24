#include "port.h"

void wait(int milliseconds)
{
    while (milliseconds > 0) {
        for (volatile int i = 0; i < 100000; i++);
        milliseconds--;
    }
}
char* percorre_string(char str[]) {
    int i = 0;
    char string;
    while (str[i] != '\0') {
        char* strtemp = &str[i];
        i++;
    }
    return 0;
}
int strings_iguais(char *s1, char *s2) {
    int i = 0;
    while (s1[i] != '\0' || s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return 0;
        }
        i++;
    }
    return 1;
}
char* progress(int percentage) {
    static char bar[22]; // Barra de progresso com 20 caracteres + delimitadores
    int filled_length = (percentage * 20) / 100; // Calcula quantos caracteres preencher
    for (int i = 0; i < 20; i++) {
        if (i < filled_length) {
            bar[i] = '#'; // Caracter preenchido
        } else {
            bar[i] = '-'; // Caracter vazio
        }
    }
    bar[20] = '\0'; // Termina a string
    return bar;
}


void pic_remap() {
    // Inicializa os dois PICs
    outb(0x20, 0x11);  // Master PIC - init
    outb(0xA0, 0x11);  // Slave PIC  - init

    // Remapeia: IRQ0-7 para 0x20-0x27, IRQ8-15 para 0x28-0x2F
    outb(0x21, 0x20);
    outb(0xA1, 0x28);

    // Configura cascata
    outb(0x21, 0x04);
    outb(0xA1, 0x02);

    outb(0x21, 0x01);
    outb(0xA1, 0x01);

    // Mascara todos os IRQs
    outb(0x21, 0xFF);
    outb(0xA1, 0xFF);
}
int colormap(char color[]) {
    if (strings_iguais(color, "preto"))          return 0x00;
    if (strings_iguais(color, "azul"))           return 0x01;
    if (strings_iguais(color, "verde"))          return 0x02;
    if (strings_iguais(color, "ciano"))          return 0x03;
    if (strings_iguais(color, "vermelho"))       return 0x04;
    if (strings_iguais(color, "magenta"))        return 0x05;
    if (strings_iguais(color, "marrom"))         return 0x06;
    if (strings_iguais(color, "cinza claro"))    return 0x07;
    if (strings_iguais(color, "cinza escuro"))   return 0x08;
    if (strings_iguais(color, "azul claro"))     return 0x09;
    if (strings_iguais(color, "verde claro"))    return 0x0A;
    if (strings_iguais(color, "ciano claro"))    return 0x0B;
    if (strings_iguais(color, "vermelho claro")) return 0x0C;
    if (strings_iguais(color, "magenta claro"))  return 0x0D;
    if (strings_iguais(color, "amarelo"))        return 0x0E;
    if (strings_iguais(color, "branco"))         return 0x0F;
}
// int keycolor(char* key) {
//     if (key[3] == '0') return colormap("preto"); // Pressionada
//     if (key[3] == '1') return colormap("azul");
//     if (key[3] == '2') return colormap("verde");
//     if (key[3] == '3') return colormap("ciano");
//     if (key[3] == '4') return colormap("vermelho");
//     if (key[3] == '5') return colormap("magenta");
//     if (key[3] == '6') return colormap("marrom");
//     if (key[3] == '7') return colormap("cinza claro");
//     if (key[3] == '8') return colormap("cinza escuro");
//     if (key[3] == '9') return colormap("azul claro");
//     if (key[3] == 'A') return colormap("verde claro");
//     if (key[3] == 'B') return colormap("ciano claro");
//     if (key[3] == 'C') return colormap("vermelho claro");
//     if (key[3] == 'D') return colormap("magenta claro");
//     if (key[3] == 'E') return colormap("amarelo");
//     if (key[3] == 'F') return colormap("branco");
//     return 0x07; // Padrão
// }