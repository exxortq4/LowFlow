#pragma once

namespace style {

struct Color {
    const char* hex_str = nullptr;
    int r = -1;
    int g = -1;
    int b = -1;
    int a = 255;

    static Color hex(const char* value, int alpha = 255) {
        return { value, -1, -1, -1, alpha };
    }

    static Color rgb(int red, int green, int blue, int alpha = 255) {
        return { nullptr, red, green, blue, alpha };
    }
};

} // namespace style
