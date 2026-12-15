#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H

#include <windows.h>
#include "Game.h"

class GameWindow {
private:
    Game game;
    HWND window;
    HWND cells[9];
    HWND statusLabel;
    HWND scoreLabel;
    HWND computerCheck;
    HFONT bigFont;

    HWND createControl(const char* type, const char* text, DWORD style,
                       int x, int y, int width, int height, int id);
    void createControls();
    void onCommand(int id);
    void refresh();
    LRESULT handleMessage(UINT message, WPARAM wParam, LPARAM lParam);

    static LRESULT CALLBACK windowProc(HWND hwnd, UINT message,
                                       WPARAM wParam, LPARAM lParam);

public:
    GameWindow();
    ~GameWindow();
    bool create(HINSTANCE instance, int showCommand);
    int run();
};

#endif
