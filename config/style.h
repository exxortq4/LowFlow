#pragma once

#include "../sdk/core/types.h"
#include "font.h"

namespace style {

struct Colors {
    Color bg             = Color::hex("#111114");
    Color sidebar        = Color::hex("#111114");
    Color card           = Color::hex("#17171B");
    Color surface        = Color::hex("#1C1C21");
    Color surface_hover  = Color::hex("#25252C");
    Color surface_active = Color::hex("#2E2E37");
    Color popup          = Color::hex("#1A1A20");

    Color border         = Color::hex("#26262E");
    Color border_hover   = Color::hex("#3B3B46");

    Color accent         = Color::hex("#4E525E");
    Color accent_hover   = Color::hex("#646978");
    Color knob           = Color::hex("#F2F2F5");

    Color text           = Color::hex("#F2F2F5");
    Color text_muted     = Color::hex("#84848E");
};

struct Metrics {
    float rounding        = 10.0f;
    float card_rounding   = 14.0f;
    float button_rounding = 10.0f;
    float slider_rounding = 5.0f;
    float combo_rounding  = 9.0f;
    float input_rounding  = 10.0f;
    float toggle_rounding = 12.0f;

    float border_size     = 1.0f;
    float item_height     = 36.0f;
    float input_height    = 40.0f;
    float card_padding    = 20.0f;
    float padding_x       = 14.0f;
    float padding_y       = 8.0f;
    float item_spacing    = 10.0f;
    float anim_speed      = 12.0f;
};

struct Font {
    const unsigned char* data = font::inter_regular;
    int size_bytes            = static_cast<int>(sizeof(font::inter_regular));
    float size                = 15.0f;
};

inline Colors  colors;
inline Metrics metrics;
inline Font    font;

}
