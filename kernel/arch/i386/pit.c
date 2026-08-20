#include <stdint.h>

#include <kernel/pit.h>
#include <kernel/ports.h>

#define PIT_CHANNEL0 0x40
#define PIT_COMMAND  0x43

#define PIT_FREQUENCY 1193182

void pit_init(uint32_t frequency)
{
    uint32_t divisor = PIT_FREQUENCY / frequency;

    outb(PIT_COMMAND, 0x36);

    outb(PIT_CHANNEL0, divisor & 0xFF);
    outb(PIT_CHANNEL0, (divisor >> 8) & 0xFF);
}