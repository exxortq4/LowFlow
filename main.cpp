#include "sdk/core/core.h"

void drawUI();

int main() {
    App app;
    app.setRoot(540, 520, "LowFlow", drawUI);
    app.run();
    return 0;
}
