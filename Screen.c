#include "screen.h"
#include "util.h" // For strlen

/* The global color attribute, initialized to light grey on black. */
uint8_t g_vga_color = 0x07; // (VGA_COLOR_LIGHT_GREY | (VGA_COLOR_BLACK << 4))

/**
 * @brief Constructs a 16-bit VGA character entry.
 */
static inline uint16_t vga_entry(unsigned char uc, uint8_t color) {
    return (uint16_t)uc | ((uint16_t)color << 8);
}

/**
 * @brief Clears the entire VGA text buffer using the current global color.
 */
void clear_screen(void) {
    const uint16_t blank_entry = vga_entry(' ', g_vga_color);

    for (size_t y = 0; y < VGA_HEIGHT; y++) {
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            const size_t index = y * VGA_WIDTH + x;
            VGA_ADDRESS[index] = blank_entry;
        }
    }
}

/**
 * @brief Prints a single character at a specific (x, y) coordinate.
 */
void print_char_at(int x, int y, char c) {
    if (x >= 0 && x < VGA_WIDTH && y >= 0 && y < VGA_HEIGHT) {
        const size_t index = y * VGA_WIDTH + x;
        VGA_ADDRESS[index] = vga_entry(c, g_vga_color);
    }
}

/**
 * @brief Prints a string at a specific (x, y) coordinate.
 */
void print_at(int x, int y, const char* str) {
    size_t i = 0;
    while (str[i] != '\0') {
        if (x < VGA_WIDTH) {
            print_char_at(x, y, str[i]);
            x++;
        }
        i++;
    }
}

/**
 * @brief Prints a string centered on a specific row.
 */
void print_center(const char* str, int row) {
    size_t len = strlen(str);
    int x = (VGA_WIDTH - (int)len) / 2;
    if (x < 0) x = 0;
    print_at(x, row, str);
}

/**
 * @brief Draws a horizontal line across the entire row using character 0xC4.
 */
void draw_line(int row) {
    for (int x = 0; x < VGA_WIDTH; x++) {
        // Use the horizontal line character (0xC4)
        print_char_at(x, row, (char)0xC4);
    }
}

/**
 * @brief Draws a simple box using border characters.
 */
void draw_box(int x, int y, int w, int h) {
    if (w < 2 || h < 2) return;

    // Corner characters (Box Drawing Unicode equivalent)
    const char c_tl = (char)0xDA; // Top-Left
    const char c_tr = (char)0xBF; // Top-Right
    const char c_bl = (char)0xC0; // Bottom-Left
    const char c_br = (char)0xD9; // Bottom-Right
    const char c_horiz = (char)0xC4; // Horizontal
    const char c_vert = (char)0xB3; // Vertical

    // Draw corners
    print_char_at(x, y, c_tl);
    print_char_at(x + w - 1, y, c_tr);
    print_char_at(x, y + h - 1, c_bl);
    print_char_at(x + w - 1, y + h - 1, c_br);

    // Draw top and bottom sides
    for (int i = 1; i < w - 1; i++) {
        print_char_at(x + i, y, c_horiz);
        print_char_at(x + i, y + h - 1, c_horiz);
    }

    // Draw left and right sides
    for (int j = 1; j < h - 1; j++) {
        print_char_at(x, y + j, c_vert);
        print_char_at(x + w - 1, y + j, c_vert);
    }
}

/**
 * @brief Sets the modern theme colors: Pastel Green/Cyan/Magenta on Black.
 */
void set_theme_modern(void) {
    // Default text color: Pastel Green on Black
    g_vga_color = vga_entry_color(VGA_COLOR_PASTEL_GREEN, VGA_COLOR_BLACK);
}

/**
 * @brief Draws the main CloverOS boot UI with modern styling.
 */
void render_boot_ui(void) {
    const int start_row = 10;
    const int status_row = start_row + 2;
    const int info_row = status_row + 2;

    // Set theme and clear the screen
    set_theme_modern();
    clear_screen();

    // 1. Top Separator and Banner
    // Use the Dark Grey background (0x80) for the banner line for a cool effect
    set_color(vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK));
    print_center("──────────────────────────────────────────────────────────────", 1); // Row 1

    // Title: Pastel Cyan on Black
    set_color(vga_entry_color(VGA_COLOR_PASTEL_CYAN, VGA_COLOR_BLACK));
    print_center("\xAD CloverOS 0.1 \xAD", 3); // Row 3

    // Subtitle: Pastel Magenta on Black
    set_color(vga_entry_color(VGA_COLOR_PASTEL_MAGENTA, VGA_COLOR_BLACK));
    print_center("Lightweight \xAD Modern \xAD Fast \xAD Minimal", 4); // Row 4

    // Bottom Banner Separator
    set_color(vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK));
    print_center("──────────────────────────────────────────────────────────────", 6); // Row 6

    // 2. Status Box
    set_color(vga_entry_color(VGA_COLOR_PASTEL_GREEN, VGA_COLOR_BLACK));

    // Status label in Pastel Green
    print_at(10, status_row, "[ System Status   ]");
    // Status value in Pastel Cyan
    set_color(vga_entry_color(VGA_COLOR_PASTEL_CYAN, VGA_COLOR_BLACK));
    print_at(30, status_row, "Ready");

    // Info Labels (Pastel Green)
    set_color(vga_entry_color(VGA_COLOR_PASTEL_GREEN, VGA_COLOR_BLACK));
    print_at(10, status_row + 1, "[ Theme           ]");
    print_at(10, status_row + 2, "[ Display Mode    ]");
    print_at(10, status_row + 3, "[ Core Type       ]");

    // Info Values (Pastel Magenta)
    set_color(vga_entry_color(VGA_COLOR_PASTEL_MAGENTA, VGA_COLOR_BLACK));
    print_at(30, status_row + 1, "Neo-Minimal");
    print_at(30, status_row + 2, "VGA Text (80x25)");
    print_at(30, status_row + 3, "Monolithic-Microkernel");


    // 3. Bottom Line
    set_color(vga_entry_color(VGA_COLOR_LIGHT_GREY, VGA_COLOR_BLACK));
    print_center("──────────────────────────────────────────────────────────────", VGA_HEIGHT - 2); // Row 23
}