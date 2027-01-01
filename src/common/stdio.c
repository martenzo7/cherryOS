#include <kernel/uart.h>
#include <common/stdio.h>
#include <common/stdlib.h>
#include <stdint.h>

char getc(void) {
    return uart_getc();
}

void putc(char c) {
    uart_putc(c);
}

void puts(const char * str) {
    int i;
    for (i = 0; str[i] != '\0'; i ++)
        putc(str[i]);
}

void puthex(uint64_t n){
  for (int shift=60; shift>=0;shift-=4) {
    int digit = ;
    putc()
  }
}



void gets(char * buf, int buflen) {
    int i;
    char c;
    // Leave a spot for null char in buffer
    for (i = 0; (c = getc()) != '\r' && buflen > 1; i++, buflen--) {
        putc(c);
        buf[i] = c;
    }

    putc('\n');
    buf[i] = '\0';
}
