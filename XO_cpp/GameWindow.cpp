#include "GameWindow.h"

static const int ID_CELL = 100;
static const int ID_NEW_ROUND = 200;
static const int ID_COMPUTER = 201;
static const int TIMER_ID = 1;

GameWindow::GameWindow()
    : window(NULL), cells{}, statusLabel(NULL), scoreLabel(NULL),
      computerCheck(NULL), bigFont(NULL) {
}

GameWindow::~GameWindow() {
    if (bigFont) {
        DeleteObject(bigFont);
    }
}

bool GameWindow::create(HINSTANCE instance, int showCommand) {
    WNDCLASSA windowClass = {};
    windowClass.lpfnWndProc = windowProc;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = "XOWindow";
    windowClass.hCursor = LoadCursor(NULL, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    RegisterClassA(&windowClass);

    DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT area = {0, 0, 320, 460};
    AdjustWindowRect(&area, style, FALSE);

    window = CreateWindowA("XOWindow", "X / O", style,
                           CW_USEDEFAULT, CW_USEDEFAULT,
                           area.right - area.left, area.bottom - area.top,
                           NULL, NULL, instance, this);
    if (!window) {
        return false;
    }

    createControls();
    refresh();
    ShowWindow(window, showCommand);
    return true;
}

HWND GameWindow::createControl(const char* type, const char* text, DWORD style,
                               int x, int y, int width, int height, int id) {
    return CreateWindowA(type, text, WS_CHILD | WS_VISIBLE | style,
                         x, y, width, height, window, (HMENU)(INT_PTR)id,
                         GetModuleHandle(NULL), NULL);
}

void GameWindow::createControls() {
    computerCheck = createControl("BUTTON", "Play against computer",
                                  BS_AUTOCHECKBOX, 70, 10, 200, 25, ID_COMPUTER);
    statusLabel = createControl("STATIC", "", SS_CENTER, 10, 45, 300, 25, 0);

    bigFont = CreateFontA(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                          DEFAULT_CHARSET, 0, 0, 0, 0, "Arial");

    for (int i = 0; i < 9; i++) {
        int x = 10 + (i % 3) * 100;
        int y = 80 + (i / 3) * 100;
        cells[i] = createControl("BUTTON", "", BS_PUSHBUTTON,
                                 x, y, 100, 100, ID_CELL + i);
        SendMessage(cells[i], WM_SETFONT, (WPARAM)bigFont, TRUE);
    }

    scoreLabel = createControl("STATIC", "", SS_CENTER, 10, 390, 300, 25, 0);
    createControl("BUTTON", "New round", BS_PUSHBUTTON,
                  100, 420, 120, 30, ID_NEW_ROUND);
}

void GameWindow::refresh() {
    for (int i = 0; i < 9; i++) {
        char text[2] = {game.getCell(i), '\0'};
        SetWindowTextA(cells[i], text);
    }
    SetWindowTextA(statusLabel, game.getStatus().c_str());
    SetWindowTextA(scoreLabel, game.getScoreText().c_str());
}

void GameWindow::onCommand(int id) {
    if (id >= ID_CELL && id < ID_CELL + 9) {
        if (game.isComputerTurn() || !game.play(id - ID_CELL)) {
            return;
        }
        if (game.isComputerTurn()) {
            SetTimer(window, TIMER_ID, 400, NULL);
        }
    } else if (id == ID_NEW_ROUND) {
        KillTimer(window, TIMER_ID);
        game.newRound();
    } else if (id == ID_COMPUTER) {
        KillTimer(window, TIMER_ID);
        bool checked = SendMessage(computerCheck, BM_GETCHECK, 0, 0) == BST_CHECKED;
        game.newMatch(checked);
    }
    refresh();
}

LRESULT GameWindow::handleMessage(UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_COMMAND:
            onCommand(LOWORD(wParam));
            return 0;
        case WM_TIMER:
            KillTimer(window, TIMER_ID);
            game.play(-1);
            refresh();
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(window, message, wParam, lParam);
}

LRESULT CALLBACK GameWindow::windowProc(HWND hwnd, UINT message,
                                        WPARAM wParam, LPARAM lParam) {
    GameWindow* self;
    if (message == WM_NCCREATE) {
        CREATESTRUCTA* info = (CREATESTRUCTA*)lParam;
        self = (GameWindow*)info->lpCreateParams;
        self->window = hwnd;
        SetWindowLongPtrA(hwnd, GWLP_USERDATA, (LONG_PTR)self);
    } else {
        self = (GameWindow*)GetWindowLongPtrA(hwnd, GWLP_USERDATA);
    }

    if (self) {
        return self->handleMessage(message, wParam, lParam);
    }
    return DefWindowProcA(hwnd, message, wParam, lParam);
}

int GameWindow::run() {
    MSG message;
    while (GetMessage(&message, NULL, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessage(&message);
    }
    return (int)message.wParam;
}
