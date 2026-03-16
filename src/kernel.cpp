#include "vga.hpp"

namespace vga {

Terminal::Terminal()
    : row_(0), col_(0), color_(color_entry(Color::LightGrey, Color::Black)),
      buffer_(reinterpret_cast<volatile uint16_t*>(VGA_BUFFER)) {}

void Terminal::clear() {
    for (size_t y = 0; y < VGA_HEIGHT; ++y) {
        for (size_t x = 0; x < VGA_WIDTH; ++x) {
            const size_t idx = y * VGA_WIDTH + x;
            buffer_[idx] = vga_entry(' ', color_);
        }
    }
    row_ = 0;
    col_ = 0;
}

void Terminal::set_color(Color fg, Color bg) { color_ = color_entry(fg, bg); }

void Terminal::write(const char* text) {
    for (size_t i = 0; text[i] != '\0'; ++i) {
        put_char(text[i]);
    }
}

void Terminal::writeln(const char* text) {
    write(text);
    newline();
}

void Terminal::put_char(char c) {
    if (c == '\n') {
        newline();
        return;
    }

    const size_t idx = row_ * VGA_WIDTH + col_;
    buffer_[idx] = vga_entry(c, color_);

    ++col_;
    if (col_ == VGA_WIDTH) {
        newline();
    }
}

void Terminal::newline() {
    col_ = 0;
    ++row_;

    if (row_ < VGA_HEIGHT) {
        return;
    }

    // scroll up one line
    for (size_t y = 1; y < VGA_HEIGHT; ++y) {
        for (size_t x = 0; x < VGA_WIDTH; ++x) {
            buffer_[(y - 1) * VGA_WIDTH + x] = buffer_[y * VGA_WIDTH + x];
        }
    }

    for (size_t x = 0; x < VGA_WIDTH; ++x) {
        buffer_[(VGA_HEIGHT - 1) * VGA_WIDTH + x] = vga_entry(' ', color_);
    }

    row_ = VGA_HEIGHT - 1;
}

uint8_t Terminal::color_entry(Color fg, Color bg) {
    return static_cast<uint8_t>(fg) | (static_cast<uint8_t>(bg) << 4U);
}

uint16_t Terminal::vga_entry(char c, uint8_t color) {
    return static_cast<uint16_t>(static_cast<uint8_t>(c)) |
           (static_cast<uint16_t>(color) << 8U);
}

}  // namespace vga

extern "C" void kernel_main(unsigned int multiboot_magic,
                            unsigned int multiboot_info) {
    (void)multiboot_info;

    vga::Terminal term;
    term.set_color(vga::Color::LightGreen, vga::Color::Black);
    term.clear();

    term.writeln("[OK] C++/ASM kernel started");
    term.writeln("Simple VGA terminal online");

    if (multiboot_magic == 0x2BADB002U) {
        term.set_color(vga::Color::LightCyan, vga::Color::Black);
        term.writeln("Multiboot handshake: valid");
    } else {
        term.set_color(vga::Color::LightRed, vga::Color::Black);
        term.writeln("Multiboot handshake: invalid");
    }

    term.set_color(vga::Color::White, vga::Color::Black);
    term.writeln("System halted.");

    while (true) {
        asm volatile("hlt");
    }
}
