#include "GameWindow.h"

int main() {
    GameWindow app;
    if (!app.create(GetModuleHandle(NULL), SW_SHOW)) {
        return 1;
    }
    return app.run();
}
