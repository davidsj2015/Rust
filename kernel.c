#include <stdint.h>

// Dirección del búfer VGA de texto (80x25). 
// En la siguiente iteración esto se reemplaza por un framebuffer VESA/GOP para ventanas.
volatile uint16_t* const VIDEO_MEMORY = (volatile uint16_t*)0xB8000;
const int VGA_WIDTH = 80;
const int VGA_HEIGHT = 25;

static int cursor_row = 0;
static int cursor_col = 0;

void clear_screen(uint8_t color) {
    uint16_t blank = ' ' | (color << 8);
    for (int i = 0; i < VGA_WIDTH * VGA_HEIGHT; i++) {
        VIDEO_MEMORY[i] = blank;
    }
    cursor_row = 0;
    cursor_col = 0;
}

void print_char(char c, uint8_t color) {
    if (c == '\n') {
        cursor_col = 0;
        cursor_row++;
        return;
    }
    const int index = cursor_row * VGA_WIDTH + cursor_col;
    VIDEO_MEMORY[index] = (uint16_t)c | (color << 8);
    cursor_col++;
    if (cursor_col >= VGA_WIDTH) {
        cursor_col = 0;
        cursor_row++;
    }
}

void print_string(const char* str, uint8_t color) {
    for (int i = 0; str[i] != '\0'; i++) {
        print_char(str[i], color);
    }
}

// Punto de entrada del núcleo
void kernel_main(void) {
    // 0x1F = Texto blanco brillante sobre fondo azul (clásico de depuración/arranque)
    clear_screen(0x1F);

    print_string("====================================================\n", 0x1F);
    print_string("  MiOS Kernel v0.1 - Nucleo propio inicializado\n", 0x1E);
    print_string("====================================================\n\n", 0x1F);

    print_string("[OK] Pila de memoria configurada (16 KB).\n", 0x1A);
    print_string("[OK] Subsistema de video basico activo.\n", 0x1A);
    print_string("[PENDIENTE] Compositor grafico (espacio de usuario / GOP).\n", 0x1F);
    print_string("[PENDIENTE] Capa de compatibilidad ABI (Wine / POSIX shim).\n", 0x1F);

    // Bucle principal del kernel
    while (1) {
        __asm__ volatile ("hlt");
    }
}
