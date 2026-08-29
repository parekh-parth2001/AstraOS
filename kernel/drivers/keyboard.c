#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

#include <kernel/ports.h>
#include <kernel/keyboard.h>
#include <kernel/tty.h>

#define KEYBOARD_BUFFER_SIZE 128

static char keyboard_buffer[KEYBOARD_BUFFER_SIZE];

static volatile uint32_t head = 0;
static volatile uint32_t tail = 0;
static bool shift_pressed = false;
static bool ctrl_pressed = false;
static bool alt_pressed = false;
static bool caps_lock = false;

volatile bool ctrl_c_pressed = false;
volatile bool ctrl_d_pressed = false;
volatile bool ctrl_l_pressed = false;
    
static char keyboard_map[128] = {
    [0x02] = '1',
    [0x03] = '2',
    [0x04] = '3',
    [0x05] = '4',
    [0x06] = '5',
    [0x07] = '6',
    [0x08] = '7',
    [0x09] = '8',
    [0x0A] = '9',
    [0x0B] = '0',

    [0x10] = 'q',
    [0x11] = 'w',
    [0x12] = 'e',
    [0x13] = 'r',
    [0x14] = 't',
    [0x15] = 'y',
    [0x16] = 'u',
    [0x17] = 'i',
    [0x18] = 'o',
    [0x19] = 'p',

    [0x1E] = 'a',
    [0x1F] = 's',
    [0x20] = 'd',
    [0x21] = 'f',
    [0x22] = 'g',
    [0x23] = 'h',
    [0x24] = 'j',
    [0x25] = 'k',
    [0x26] = 'l',

    [0x2C] = 'z',
    [0x2D] = 'x',
    [0x2E] = 'c',
    [0x2F] = 'v',
    [0x30] = 'b',
    [0x31] = 'n',
    [0x32] = 'm',

    [0x39] = ' '
};

static char keyboard_shift_map[128] = {
    [0x02] = '!',
    [0x03] = '@',
    [0x04] = '#',
    [0x05] = '$',
    [0x06] = '%',
    [0x07] = '^',
    [0x08] = '&',
    [0x09] = '*',
    [0x0A] = '(',
    [0x0B] = ')',

    [0x10] = 'Q',
    [0x11] = 'W',
    [0x12] = 'E',
    [0x13] = 'R',
    [0x14] = 'T',
    [0x15] = 'Y',
    [0x16] = 'U',
    [0x17] = 'I',
    [0x18] = 'O',
    [0x19] = 'P',

    [0x1E] = 'A',
    [0x1F] = 'S',
    [0x20] = 'D',
    [0x21] = 'F',
    [0x22] = 'G',
    [0x23] = 'H',
    [0x24] = 'J',
    [0x25] = 'K',
    [0x26] = 'L',

    [0x2C] = 'Z',
    [0x2D] = 'X',
    [0x2E] = 'C',
    [0x2F] = 'V',
    [0x30] = 'B',
    [0x31] = 'N',
    [0x32] = 'M',

    [0x39] = ' '
};

bool keyboard_buffer_empty(void)
{
    return head == tail;
}

void keyboard_buffer_put(char c)
{
    uint32_t next_head = (head + 1) % KEYBOARD_BUFFER_SIZE;

    if (next_head == tail)
    {
        return;
    }

    keyboard_buffer[head] = c;
    head = next_head;

}

char keyboard_buffer_get(void)
{
    char c = keyboard_buffer[tail];

    tail = (tail + 1) % KEYBOARD_BUFFER_SIZE;

    return c;
}

char keyboard_getchar(void)
{
    while (keyboard_buffer_empty())
    {
    }

    return keyboard_buffer_get();
}

void shift_check(bool released,uint8_t key){

}

void keyboard_handler(void)
{
    uint8_t scancode = inb(0x60);

    bool released = scancode & 0x80;
    uint8_t key = scancode & 0x7F;
    // shift
    if (key == 0x2A || key == 0x36){
        shift_pressed = !released;
        return;
    }
    //caps
    if(key == 0x3A && !released){
        caps_lock = !caps_lock;
        return;
    }

    // Ctrl
    if (key == 0x1D)
    {
        ctrl_pressed = !released;
        return;
    }
    //alt
    if (key == 0x38)
    {
        alt_pressed = !released;
        return;
    }   

    if (released)
        return;

    switch (key)
    {
    case 0x0E:  // Backspace
        keyboard_buffer_put('\b');
        return;

    case 0x0F:  // Tab
        keyboard_buffer_put('\t');
        return;

    case 0x1C:  // Enter
        keyboard_buffer_put('\n');
        return;
    }


    if (ctrl_pressed)
{
    switch (key)
    {
        case 0x2E:
            ctrl_c_pressed = true;
            return;

        case 0x26:
            ctrl_l_pressed = true;
            return;

        case 0x20:
            ctrl_d_pressed = true;
            return;
    }
}
    bool uppercase = shift_pressed ^ caps_lock;
    char c;
    if (uppercase){
        c = keyboard_shift_map[key];
        
    } 
    else{
        c = keyboard_map[key];
    }
   
    if (c){
        keyboard_buffer_put(c);     
    }
}