#include "../sdk/core/core.h"
#include "../sdk/core/ui.h"

#include <cstring>
#include <string>

void drawAuth() {
    static char email[128]    = "";
    static char password[128] = "";
    static bool remember      = true;
    static std::string status;

    ui::Space(16.0f);

    if (ui::BeginCenteredCard("##AuthCard", 420.0f)) {
        ui::Title("Sign In", 1.35f, true);
        ui::Space(4.0f);
        ui::MutedText("Enter your credentials to continue.");
        ui::Space(16.0f);

        ui::InputText("Email", email, sizeof(email), "name@example.com");
        ui::Space(10.0f);
        ui::InputText("Password", password, sizeof(password), "Enter password...", 0.0f, true);
        ui::Space(12.0f);

        ui::Checkbox("Remember me", &remember);
        ui::Space(16.0f);

        if (ui::Button("Sign In", { -1.0f, 0.0f }, true)) {
            if (std::strlen(email) == 0 || std::strlen(password) == 0) {
                status = "Please fill in all fields.";
            } else if (std::strcmp(email, "admin") == 0 && std::strcmp(password, "1234") == 0) {
                status = "Welcome back!";
            } else {
                status = "Invalid email or password.";
            }
        }

        if (!status.empty()) {
            ui::Space(10.0f);
            ui::MutedText("%s", status.c_str());
        }
    }
    ui::EndCard();
}

int main() {
    App app;
    app.setRoot(500, 520, "LowFlow - Sign In", drawAuth);
    app.run();
    return 0;
}
