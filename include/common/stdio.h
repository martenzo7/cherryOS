#ifndef STDIO_H
#define STDIO_H

char getc(void);
void putc(char c);

void puts(const char * str);

// Reads a line into buf, including the null terminator in buflen.
void gets(char * buf, int buflen);

#endif
