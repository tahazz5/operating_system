#pragma once

#include <stddef.h>
#include <stdint.h>

namespace vga {

constexpr uintptr_t VGA_BUFFER = 0xB8000;
constexpr size_t VGA_WIDTH = 80;
constexpr size_t VGA_HEIGHT = 25;

enum class Color : uint8_t {
    Black = 0,
    Blue = 1,
    Green = 2,
    Cyan = 3,
    Red = 4,
    Magenta = 5,
    Brown = 6,
    LightGrey = 7,
    DarkGrey = 8,
    LightBlue = 9,
    LightGreen = 10,
    LightCyan = 11,
    LightRed = 12,
    Pink = 13,
    Yellow = 14,
    White = 15,
};

class Terminal {
  public:
    Terminal();

    void clear();
    void set_color(Color fg, Color bg);
    void write(const char* text);
    void writeln(const char* text);

  private:
    size_t row_;
    size_t col_;
    uint8_t color_;
    volatile uint16_t* buffer_;

    void put_char(char c);
    void newline();
    static uint8_t color_entry(Color fg, Color bg);
    static uint16_t vga_entry(char c, uint8_t color);
};

}  // namespace vga
