# LowFlow — Technical Guide for AI Agents

This document describes the architecture, conventions, and strict boundaries for an AI agent modifying the UI and design of **LowFlow**.

## Scope & Rules

- **You MAY** rewrite or extend `sdk/core/ui.h` to implement new custom widgets, animations, or layout helpers requested by the user.
- **You MAY** edit `src/ui.cpp` (the main layout file) and `config/style.h` (colors, rounding, spacing, font size).
- **You MAY** edit files in `examples/` only when the user asks to.
- **You MUST NOT** rewrite, restructure, or fork the project as a whole.
- **You MUST NOT** replace the core stack (**C++17 + CMake + GLFW + Dear ImGui + OpenGL 3**) or modify the `sdk/glfw` and `sdk/imgui` submodules.
- **You MUST NOT** put functions or logic inside `config/` (`config/style.h` is pure data only; `config/font.h` and `config/icon.h` are raw byte arrays).
- **Keep `src/ui.cpp` free of raw `ImGui::*` calls.** Put all ImGui drawing and layout logic inside `sdk/core/ui.h`.

## Stack & Build

- **Language:** C++17
- **Build system:** CMake 3.16+ (`CMakeLists.txt`)
- **Dependencies:** `sdk/glfw` (submodule), `sdk/imgui` (submodule), system OpenGL (`OpenGL::GL`)
- **Windows output:** Single standalone `.exe` via static runtime (`/MT` in Release) and no console window (`/SUBSYSTEM:WINDOWS /ENTRY:mainCRTStartup`).
- **Build commands:**
  ```powershell
  cmake -S . -B build
  cmake --build build --config Release
  # Examples:
  .\examples\build.bat
  ```

## Architecture & File Map

- `main.cpp` — Minimal entry point. Creates `App`, calls `app.setRoot(w, h, title, drawUI)`, and runs `app.run()`.
- `src/ui.cpp` — **Main layout file.** Defines `void drawUI()` using only `ui::*` functions.
- `config/style.h` — Pure data configuration (`style::colors`, `style::metrics`, `style::font`). No logic, no ImGui includes. Colors are defined with `Color::hex("#RRGGBB")` or `Color::rgb(r, g, b)`.
- `config/font.h` — Embedded `Inter_18pt-Regular.ttf` byte array (`font::inter_regular`).
- `config/icon.h` — Embedded `.ico` byte array (`icon::app_ico`).
- `sdk/core/types.h` — Defines `style::Color` with `hex()` and `rgb()` constructors.
- `sdk/core/backend.h` — Font loading from memory, Win32 dark titlebar (`DwmSetWindowAttribute` loaded dynamically from `dwmapi.dll`), and Win32 window icon (`CreateIconFromResourceEx` + `WM_SETICON`).
- `sdk/core/core.h` — Defines `Window` (one `GLFWwindow*` + one `ImGuiContext*` per OS window) and `App` (lifecycle, mandatory `root` window, deferred `pending` window queue).
- `sdk/core/ui.h` — High-level minimalist widget library and layout abstraction over Dear ImGui (`namespace ui`).
- `examples/auth.cpp` — Standalone sign-in example (`example_auth`).
- `examples/notes.cpp` — Standalone Obsidian-style notes example (`example_notes`).

## Important Technical Invariants

Keep these intact when editing `sdk/core/ui.h` or related files:

1. **DPI scaling:** Always scale pixel dimensions, paddings, heights, and rounding in `sdk/core/ui.h` with `detail::dp(v)` (based on `ImGui::GetStyle().FontScaleDpi`). `Window` enables `GLFW_SCALE_TO_MONITOR`, so logical sizes and OS window sizes stay aligned across DPI settings.
2. **Rounded corners:** Do not use `ImDrawList::AddRectFilledMultiColor` on rounded buttons or nav items — ImGui draws it with sharp 90° corners that bleed outside rounded borders. Use `AddRectFilled` with the corner radius instead.
3. **Borderless child padding:** Any `ImGui::BeginChild` without `ImGuiChildFlags_Borders` must pass `ImGuiChildFlags_AlwaysUseWindowPadding`, otherwise ImGui resets `WindowPadding` to zero.
4. **Window creation:** Never call `new Window(...)` inside a frame's draw callback; `App::openWindow()` queues windows in `pending` so contexts are never switched mid-frame.
5. **Windows headers:** Keep `NOMINMAX` defined before `<GLFW/glfw3native.h>` in `sdk/core/backend.h` so `windows.h` macros do not break `std::min` / `std::max`.
6. **Static font memory:** Keep `ImFontConfig::FontDataOwnedByAtlas = false` in `backend::loadFontFromBytes`.
7. **No `imgui.ini`:** `ImGui::GetIO().IniFilename = nullptr;` is intentionally set in `Window`.
8. **Code style:** Keep declarations at the top and `inline` implementations below. Keep comments short, in English, without decorative banners or special symbols.
