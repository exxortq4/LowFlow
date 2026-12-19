#pragma once

#include "../../config/style.h"
#include "imgui.h"

#include <algorithm>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>

namespace ui {

inline bool BeginSidebar(const char* id, float width = 260.0f);
inline void EndSidebar();

inline bool BeginMain();
inline void EndMain();

inline bool BeginRow(const char* id, std::initializer_list<float> weights);
inline void NextCol();
inline void EndRow();

inline bool BeginCard(const char* id, ImVec2 size = { -1.0f, 0.0f });
inline bool BeginCenteredCard(const char* id, float width = 420.0f);
inline void EndCard();

inline void BeginGroup();
inline void EndGroup();
inline void SameLine(float spacing = 12.0f);
inline void Space(float height = 8.0f);

inline void Text(const char* fmt, ...);
inline void MutedText(const char* fmt, ...);
inline void Title(const char* text, float scale = 1.25f, bool centered = true);
inline bool NavItem(const char* label, bool selected);

inline bool Button(const char* label, ImVec2 size = { 0.0f, 0.0f }, bool primary = false);
inline bool Toggle(const char* label, bool* value);
inline bool Checkbox(const char* label, bool* value);
inline bool SliderFloat(const char* label, float* value, float min, float max, const char* format = "%.2f", float width = 0.0f);
inline bool Combo(const char* label, int* current, const char* const items[], int count, float width = 0.0f);
inline bool InputText(const char* label, char* buf, size_t bufSize, const char* hint = "", float width = 0.0f, bool isPassword = false);
inline bool InputMultiline(const char* id, char* buf, size_t bufSize, ImVec2 size = { -1.0f, -1.0f });
inline bool SearchInput(const char* id, char* buf, size_t bufSize, const char* hint = "Search...", const char* shortcut = "Ctrl F");

inline void ProgressBar(float fraction, ImVec2 size = { -1.0f, 8.0f });
inline void ProgressRing(float fraction, const char* centerText, const char* subText = nullptr, float radius = 48.0f);
inline void BarChart(const float* values, const char* const* labels, int count, float height = 88.0f);

inline void Separator();
inline void Section(const char* title);

namespace detail {

// Scale layout dimensions to system DPI
inline float dp(float v) {
    float scale = ImGui::GetStyle().FontScaleDpi;
    return v * (scale > 0.0f ? scale : 1.0f);
}

inline ImVec4 toVec4(const style::Color& c) {
    if (c.r >= 0 && c.g >= 0 && c.b >= 0) {
        return { c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f };
    }
    if (c.hex_str) {
        const char* s = (c.hex_str[0] == '#') ? c.hex_str + 1 : c.hex_str;
        unsigned int v = static_cast<unsigned int>(std::strtoul(s, nullptr, 16));
        return {
            ((v >> 16) & 0xFF) / 255.0f,
            ((v >> 8)  & 0xFF) / 255.0f,
            (v & 0xFF)         / 255.0f,
            c.a / 255.0f
        };
    }
    return { 1.0f, 1.0f, 1.0f, 1.0f };
}

inline ImU32 toU32(const style::Color& c) {
    return ImGui::ColorConvertFloat4ToU32(toVec4(c));
}

inline ImU32 lerpColor(const style::Color& a, const style::Color& b, float t) {
    ImVec4 va = toVec4(a);
    ImVec4 vb = toVec4(b);
    return ImGui::ColorConvertFloat4ToU32({
        va.x + (vb.x - va.x) * t,
        va.y + (vb.y - va.y) * t,
        va.z + (vb.z - va.z) * t,
        va.w + (vb.w - va.w) * t
    });
}

inline float anim(ImGuiID id, float target) {
    ImGuiStorage* storage = ImGui::GetStateStorage();
    float current = storage->GetFloat(id, target);
    float speed = style::metrics.anim_speed * ImGui::GetIO().DeltaTime;
    current += (target - current) * std::clamp(speed, 0.0f, 1.0f);
    storage->SetFloat(id, current);
    return current;
}

inline void syncBase() {
    ImGuiStyle& im = ImGui::GetStyle();
    im.Colors[ImGuiCol_WindowBg]             = toVec4(style::colors.bg);
    im.Colors[ImGuiCol_Text]                 = toVec4(style::colors.text);
    im.Colors[ImGuiCol_ScrollbarBg]          = { 0.0f, 0.0f, 0.0f, 0.0f };
    im.Colors[ImGuiCol_ScrollbarGrab]        = toVec4(style::colors.border);
    im.Colors[ImGuiCol_ScrollbarGrabHovered] = toVec4(style::colors.border_hover);
    im.Colors[ImGuiCol_ScrollbarGrabActive]  = toVec4(style::colors.accent);
    im.ScrollbarSize                         = dp(6.0f);
    im.ScrollbarRounding                     = dp(6.0f);
    im.WindowPadding                         = { dp(16.0f), dp(16.0f) };
    im.ItemSpacing                           = { dp(style::metrics.item_spacing), dp(style::metrics.item_spacing) };
}

inline void pushInputStyle(float padLeft, float padY) {
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, dp(style::metrics.input_rounding));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, { padLeft, padY });
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, style::metrics.border_size);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, toVec4(style::colors.surface));
    ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, toVec4(style::colors.surface_hover));
    ImGui::PushStyleColor(ImGuiCol_FrameBgActive, toVec4(style::colors.surface_active));
    ImGui::PushStyleColor(ImGuiCol_Border, toVec4(style::colors.border));
    ImGui::PushStyleColor(ImGuiCol_Text, toVec4(style::colors.text));
    ImGui::PushStyleColor(ImGuiCol_TextDisabled, toVec4(style::colors.text_muted));
}

inline void popInputStyle() {
    ImGui::PopStyleColor(6);
    ImGui::PopStyleVar(3);
}

inline bool beginCardRaw(const char* id, ImVec2 scaledSize) {
    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, dp(style::metrics.card_rounding));
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, style::metrics.border_size);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { dp(style::metrics.card_padding), dp(style::metrics.card_padding) });
    ImGui::PushStyleColor(ImGuiCol_ChildBg, toVec4(style::colors.card));
    ImGui::PushStyleColor(ImGuiCol_Border, toVec4(style::colors.border));

    ImGuiChildFlags flags = ImGuiChildFlags_Borders;
    if (scaledSize.y <= 0.0f) {
        flags |= ImGuiChildFlags_AutoResizeY;
    }
    return ImGui::BeginChild(id, scaledSize, flags);
}

}

inline bool BeginSidebar(const char* id, float width) {
    detail::syncBase();

    ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { detail::dp(18.0f), detail::dp(18.0f) });
    ImGui::PushStyleColor(ImGuiCol_ChildBg, detail::toVec4(style::colors.sidebar));

    // Keeps window padding active on borderless child windows
    return ImGui::BeginChild(id, { detail::dp(width), -1.0f }, ImGuiChildFlags_AlwaysUseWindowPadding);
}

inline void EndSidebar() {
    ImVec2 pos  = ImGui::GetWindowPos();
    ImVec2 size = ImGui::GetWindowSize();
    ImGui::EndChild();
    ImGui::PopStyleColor(1);
    ImGui::PopStyleVar(3);

    float lineX = pos.x + size.x;
    ImGui::GetWindowDrawList()->AddLine(
        { lineX, pos.y },
        { lineX, pos.y + size.y },
        detail::toU32(style::colors.border),
        1.0f
    );
}

inline bool BeginMain() {
    detail::syncBase();
    ImGui::SameLine(0.0f, 1.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { detail::dp(24.0f), detail::dp(20.0f) });
    return ImGui::BeginChild("##MainArea", { -1.0f, -1.0f }, ImGuiChildFlags_AlwaysUseWindowPadding);
}

inline void EndMain() {
    ImGui::EndChild();
    ImGui::PopStyleVar();
}

inline bool BeginRow(const char* id, std::initializer_list<float> weights) {
    int cols = static_cast<int>(weights.size());
    if (cols <= 0) return false;

    ImGui::PushStyleVar(ImGuiStyleVar_CellPadding, { detail::dp(7.0f), 0.0f });
    if (ImGui::BeginTable(id, cols, ImGuiTableFlags_NoSavedSettings | ImGuiTableFlags_NoPadOuterX)) {
        for (float w : weights) {
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, w);
        }
        ImGui::TableNextRow();
        ImGui::TableSetColumnIndex(0);
        return true;
    }
    ImGui::PopStyleVar();
    return false;
}

inline void NextCol() { ImGui::TableNextColumn(); }
inline void EndRow()  { ImGui::EndTable(); ImGui::PopStyleVar(); }

inline bool BeginCard(const char* id, ImVec2 size) {
    detail::syncBase();
    ImVec2 scaledSize = {
        size.x > 0.0f ? detail::dp(size.x) : size.x,
        size.y > 0.0f ? detail::dp(size.y) : size.y
    };
    return detail::beginCardRaw(id, scaledSize);
}

inline bool BeginCenteredCard(const char* id, float width) {
    detail::syncBase();
    float availW = ImGui::GetContentRegionAvail().x;
    float cardW  = std::min(detail::dp(width), std::max(100.0f, availW - detail::dp(32.0f)));
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + std::max(0.0f, (availW - cardW) * 0.5f));
    return detail::beginCardRaw(id, { cardW, 0.0f });
}

inline void EndCard() {
    ImGui::EndChild();
    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(3);
}

inline void BeginGroup() { ImGui::BeginGroup(); }
inline void EndGroup()   { ImGui::EndGroup(); }
inline void SameLine(float spacing) { ImGui::SameLine(0.0f, detail::dp(spacing)); }
inline void Space(float height)     { ImGui::Dummy({ 0.0f, detail::dp(height) }); }

inline void Text(const char* fmt, ...) {
    detail::syncBase();
    va_list args;
    va_start(args, fmt);
    ImGui::TextColoredV(detail::toVec4(style::colors.text), fmt, args);
    va_end(args);
}

inline void MutedText(const char* fmt, ...) {
    detail::syncBase();
    va_list args;
    va_start(args, fmt);
    ImGui::TextColoredV(detail::toVec4(style::colors.text_muted), fmt, args);
    va_end(args);
}

inline void Title(const char* text, float scale, bool centered) {
    detail::syncBase();
    float fontSize = ImGui::GetFontSize() * scale;
    ImFont* font   = ImGui::GetFont();
    ImVec2 ts      = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, text);
    float availW   = ImGui::GetContentRegionAvail().x;

    ImGui::Dummy({ availW, ts.y });
    ImVec2 pMin = ImGui::GetItemRectMin();
    float x     = centered ? (pMin.x + std::max(0.0f, (availW - ts.x) * 0.5f)) : pMin.x;

    ImGui::GetWindowDrawList()->AddText(font, fontSize, { x, pMin.y }, detail::toU32(style::colors.text), text);
}

inline bool NavItem(const char* label, bool selected) {
    detail::syncBase();
    const float width  = ImGui::GetContentRegionAvail().x;
    const float height = detail::dp(36.0f);

    bool pressed = ImGui::InvisibleButton(label, { width, height });
    bool hovered = ImGui::IsItemHovered();

    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float tHover  = detail::anim(ImGui::GetID(label) + 1, hovered ? 1.0f : 0.0f);
    float tSelect = detail::anim(ImGui::GetID(label) + 2, selected ? 1.0f : 0.0f);
    float rnd     = detail::dp(style::metrics.rounding);

    if (tSelect > 0.01f) {
        ImVec4 bgV = detail::toVec4(style::colors.surface_hover);
        bgV.w *= tSelect;
        dl->AddRectFilled(pMin, pMax, ImGui::ColorConvertFloat4ToU32(bgV), rnd);

        ImVec4 brdV = detail::toVec4(style::colors.border_hover);
        brdV.w *= tSelect;
        dl->AddRect(pMin, pMax, ImGui::ColorConvertFloat4ToU32(brdV), rnd, 0, 1.0f);

        ImVec4 barV = detail::toVec4(style::colors.knob);
        barV.w *= 0.90f * tSelect;
        dl->AddRectFilled(
            { pMax.x - detail::dp(5.0f), pMin.y + detail::dp(8.0f) },
            { pMax.x - detail::dp(2.0f), pMax.y - detail::dp(8.0f) },
            ImGui::ColorConvertFloat4ToU32(barV),
            detail::dp(2.0f)
        );
    } else if (tHover > 0.01f) {
        ImVec4 c = detail::toVec4(style::colors.surface);
        c.w *= 0.6f * tHover;
        dl->AddRectFilled(pMin, pMax, ImGui::ColorConvertFloat4ToU32(c), rnd);
    }

    ImVec2 textSize = ImGui::CalcTextSize(label, nullptr, true);
    ImU32 textCol = detail::lerpColor(style::colors.text_muted, style::colors.text, std::max(tSelect, tHover));
    dl->AddText(
        { pMin.x + detail::dp(style::metrics.padding_x), pMin.y + (height - textSize.y) * 0.5f },
        textCol,
        label
    );

    return pressed;
}

inline bool Button(const char* label, ImVec2 size, bool primary) {
    detail::syncBase();
    ImVec2 textSize = ImGui::CalcTextSize(label, nullptr, true);

    float w = (size.x > 0.0f) ? detail::dp(size.x) : ((size.x < 0.0f) ? ImGui::GetContentRegionAvail().x : textSize.x + detail::dp(style::metrics.padding_x) * 2.2f);
    float h = (size.y > 0.0f) ? detail::dp(size.y) : detail::dp(style::metrics.item_height);

    bool pressed = ImGui::InvisibleButton(label, { w, h });
    bool hovered = ImGui::IsItemHovered();
    bool active  = ImGui::IsItemActive();

    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float tHover  = detail::anim(ImGui::GetID(label) + 1, hovered ? 1.0f : 0.0f);
    float tActive = detail::anim(ImGui::GetID(label) + 2, active ? 1.0f : 0.0f);
    float rnd     = detail::dp(style::metrics.button_rounding);

    if (primary) {
        ImU32 bgCol = active
            ? detail::toU32(style::colors.surface_active)
            : detail::lerpColor(style::colors.accent, style::colors.accent_hover, tHover);
        dl->AddRectFilled(pMin, pMax, bgCol, rnd);
        dl->AddRect(pMin, pMax, detail::toU32(style::colors.border_hover), rnd, 0, 1.0f);
    } else {
        ImU32 bgCol = active
            ? detail::toU32(style::colors.surface_active)
            : detail::lerpColor(style::colors.surface, style::colors.surface_hover, tHover);
        ImU32 borderCol = detail::lerpColor(style::colors.border, style::colors.border_hover, std::max(tHover, tActive));
        dl->AddRectFilled(pMin, pMax, bgCol, rnd);
        dl->AddRect(pMin, pMax, borderCol, rnd, 0, style::metrics.border_size);
    }

    ImVec2 textPos = {
        pMin.x + (w - textSize.x) * 0.5f,
        pMin.y + (h - textSize.y) * 0.5f
    };
    dl->AddText(textPos, detail::toU32(style::colors.text), label);

    return pressed;
}

inline bool Toggle(const char* label, bool* value) {
    detail::syncBase();
    const float switchW = detail::dp(38.0f);
    const float switchH = detail::dp(22.0f);

    ImGui::PushID(label);
    bool clicked = ImGui::InvisibleButton("##toggle", { switchW, switchH });
    if (clicked) *value = !(*value);

    bool hovered = ImGui::IsItemHovered();
    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float tState = detail::anim(ImGui::GetID("##state"), *value ? 1.0f : 0.0f);
    float tHover = detail::anim(ImGui::GetID("##hover"), hovered ? 1.0f : 0.0f);

    const style::Color& offBg = hovered ? style::colors.surface_hover : style::colors.surface;
    const style::Color& onBg  = hovered ? style::colors.accent_hover  : style::colors.accent;
    ImU32 bgCol  = detail::lerpColor(offBg, onBg, tState);
    ImU32 brdCol = detail::lerpColor(style::colors.border, style::colors.border_hover, tHover);
    float rnd    = detail::dp(style::metrics.toggle_rounding);

    dl->AddRectFilled(pMin, pMax, bgCol, rnd);
    if (!*value) {
        dl->AddRect(pMin, pMax, brdCol, rnd, 0, style::metrics.border_size);
    }

    float pad    = detail::dp(3.0f);
    float radius = (switchH - pad * 2.0f) * 0.5f;
    float knobX  = pMin.x + pad + radius + tState * (switchW - pad * 2.0f - radius * 2.0f);
    float knobY  = pMin.y + switchH * 0.5f;
    dl->AddCircleFilled({ knobX, knobY }, radius, detail::toU32(style::colors.knob));

    ImVec2 textSize = ImGui::CalcTextSize(label, nullptr, true);
    if (textSize.x > 0.0f) {
        ImGui::SameLine();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (switchH - textSize.y) * 0.5f);
        ImGui::TextColored(detail::toVec4(style::colors.text), "%s", label);
    }

    ImGui::PopID();
    return clicked;
}

inline bool Checkbox(const char* label, bool* value) {
    detail::syncBase();
    const float boxSize = detail::dp(18.0f);

    ImGui::PushID(label);
    bool clicked = ImGui::InvisibleButton("##check", { boxSize, boxSize });
    if (clicked) *value = !(*value);

    bool hovered = ImGui::IsItemHovered();
    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float tState = detail::anim(ImGui::GetID("##state"), *value ? 1.0f : 0.0f);
    float tHover = detail::anim(ImGui::GetID("##hover"), hovered ? 1.0f : 0.0f);

    ImU32 bgCol  = detail::lerpColor(style::colors.surface, style::colors.accent, tState);
    ImU32 brdCol = detail::lerpColor(style::colors.border, style::colors.border_hover, tHover);

    dl->AddRectFilled(pMin, pMax, bgCol, detail::dp(5.0f));
    dl->AddRect(pMin, pMax, brdCol, detail::dp(5.0f), 0, style::metrics.border_size);

    if (tState > 0.1f) {
        ImVec4 knobV = detail::toVec4(style::colors.knob);
        ImU32 checkCol = ImGui::ColorConvertFloat4ToU32({ knobV.x, knobV.y, knobV.z, tState });
        dl->AddLine({ pMin.x + boxSize * 0.25f, pMin.y + boxSize * 0.50f }, { pMin.x + boxSize * 0.42f, pMin.y + boxSize * 0.70f }, checkCol, detail::dp(1.8f));
        dl->AddLine({ pMin.x + boxSize * 0.42f, pMin.y + boxSize * 0.70f }, { pMin.x + boxSize * 0.75f, pMin.y + boxSize * 0.30f }, checkCol, detail::dp(1.8f));
    }

    ImVec2 textSize = ImGui::CalcTextSize(label, nullptr, true);
    if (textSize.x > 0.0f) {
        ImGui::SameLine();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + (boxSize - textSize.y) * 0.5f);
        ImGui::TextColored(detail::toVec4(style::colors.text), "%s", label);
    }

    ImGui::PopID();
    return clicked;
}

inline bool SliderFloat(const char* label, float* value, float min, float max, const char* format, float width) {
    detail::syncBase();
    width = (width > 0.0f) ? detail::dp(width) : ImGui::GetContentRegionAvail().x;
    const float trackH = detail::dp(5.0f);
    const float grabR  = detail::dp(7.0f);
    const float hitH   = detail::dp(22.0f);

    ImGui::PushID(label);

    char valBuf[32];
    std::snprintf(valBuf, sizeof(valBuf), format, *value);
    ImVec2 valSize = ImGui::CalcTextSize(valBuf);

    float startX = ImGui::GetCursorPosX();
    ImGui::TextColored(detail::toVec4(style::colors.text), "%s", label);
    ImGui::SameLine(startX + std::max(0.0f, width - valSize.x));
    ImGui::TextColored(detail::toVec4(style::colors.text_muted), "%s", valBuf);

    ImGui::InvisibleButton("##slider", { width, hitH });
    bool hovered = ImGui::IsItemHovered();
    bool active  = ImGui::IsItemActive();

    bool changed = false;
    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();

    if (active) {
        float t = std::clamp((ImGui::GetIO().MousePos.x - pMin.x) / width, 0.0f, 1.0f);
        float newVal = min + t * (max - min);
        if (newVal != *value) {
            *value = newVal;
            changed = true;
        }
    }

    float norm   = (max > min) ? std::clamp((*value - min) / (max - min), 0.0f, 1.0f) : 0.0f;
    float tHover = detail::anim(ImGui::GetID("##hover"), (hovered || active) ? 1.0f : 0.0f);
    float rnd    = detail::dp(style::metrics.slider_rounding);

    float cy = (pMin.y + pMax.y) * 0.5f;
    ImVec2 trackMin = { pMin.x, cy - trackH * 0.5f };
    ImVec2 trackMax = { pMax.x, cy + trackH * 0.5f };
    ImVec2 fillMax  = { pMin.x + width * norm, trackMax.y };

    ImDrawList* dl = ImGui::GetWindowDrawList();
    dl->AddRectFilled(trackMin, trackMax, detail::toU32(style::colors.surface), rnd);
    dl->AddRectFilled(trackMin, fillMax, detail::lerpColor(style::colors.accent, style::colors.accent_hover, tHover), rnd);

    float knobX = std::clamp(pMin.x + width * norm, pMin.x + grabR, pMax.x - grabR);
    dl->AddCircleFilled({ knobX, cy }, grabR + tHover * detail::dp(1.0f), detail::toU32(style::colors.knob));

    ImGui::PopID();
    return changed;
}

inline bool Combo(const char* label, int* current, const char* const items[], int count, float width) {
    detail::syncBase();
    const char* preview = (*current >= 0 && *current < count) ? items[*current] : "";

    char fullLabel[128];
    bool hasPrefix = (label && label[0] != '\0' && label[0] != '#');
    if (hasPrefix) {
        std::snprintf(fullLabel, sizeof(fullLabel), "%s: %s", label, preview);
    } else {
        std::snprintf(fullLabel, sizeof(fullLabel), "%s", preview);
    }

    float padX = detail::dp(style::metrics.padding_x);
    float h    = detail::dp(style::metrics.input_height);
    if (width > 0.0f)      width = detail::dp(width);
    else if (width < 0.0f) width = ImGui::GetContentRegionAvail().x;
    else                   width = ImGui::CalcTextSize(fullLabel).x + padX * 2.0f + detail::dp(20.0f);

    ImGui::PushID(label);
    bool clicked = ImGui::InvisibleButton("##combo", { width, h });
    bool hovered = ImGui::IsItemHovered();

    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float tHover = detail::anim(ImGui::GetID("##hover"), hovered ? 1.0f : 0.0f);
    ImU32 bgCol  = detail::lerpColor(style::colors.surface, style::colors.surface_hover, tHover);
    ImU32 brdCol = detail::lerpColor(style::colors.border, style::colors.border_hover, tHover);
    float rnd    = detail::dp(style::metrics.combo_rounding);

    dl->AddRectFilled(pMin, pMax, bgCol, rnd);
    dl->AddRect(pMin, pMax, brdCol, rnd, 0, style::metrics.border_size);

    float textY = pMin.y + (h - ImGui::GetFontSize()) * 0.5f;
    float textX = pMin.x + padX;
    float arrowReserve = padX + detail::dp(14.0f);

    dl->PushClipRect(pMin, { pMax.x - arrowReserve, pMax.y }, true);
    if (hasPrefix) {
        char prefix[64];
        std::snprintf(prefix, sizeof(prefix), "%s: ", label);
        dl->AddText({ textX, textY }, detail::toU32(style::colors.text_muted), prefix);
        textX += ImGui::CalcTextSize(prefix).x;
    }
    dl->AddText({ textX, textY }, detail::toU32(style::colors.text), preview);
    dl->PopClipRect();

    float ax = pMax.x - padX - detail::dp(4.0f);
    float ay = (pMin.y + pMax.y) * 0.5f;
    ImU32 arrowCol = detail::toU32(style::colors.text_muted);
    dl->AddLine({ ax - detail::dp(4.0f), ay - detail::dp(2.0f) }, { ax, ay + detail::dp(2.0f) }, arrowCol, 1.5f);
    dl->AddLine({ ax, ay + detail::dp(2.0f) }, { ax + detail::dp(4.0f), ay - detail::dp(2.0f) }, arrowCol, 1.5f);

    if (clicked) ImGui::OpenPopup("##popup");

    bool changed = false;
    ImGui::SetNextWindowPos({ pMin.x, pMax.y + detail::dp(6.0f) });
    ImGui::SetNextWindowSize({ width, 0.0f });
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, { detail::dp(6.0f), detail::dp(6.0f) });
    ImGui::PushStyleVar(ImGuiStyleVar_PopupRounding, rnd);
    ImGui::PushStyleColor(ImGuiCol_PopupBg, detail::toVec4(style::colors.popup));
    ImGui::PushStyleColor(ImGuiCol_Border, detail::toVec4(style::colors.border));
    ImGui::PushStyleColor(ImGuiCol_Header, detail::toVec4(style::colors.surface_hover));
    ImGui::PushStyleColor(ImGuiCol_HeaderHovered, detail::toVec4(style::colors.surface_active));
    ImGui::PushStyleColor(ImGuiCol_Text, detail::toVec4(style::colors.text));

    if (ImGui::BeginPopup("##popup")) {
        for (int i = 0; i < count; ++i) {
            if (ImGui::Selectable(items[i], i == *current)) {
                *current = i;
                changed = true;
                ImGui::CloseCurrentPopup();
            }
        }
        ImGui::EndPopup();
    }

    ImGui::PopStyleColor(5);
    ImGui::PopStyleVar(2);
    ImGui::PopID();
    return changed;
}

inline bool InputText(const char* label, char* buf, size_t bufSize, const char* hint, float width, bool isPassword) {
    detail::syncBase();
    width = (width > 0.0f) ? detail::dp(width) : ImGui::GetContentRegionAvail().x;

    ImGui::PushID(label);
    if (label && label[0] != '\0' && label[0] != '#') {
        ImGui::TextColored(detail::toVec4(style::colors.text), "%s", label);
    }

    float h    = detail::dp(style::metrics.input_height);
    float padY = std::max(4.0f, (h - ImGui::GetFontSize()) * 0.5f);
    ImGuiInputTextFlags flags = isPassword ? ImGuiInputTextFlags_Password : ImGuiInputTextFlags_None;

    ImGui::SetNextItemWidth(width);
    detail::pushInputStyle(detail::dp(style::metrics.padding_x), padY);
    bool changed = ImGui::InputTextWithHint("##input", hint, buf, bufSize, flags);
    detail::popInputStyle();

    ImGui::PopID();
    return changed;
}

inline bool InputMultiline(const char* id, char* buf, size_t bufSize, ImVec2 size) {
    detail::syncBase();
    float w = (size.x > 0.0f) ? detail::dp(size.x) : ImGui::GetContentRegionAvail().x;
    float h = (size.y > 0.0f) ? detail::dp(size.y) : ImGui::GetContentRegionAvail().y;

    ImGui::PushID(id);
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, detail::dp(style::metrics.input_rounding));
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, { detail::dp(style::metrics.padding_x), detail::dp(style::metrics.padding_y) });
    ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
    ImGui::PushStyleColor(ImGuiCol_FrameBg, detail::toVec4(style::colors.card));
    ImGui::PushStyleColor(ImGuiCol_Text, detail::toVec4(style::colors.text));

    bool changed = ImGui::InputTextMultiline("##multiline", buf, bufSize, { w, h });

    ImGui::PopStyleColor(2);
    ImGui::PopStyleVar(3);
    ImGui::PopID();
    return changed;
}

inline bool SearchInput(const char* id, char* buf, size_t bufSize, const char* hint, const char* shortcut) {
    detail::syncBase();
    float width = ImGui::GetContentRegionAvail().x;
    float h     = detail::dp(style::metrics.item_height);
    float padY  = std::max(4.0f, (h - ImGui::GetFontSize()) * 0.5f);

    ImGui::PushID(id);
    ImGui::SetNextItemWidth(width);
    detail::pushInputStyle(detail::dp(32.0f), padY);
    bool changed = ImGui::InputTextWithHint("##search", hint, buf, bufSize);
    detail::popInputStyle();

    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float cy = (pMin.y + pMax.y) * 0.5f;
    ImU32 iconCol = detail::toU32(style::colors.text_muted);
    dl->AddCircle({ pMin.x + detail::dp(14.0f), cy - detail::dp(1.0f) }, detail::dp(4.5f), iconCol, 16, 1.5f);
    dl->AddLine({ pMin.x + detail::dp(17.5f), cy + detail::dp(2.5f) }, { pMin.x + detail::dp(20.5f), cy + detail::dp(5.5f) }, iconCol, 1.5f);

    if (shortcut && shortcut[0] != '\0' && buf[0] == '\0' && !ImGui::IsItemActive()) {
        ImVec2 ks = ImGui::CalcTextSize(shortcut);
        ImVec2 bMin = { pMax.x - ks.x - detail::dp(16.0f), cy - ks.y * 0.5f - detail::dp(2.5f) };
        ImVec2 bMax = { pMax.x - detail::dp(8.0f),           cy + ks.y * 0.5f + detail::dp(2.5f) };
        dl->AddRectFilled(bMin, bMax, detail::toU32(style::colors.surface_hover), detail::dp(4.0f));
        dl->AddRect(bMin, bMax, detail::toU32(style::colors.border), detail::dp(4.0f), 0, 1.0f);
        dl->AddText({ bMin.x + detail::dp(4.0f), bMin.y + detail::dp(2.5f) }, iconCol, shortcut);
    }

    ImGui::PopID();
    return changed;
}

inline void ProgressBar(float fraction, ImVec2 size) {
    detail::syncBase();
    float w = (size.x <= 0.0f) ? ImGui::GetContentRegionAvail().x : detail::dp(size.x);
    float h = detail::dp(size.y);

    ImGui::Dummy({ w, h });
    ImVec2 pMin = ImGui::GetItemRectMin();
    ImVec2 pMax = ImGui::GetItemRectMax();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float t = std::clamp(fraction, 0.0f, 1.0f);
    float r = h * 0.5f;

    dl->AddRectFilled(pMin, pMax, detail::toU32(style::colors.surface), r);
    if (t > 0.0f) {
        dl->AddRectFilled(pMin, { pMin.x + w * t, pMax.y }, detail::toU32(style::colors.accent), r);
    }
}

inline void ProgressRing(float fraction, const char* centerText, const char* subText, float radius) {
    detail::syncBase();
    radius = std::max(detail::dp(radius), ImGui::GetFontSize() * 2.5f);

    float diameter = radius * 2.0f;
    ImGui::Dummy({ diameter, diameter });

    ImVec2 pMin   = ImGui::GetItemRectMin();
    ImVec2 center = { pMin.x + radius, pMin.y + radius };
    ImDrawList* dl = ImGui::GetWindowDrawList();

    const float thickness = detail::dp(7.0f);
    const float r = radius - thickness * 0.5f;
    const float pi = 3.14159265f;
    const float startAngle = -pi * 0.5f;
    float t = std::clamp(fraction, 0.0f, 1.0f);

    dl->AddCircle(center, r, detail::toU32(style::colors.surface), 48, thickness);
    if (t > 0.001f) {
        dl->PathClear();
        dl->PathArcTo(center, r, startAngle, startAngle + pi * 2.0f * t, 48);
        dl->PathStroke(detail::toU32(style::colors.accent), 0, thickness);
    }

    if (centerText && subText) {
        ImVec2 ts = ImGui::CalcTextSize(centerText);
        ImVec2 ss = ImGui::CalcTextSize(subText);
        float totalH = ts.y + ss.y + detail::dp(2.0f);
        float topY = center.y - totalH * 0.5f;
        dl->AddText({ center.x - ts.x * 0.5f, topY }, detail::toU32(style::colors.text), centerText);
        dl->AddText({ center.x - ss.x * 0.5f, topY + ts.y + detail::dp(2.0f) }, detail::toU32(style::colors.text_muted), subText);
    } else if (centerText) {
        ImVec2 ts = ImGui::CalcTextSize(centerText);
        dl->AddText({ center.x - ts.x * 0.5f, center.y - ts.y * 0.5f }, detail::toU32(style::colors.text), centerText);
    }
}

inline void BarChart(const float* values, const char* const* labels, int count, float height) {
    detail::syncBase();
    if (count <= 0) return;

    height = detail::dp(height);
    float availW = ImGui::GetContentRegionAvail().x;
    float labelH = labels ? (ImGui::GetFontSize() + detail::dp(6.0f)) : 0.0f;
    ImGui::Dummy({ availW, height + labelH });

    ImVec2 pMin = ImGui::GetItemRectMin();
    ImDrawList* dl = ImGui::GetWindowDrawList();

    float gap  = detail::dp(8.0f);
    float barW = (availW - gap * (count - 1)) / count;
    float rnd  = detail::dp(6.0f);

    for (int i = 0; i < count; ++i) {
        float x0 = pMin.x + i * (barW + gap);
        float x1 = x0 + barW;
        float y0 = pMin.y;
        float y1 = pMin.y + height;

        dl->AddRectFilled({ x0, y0 }, { x1, y1 }, detail::toU32(style::colors.surface), rnd);

        float t = std::clamp(values[i], 0.0f, 1.0f);
        if (t > 0.0f) {
            float fillY = y1 - height * t;
            dl->AddRectFilled({ x0, fillY }, { x1, y1 }, detail::toU32(style::colors.accent), rnd);
        }

        if (labels && labels[i]) {
            ImVec2 ls = ImGui::CalcTextSize(labels[i]);
            dl->AddText({ x0 + (barW - ls.x) * 0.5f, y1 + detail::dp(4.0f) }, detail::toU32(style::colors.text_muted), labels[i]);
        }
    }
}

inline void Separator() {
    detail::syncBase();
    ImVec2 pos = ImGui::GetCursorScreenPos();
    float width = ImGui::GetContentRegionAvail().x;
    ImGui::GetWindowDrawList()->AddLine(
        pos, { pos.x + width, pos.y },
        detail::toU32(style::colors.border), 1.0f
    );
    ImGui::Dummy({ width, detail::dp(6.0f) });
}

inline void Section(const char* title) {
    detail::syncBase();
    ImGui::Dummy({ 0.0f, detail::dp(4.0f) });
    ImGui::TextColored(detail::toVec4(style::colors.text_muted), "%s", title);
    Separator();
}

}
