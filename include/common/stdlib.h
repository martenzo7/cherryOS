#ifndef STDLIB_H
#define STDLIB_H

void memcpy(void * dest, void * src, int bytes);
void bzero(void * dest, int bytes);

// Integer to ASCII. Returns a static buffer that the next call overwrites.
char * itoa(int i);

#endif
