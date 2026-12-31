#include <stddef.h>
#include <stdint.h>
#include <kernel/uart.h>
#include <common/stdlib.h>

// Memory-Mapped I/O output
void mmio_write(uintptr_t reg, uint32_t data)
{
    *(volatile uint32_t*)reg = data;
}

// Memory-Mapped I/O input
uint32_t mmio_read(uintptr_t reg)
{
    return *(volatile uint32_t*)reg;
}

void uart_init()
{
    uart_control_t control;
    // Disable UART0.
    bzero(&control, 4);
    mmio_write(UART0_CR, control.as_int);

    // Connect GPIO pins 14 && 15 to UART0 (function ALT0 = 0b100).
    uint32_t reg = mmio_read(GPFSEL1);
    reg &= ~((7 << 12) | (7 << 15));
    reg |= (4 << 12) | (4 << 15);
    mmio_write(GPFSEL1, reg);

    // Disable pull up/down for pins 14 && 15.
    reg = mmio_read(GPIO_PUP_PDN_CNTRL_REG0);
    reg &= ~((3u << 28) | (3u << 30));
    mmio_write(GPIO_PUP_PDN_CNTRL_REG0, reg);

    // Clear pending interrupts.
    mmio_write(UART0_ICR, 0x7FF);

    // Set integer & fractional part of baud rate.
    // Divider = UART_CLOCK/(16 * Baud)
    // Fraction part register = (Fractional part * 64) + 0.5
    // UART_CLOCK = 48000000; Baud = 115200.

    // Divider = 48000000 / (16 * 115200) = 26.0417 = ~26.
    mmio_write(UART0_IBRD, 26);
    // Fractional part register = (.0417 * 64) + 0.5 = 3.2 = ~3.
    mmio_write(UART0_FBRD, 3);

    // Enable FIFO & 8 bit data transmissio (1 stop bit, no parity).
    mmio_write(UART0_LCRH, (1 << 4) | (1 << 5) | (1 << 6));

    // Mask all interrupts.
    mmio_write(UART0_IMSC, (1 << 1) | (1 << 4) | (1 << 5) | (1 << 6) |
            (1 << 7) | (1 << 8) | (1 << 9) | (1 << 10));

    // Enable UART0, receive & transfer part of UART.
    control.uart_enabled = 1;
    control.transmit_enabled = 1;
    control.receive_enabled = 1;
    mmio_write(UART0_CR, control.as_int);
}


uart_flags_t read_flags(void) {
    uart_flags_t flags;
    flags.as_int = mmio_read(UART0_FR);
    return flags;
}

void uart_putc(unsigned char c)
{
    uart_flags_t flags;
    // Wait for UART to become ready to transmit.

    do {
        flags = read_flags();
    }
    while ( flags.transmit_queue_full );
    mmio_write(UART0_DR, c);
}

unsigned char uart_getc()
{
    // Wait for UART to have received something.
    uart_flags_t flags;
    do {
        flags = read_flags();
    }
    while ( flags.recieve_queue_empty );
    return mmio_read(UART0_DR);
}
