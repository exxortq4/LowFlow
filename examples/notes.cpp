#include "../sdk/core/core.h"
#include "../sdk/core/ui.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

struct Note {
    char title[64];
    char body[4096];
    int tag;
};

static bool containsIgnoreCase(const char* text, const char* query) {
    if (!query || query[0] == '\0') return true;
    std::string a(text), b(query);
    for (char& c : a) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    for (char& c : b) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return a.find(b) != std::string::npos;
}

void drawNotes() {
    static std::vector<Note> notes = {
        { "Welcome",      "# Welcome to LowFlow Notes\n\nStart writing your thoughts here.\nUse the sidebar to switch or create notes.", 0 },
        { "Architecture", "Core modules:\n- core.h (Window and App)\n- ui.h (Custom minimalist widgets)\n- style.h (Colors and metrics)", 1 },
        { "Daily Tasks",  "- [x] Dark minimal theme\n- [x] Inter font from bytes\n- [ ] Add markdown preview", 2 }
    };
    static int selected = 0;
    static int nextNoteNum = 4;
    static char search[64] = "";
    static bool preview = false;
    static const char* tags[] = { "General", "Dev", "Tasks", "Ideas" };

    if (ui::BeginSidebar("##VaultSidebar", 200.0f)) {
        ui::Title("LowFlow Vault", 1.25f, true);
        ui::Space(8.0f);

        ui::SearchInput("##SearchNotes", search, sizeof(search), "Search...", "Ctrl P");
        ui::Space(6.0f);

        if (ui::Button("+ New Note", { -1.0f, 0.0f }, true)) {
            Note n{};
            std::snprintf(n.title, sizeof(n.title), "Untitled %d", nextNoteNum++);
            std::snprintf(n.body, sizeof(n.body), "# %s\n\n", n.title);
            n.tag = 0;
            notes.push_back(n);
            selected = static_cast<int>(notes.size()) - 1;
        }

        ui::Space(8.0f);
        ui::MutedText("NOTES");
        ui::Space(2.0f);

        for (int i = 0; i < static_cast<int>(notes.size()); ++i) {
            if (!containsIgnoreCase(notes[i].title, search)) continue;
            if (ui::NavItem(notes[i].title, selected == i)) {
                selected = i;
            }
        }

        ui::Space(10.0f);
        if (ui::BeginCard("##VaultStats")) {
            ui::Text("Vault");
            ui::Space(2.0f);
            ui::MutedText("%d notes  |  %zu chars", static_cast<int>(notes.size()), std::strlen(notes[selected].body));
            ui::Space(8.0f);
            float goal = std::min(1.0f, static_cast<float>(notes.size()) / 10.0f);
            ui::ProgressBar(goal);
        }
        ui::EndCard();
    }
    ui::EndSidebar();

    if (ui::BeginMain()) {
        // Index may change after deleting a note so grab notes[selected] again below
        if (ui::BeginRow("##Toolbar", { 0.48f, 0.24f, 0.14f, 0.14f })) {
            ui::InputText("##NoteTitle", notes[selected].title, sizeof(notes[selected].title), "Note title...");
            ui::NextCol();
            ui::Combo("Tag", &notes[selected].tag, tags, 4, -1.0f);
            ui::NextCol();
            if (ui::Button(preview ? "Edit" : "Preview", { -1.0f, style::metrics.input_height })) {
                preview = !preview;
            }
            ui::NextCol();
            if (ui::Button("Delete", { -1.0f, style::metrics.input_height }) && notes.size() > 1) {
                notes.erase(notes.begin() + selected);
                selected = std::clamp(selected, 0, static_cast<int>(notes.size()) - 1);
            }
            ui::EndRow();
        }

        ui::Space(10.0f);

        Note& cur = notes[selected];
        if (ui::BeginCard("##EditorCard", { -1.0f, -1.0f })) {
            if (preview) {
                ui::Text("%s", cur.title);
                ui::MutedText("Tag: %s", tags[cur.tag]);
                ui::Space(8.0f);
                ui::Separator();
                ui::Space(8.0f);
                ui::Text("%s", cur.body);
            } else {
                ui::InputMultiline("##Body", cur.body, sizeof(cur.body));
            }
        }
        ui::EndCard();
    }
    ui::EndMain();
}

int main() {
    App app;
    app.setRoot(1280, 800, "LowFlow Notes", drawNotes);
    app.maximize();
    app.run();
    return 0;
}
