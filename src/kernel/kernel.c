#include <stddef.h>
#include <stdint.h>
#include <kernel/uart.h>
#include <common/stdio.h>
#include <common/stdlib.h>


int get_el(void) {
    unsigned long el;
    __asm__ __volatile__("mrs %0, CurrentEL" : "=r"(el));
    return (int)((el >> 2) & 0x3);
}

void kernel_main(uint32_t r0, uint32_t r1, uint32_t atags) {
    char buf[256];
    // Declare as unused
    (void) r0;
    (void) r1;
    (void) atags;

    uart_init();
    puts("Running at EL: ");
    puts(itoa(get_el()));
    puts("\nHello, kernel World!\n");
    while (1) {
        gets(buf,256);
        puts(buf);
        putc('\n');
    }
}
