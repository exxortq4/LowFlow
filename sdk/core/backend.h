#pragma once

#include "../../config/style.h"
#include "../../config/icon.h"
#include "imgui.h"
#include <GLFW/glfw3.h>
#include <cstdint>
#include <cstdlib>

#ifdef _WIN32
// Keep windows.h from defining min and max macros
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#define GLFW_EXPOSE_NATIVE_WIN32
#include <GLFW/glfw3native.h>
#endif

namespace backend {

inline ImFont* loadFontFromBytes(const void* data, int sizeBytes, float fontSize);
inline void applyDefaultFont();
inline void applyWindowTheme(GLFWwindow* window);
inline void applyWindowIcon(GLFWwindow* window);

inline ImFont* loadFontFromBytes(const void* data, int sizeBytes, float fontSize) {
    if (!data || sizeBytes <= 0) return nullptr;

    ImGuiIO& io = ImGui::GetIO();
    ImFontConfig cfg;
    // Font bytes are static so ImGui must not free them
    cfg.FontDataOwnedByAtlas = false;

    return io.Fonts->AddFontFromMemoryTTF(const_cast<void*>(data), sizeBytes, fontSize, &cfg);
}

inline void applyDefaultFont() {
    loadFontFromBytes(style::font.data, style::font.size_bytes, style::font.size);
}

inline void applyWindowTheme(GLFWwindow* window) {
#ifdef _WIN32
    if (!window) return;
    HWND hwnd = glfwGetWin32Window(window);
    if (!hwnd) return;

    // Load dwmapi dynamically to avoid adding an extra link lib
    HMODULE dwm = LoadLibraryA("dwmapi.dll");
    if (!dwm) return;

    using DwmSetAttrFn = HRESULT(WINAPI*)(HWND, DWORD, LPCVOID, DWORD);
    auto setAttr = reinterpret_cast<DwmSetAttrFn>(GetProcAddress(dwm, "DwmSetWindowAttribute"));
    if (setAttr) {
        // 20 dark mode 35 caption color
        BOOL dark = TRUE;
        setAttr(hwnd, 20, &dark, sizeof(dark));

        const style::Color& bg = style::colors.bg;
        int r = 17, g = 17, b = 20;
        if (bg.r >= 0 && bg.g >= 0 && bg.b >= 0) {
            r = bg.r;
            g = bg.g;
            b = bg.b;
        } else if (bg.hex_str) {
            const char* s = (bg.hex_str[0] == '#') ? bg.hex_str + 1 : bg.hex_str;
            unsigned int v = static_cast<unsigned int>(std::strtoul(s, nullptr, 16));
            r = (v >> 16) & 0xFF;
            g = (v >> 8)  & 0xFF;
            b = v & 0xFF;
        }

        COLORREF captionColor = RGB(r, g, b);
        setAttr(hwnd, 35, &captionColor, sizeof(captionColor));
    }

    FreeLibrary(dwm);
#else
    (void)window;
#endif
}

inline void applyWindowIcon(GLFWwindow* window) {
#ifdef _WIN32
    if (!window) return;
    HWND hwnd = glfwGetWin32Window(window);
    if (!hwnd) return;

    const unsigned char* data = icon::app_ico;
    const size_t size = sizeof(icon::app_ico);
    if (size < 22) return;

    uint16_t count = static_cast<uint16_t>(data[4] | (data[5] << 8));
    if (count == 0 || size < 6 + static_cast<size_t>(count) * 16) return;

    // Pick the largest icon image from the ico file
    int bestIdx = 0;
    int bestSize = 0;
    for (uint16_t i = 0; i < count; ++i) {
        const unsigned char* entry = data + 6 + i * 16;
        int w = entry[0] == 0 ? 256 : entry[0];
        if (w > bestSize) {
            bestSize = w;
            bestIdx = i;
        }
    }

    const unsigned char* entry = data + 6 + bestIdx * 16;
    DWORD bytesInRes = static_cast<DWORD>(entry[8]  | (entry[9]  << 8) | (entry[10] << 16) | (entry[11] << 24));
    DWORD offset     = static_cast<DWORD>(entry[12] | (entry[13] << 8) | (entry[14] << 16) | (entry[15] << 24));
    if (static_cast<size_t>(offset) + bytesInRes > size) return;

    HICON bigIcon = CreateIconFromResourceEx(
        const_cast<PBYTE>(data + offset), bytesInRes, TRUE, 0x00030000,
        GetSystemMetrics(SM_CXICON), GetSystemMetrics(SM_CYICON), LR_DEFAULTCOLOR
    );
    HICON smallIcon = CreateIconFromResourceEx(
        const_cast<PBYTE>(data + offset), bytesInRes, TRUE, 0x00030000,
        GetSystemMetrics(SM_CXSMICON), GetSystemMetrics(SM_CYSMICON), LR_DEFAULTCOLOR
    );

    if (bigIcon)   SendMessageW(hwnd, WM_SETICON, ICON_BIG,   reinterpret_cast<LPARAM>(bigIcon));
    if (smallIcon) SendMessageW(hwnd, WM_SETICON, ICON_SMALL, reinterpret_cast<LPARAM>(smallIcon));
#else
    (void)window;
#endif
}

}
