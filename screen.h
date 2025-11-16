#ifndef SCREEN_H
#define SCREEN_H

#include <stdint.h>
#include <stddef.h>

/* Define VGA Text Mode constants */
#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_ADDRESS ((uint16_t*)0xB8000)

/* VGA color definitions (used for the modern theme) */
typedef enum {
    VGA_COLOR_BLACK = 0,
    VGA_COLOR_DARK_BLUE = 1,
    VGA_COLOR_DARK_GREEN = 2,
    VGA_COLOR_DARK_CYAN = 3,
    VGA_COLOR_DARK_RED = 4,
    VGA_COLOR_DARK_MAGENTA = 5,
    VGA_COLOR_BROWN = 6,
    VGA_COLOR_LIGHT_GREY = 7,
    VGA_COLOR_DARK_GREY = 8,
    VGA_COLOR_PASTEL_CYAN = 9,       // Light Blue/Pastel Cyan
    VGA_COLOR_PASTEL_GREEN = 10,     // Light Green/Pastel Green
    VGA_COLOR_LIGHT_CYAN = 11,
    VGA_COLOR_LIGHT_RED = 12,        // Used for kpanic
    VGA_COLOR_PASTEL_MAGENTA = 13,   // Light Magenta/Pastel Purple
    VGA_COLOR_YELLOW = 14,
    VGA_COLOR_WHITE = 15,
} vga_color_t;

/* Global color attribute (Black background default) */
extern uint8_t g_vga_color;

/**
 * @brief Creates a complete VGA attribute byte.
 */
static inline uint8_t vga_entry_color(vga_color_t fg, vga_color_t bg) {
    return fg | (bg << 4);
}

/**
 * @brief Sets the global color attribute used for printing.
 */
static inline void set_color(uint8_t color) {
    g_vga_color = color;
}

/* Public function declarations for screen.c */
void clear_screen(void);
void print_at(int x, int y, const char* str);
void print_center(const char* str, int row);
void draw_line(int row);
void draw_box(int x, int y, int w, int h);
void print_char_at(int x, int y, char c);

// UI Theme and Rendering
void set_theme_modern(void);
void render_boot_ui(void);

#endif // SCREEN_H