#include "kernel/vga.h"
#include "string.h"

static unsigned short vga_width;
static unsigned short vga_height;

static unsigned short cursor_x;
static unsigned short cursor_y;

static short* vga_memory = (short*)0xB8000;

static char cursor_color = 0x0F;

#define atmempos(x,y) (x + y*vga_width)
#define VGA_COLOR(fg, bg) (fg << 4 | bg)
#define VGA_ENTRY(c, clr) (clr << 8 | c)
void kernel_vga_init(int mode)
{
    vga_width = 80;
    vga_height = 25;

    cursor_x = 0;
    cursor_y = 0;
}

static void next_line()
{
    cursor_x = 0;
    cursor_y++;
    if (cursor_y == vga_height)
    {
        cursor_y -= 1;
        
        /*
        for (int i = 0; i < (vga_height-1) * vga_width; i++) {
        }
*/
        memmove(
            vga_memory, 
            vga_memory + (vga_width * sizeof(short)), 
            vga_width * (vga_height-1)
        );
        memset(vga_memory + (vga_width * (vga_height-1)*sizeof(short)), 0, vga_width*sizeof(short));
    }
}

static void advance_cursor()
{
    cursor_x++;
    if (cursor_x >= vga_width)
    {
        next_line();
    }
}

void kernel_vga_putchar(char c)
{
    if (c == '\n')
    {
        next_line();
    } else {
        vga_memory[atmempos(cursor_x, cursor_y)] = VGA_ENTRY(c, cursor_color);
        advance_cursor();
    }
}

void kernel_vga_puts(char* str)
{
    while(*str != 0)
        kernel_vga_putchar((str++)[0]);
}

void kernel_vga_clear()
{
    memset(vga_memory, 0 | (cursor_color & 0xF0), vga_width * vga_height * sizeof(short));
}

void kernel_vga_cursor_set_color(char fg, char bg)
{
    cursor_color = VGA_COLOR(fg, bg);
}