<p align="center">
  <img src="img/banner.png" alt="LowFlow Banner" width="100%" />
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-17171B?style=for-the-badge&labelColor=26262E" alt="C++17" />
  <img src="https://img.shields.io/badge/GLFW-3.x-17171B?style=for-the-badge&labelColor=26262E" alt="GLFW" />
  <img src="https://img.shields.io/badge/Dear_ImGui-OpenGL_3-17171B?style=for-the-badge&labelColor=26262E" alt="Dear ImGui + OpenGL 3" />
  <img src="https://img.shields.io/badge/CMake-3.16%2B-17171B?style=for-the-badge&labelColor=26262E" alt="CMake" />
  <img src="https://img.shields.io/badge/Platform-Win_%7C_Linux_%7C_macOS-17171B?style=for-the-badge&labelColor=4E525E" alt="Cross-platform" />
</p>

<p align="center">
  <a href="#about">About</a> &nbsp;·&nbsp;
  <a href="#project-structure">Structure</a> &nbsp;·&nbsp;
  <a href="#get-started">Get Started</a> &nbsp;·&nbsp;
  <a href="#examples">Examples</a> &nbsp;·&nbsp;
  <a href="#custom-elements">Elements</a> &nbsp;·&nbsp;
  <a href="#for-ai-agents">For AI Agents</a>
</p>

## 🪽 About

**LowFlow** is a lightweight, cross-platform C++ desktop UI SDK built on top of **GLFW**, **Dear ImGui**, and **OpenGL 3**. It hides raw ImGui boilerplate behind a clean functional API, uses a minimal dark theme with pure-data configuration, embeds its font and window icon directly into the binary, and compiles into a single standalone executable on Windows.

## Examples

<p align="center">
  <img src="img/exa.png" alt="LowFlow Examples" width="100%" />
</p>

Included examples live in `examples/`:
- `examples/auth.cpp` — minimal centered sign-in form
- `examples/notes.cpp` — Obsidian-style note-taking workspace

## Project Structure

```text
LowFlow/
├── main.cpp              # Entry point (creates App and sets the root window)
├── src/
│   └── ui.cpp            # Main UI layout file
├── config/
│   ├── style.h           # Pure data theme config (colors, rounding, spacing, font)
│   ├── font.h            # Embedded Inter font bytes
│   └── icon.h            # Embedded window icon bytes
├── sdk/
│   ├── core/
│   │   ├── core.h        # Window and App lifecycle wrappers
│   │   ├── ui.h          # Custom minimalist ImGui widgets and layout helpers
│   │   ├── backend.h     # Font loading, Win32 dark titlebar and window icon
│   │   └── types.h       # style::Color helper (hex / rgb)
│   ├── glfw/             # GLFW submodule
│   └── imgui/            # Dear ImGui submodule
├── examples/
│   ├── auth.cpp          # Minimal sign-in form example
│   ├── notes.cpp         # Obsidian-style notes workspace example
│   └── build.bat         # Builds both examples on Windows
├── img/
│   ├── banner.png
│   ├── exa.png
│   ├── logo.png
│   └── favicon_transparent.ico
├── CMakeLists.txt        # Cross-platform CMake build
└── ai.md                 # Technical guide for AI agents editing the design
```

## Get Started

LowFlow is cross-platform and builds with CMake on **Windows**, **Linux**, and **macOS**.

Clone the repository with submodules:

```bash
git clone --recursive https://github.com/exxortq4/LowFlow.git
cd LowFlow
```

Configure and build (all platforms):

```bash
cmake -S . -B build
cmake --build build --config Release
```

- **Windows:** builds standalone executables in `build/Release/` (`LowFlow.exe`, `example_auth.exe`, `example_notes.exe`) with static runtime (`/MT`) and no console window. You can also use `.\examples\build.bat` to build both examples.
- **Linux:** requires standard OpenGL and X11/Wayland development headers; outputs binaries in `build/`.
- **macOS:** uses the system OpenGL framework via CMake; outputs binaries in `build/`.

## Custom Elements

All widgets live in the `ui::` namespace (`sdk/core/ui.h`), scale automatically with system DPI, and flow inside containers without manual positioning.

### Layout & Containers
| Element | Description |
| --- | --- |
| `ui::BeginSidebar(id, width)` / `ui::EndSidebar()` | Left sidebar with a 1px vertical divider |
| `ui::BeginMain()` / `ui::EndMain()` | Main content area filling the remaining width |
| `ui::BeginRow(id, { w1, w2, ... })` / `ui::NextCol()` / `ui::EndRow()` | Proportional multi-column row |
| `ui::BeginCard(id, size)` / `ui::EndCard()` | Rounded bordered card (auto-resizes vertically when `size.y <= 0`) |
| `ui::BeginCenteredCard(id, width)` / `ui::EndCard()` | Horizontally centered card with fixed logical width |
| `ui::BeginGroup()` / `ui::EndGroup()` | Groups adjacent items together |
| `ui::SameLine(spacing)` | Places the next element on the same line |
| `ui::Space(height)` | Adds vertical spacing |

### Text & Navigation
| Element | Description |
| --- | --- |
| `ui::Text(fmt, ...)` | Primary text |
| `ui::MutedText(fmt, ...)` | Secondary muted text |
| `ui::Title(text, scale, centered)` | Scaled heading with optional centering |
| `ui::NavItem(label, selected)` | Sidebar navigation item with hover animation and active indicator |
| `ui::Section(title)` | Muted section label followed by a divider |
| `ui::Separator()` | 1px horizontal divider line |

### Controls & Input
| Element | Description |
| --- | --- |
| `ui::Button(label, size, primary)` | Secondary bordered or primary accented button |
| `ui::Toggle(label, &value)` | Animated pill switch |
| `ui::Checkbox(label, &value)` | Animated rounded checkbox |
| `ui::SliderFloat(label, &value, min, max, format, width)` | Minimal slider with label and live value |
| `ui::Combo(label, &current, items, count, width)` | Compact dropdown (`Label: Value`) |
| `ui::InputText(label, buf, bufSize, hint, width, isPassword)` | Single-line text or password field |
| `ui::InputMultiline(id, buf, bufSize, size)` | Multi-line text editor |
| `ui::SearchInput(id, buf, bufSize, hint, shortcut)` | Search box with magnifying glass icon and shortcut badge |

### Indicators & Charts
| Element | Description |
| --- | --- |
| `ui::ProgressBar(fraction, size)` | Rounded horizontal progress bar |
| `ui::ProgressRing(fraction, centerText, subText, radius)` | Circular progress ring with centered text |
| `ui::BarChart(values, labels, count, height)` | Vertical bar chart with optional labels |

---

## For AI Agents

<p align="center">
  <a href="ai.md">
    <img src="https://img.shields.io/badge/READ-ai.md-17171B?style=for-the-badge&labelColor=4E525E" alt="Read ai.md" />
  </a>
  <img src="https://img.shields.io/badge/UI_LAYER-sdk%2Fcore%2Fui.h-17171B?style=for-the-badge&labelColor=26262E" alt="UI Layer" />
  <img src="https://img.shields.io/badge/LAYOUT-src%2Fui.cpp-17171B?style=for-the-badge&labelColor=26262E" alt="Layout File" />
</p>

> [!IMPORTANT]
> Read **[ai.md](ai.md)** before changing anything. You may rewrite `sdk/core/ui.h`, `src/ui.cpp`, and `config/style.h` — **do not** rewrite or fork the project.

```text
Prompt: "Read ai.md first, then update the UI design."
```
