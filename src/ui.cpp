#include "../sdk/core/ui.h"

void drawUI() {
    static bool enabled = true;
    static float progress = 0.65f;
    static int preset = 0;
    static const char* presets[] = { "Minimal", "Compact", "Balanced" };

    ui::Space(24.0f);

    if (ui::BeginCenteredCard("##StarterCard", 440.0f)) {
        ui::Title("LowFlow", 1.35f, true);
        ui::Space(4.0f);
        ui::MutedText("Cross-platform desktop UI starter.");
        ui::Space(16.0f);

        ui::Toggle("Active Mode", &enabled);
        ui::Space(12.0f);

        ui::SliderFloat("Progress", &progress, 0.0f, 1.0f);
        ui::Space(6.0f);
        ui::ProgressBar(progress);
        ui::Space(14.0f);

        ui::Combo("Preset", &preset, presets, 3, -1.0f);
        ui::Space(16.0f);

        if (ui::Button("Reset", { -1.0f, 0.0f }, true)) {
            enabled = true;
            progress = 0.65f;
            preset = 0;
        }
    }
    ui::EndCard();
}
