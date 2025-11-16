#include "util.h"
#include "screen.h"

/**
 * @brief Returns the length of a null-terminated string.
 */
size_t strlen(const char* str) {
    size_t len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}

/**
 * @brief Reverses a string in place. Helper for itoa().
 */
static void reverse(char str[], int length) {
    int start = 0;
    int end = length - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

/**
 * @brief Converts an integer to a null-terminated string (base 10).
 */
char* itoa(int value, char* buffer) {
    int i = 0;
    int is_negative = 0;

    if (value == 0) {
        buffer[i++] = '0';
        buffer[i] = '\0';
        return buffer;
    }

    if (value < 0) {
        is_negative = 1;
        value = -value;
    }

    while (value != 0) {
        int rem = value % 10;
        buffer[i++] = (char)(rem + '0');
        value /= 10;
    }

    if (is_negative) {
        buffer[i++] = '-';
    }

    buffer[i] = '\0';
    reverse(buffer, i);
    return buffer;
}

/**
 * @brief Simple delay loop.
 */
void delay(uint32_t count) {
    for (uint32_t i = 0; i < count; i++) {
        __asm__ volatile ("nop");
    }
}

/**
 * @brief Kernel panic screen with centered text.
 */
__attribute__((noreturn)) void kpanic(const char* message) {
    clear_screen();

    set_color(vga_entry_color(VGA_COLOR_LIGHT_RED, VGA_COLOR_DARK_GREY));

    const char* line = "================================================================================";
    print_at(0, 0, line);
    print_center("!!! CLOVEROS KERNEL PANIC !!!", 2);
    print_center("An unrecoverable error has occurred.", 4);

    const char* msg_prefix = "ERROR: ";

    // FIX: hitung panjang prefix + pesan
    size_t total_len = strlen(msg_prefix) + strlen(message);
    int start_x = (VGA_WIDTH - (int)total_len) / 2;

    // Cetak prefix
    print_at(start_x, 6, msg_prefix);

    // Cetak pesan
    print_at(start_x + (int)strlen(msg_prefix), 6, message);

    print_center("System Halted. Please restart.", 8);
    print_at(0, 24, line);

    __asm__ volatile ("cli");
    while (1) {
        __asm__ volatile ("hlt");
    }
}