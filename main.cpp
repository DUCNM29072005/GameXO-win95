// xo.cpp
// Tic-Tac-Toe (X O) - Win32 GDI, Visual C++ 4.1 / Win95
#include <windows.h>

#define ID_MENU_SIZE_3   101
#define ID_MENU_SIZE_4   102
#define ID_MENU_SIZE_5   103
#define ID_MENU_WIN_3    201
#define ID_MENU_WIN_4    202
#define ID_MENU_WIN_5    203
#define ID_MENU_SIZE_6   104
#define ID_MENU_SIZE_7   105
#define ID_MENU_SIZE_8   106
#define ID_MENU_SIZE_9   107
#define ID_MENU_SIZE_10  108

#pragma comment(linker, "/subsystem:windows /entry:WinMainCRTStartup")

// global game state
static int currentPlayer = 1; // 1=X, 2=O
static BOOL gameOver = FALSE;
static int winner = 0; // 0 none, 1 X, 2 O, 3 draw

static int BoardSize = 3;  // bảng NxN
static int WinLength = 3;  // số ký tự liên tục để thắng
static int boardDynamic[10][10]; // max 10x10

// window settings
const char g_szClassName[] = "XOWinClass";
const int WINDOW_WIDTH = 360;
const int WINDOW_HEIGHT = 360;

// ===================== Game logic =====================

void ResetGame()
{
    for (int y = 0; y < BoardSize; ++y)
        for (int x = 0; x < BoardSize; ++x)
            boardDynamic[y][x] = 0;

    currentPlayer = 1;
    gameOver = FALSE;
    winner = 0;
}

int CheckWinner()
{
    int N = BoardSize;
    int WL = WinLength;

    // Horizontal
    for (int y = 0; y < N; y++) {
        for (int x = 0; x <= N - WL; x++) {
            int v = boardDynamic[y][x];
            if (v != 0) {
                int ok = 1;
                for (int k = 1; k < WL; k++)
                    if (boardDynamic[y][x + k] != v) ok = 0;
                if (ok) return v;
            }
        }
    }

    // Vertical
    for (int m = 0; m < N; m++) {
        for (int n = 0; n <= N - WL; n++) {
            int v = boardDynamic[n][m];
            if (v != 0) {
                int ok = 1;
                for (int k = 1; k < WL; k++)
                    if (boardDynamic[n + k][m] != v) ok = 0;
                if (ok) return v;
            }
        }
    }

    // Main diagonal
    for (int d = 0; d <= N - WL; d++) {
        for (int c = 0; c <= N - WL; c++) {
            int v = boardDynamic[d][c];
            if (v != 0) {
                int ok = 1;
                for (int k = 1; k < WL; k++)
                    if (boardDynamic[d + k][c + k] != v) ok = 0;
                if (ok) return v;
            }
        }
    }

    // Anti-diagonal
    for (int t = 0; t <= N - WL; t++) {
        for (int tt = WL - 1; tt < N; tt++) {
            int v = boardDynamic[t][tt];
            if (v != 0) {
                int ok = 1;
                for (int k = 1; k < WL; k++)
                    if (boardDynamic[t + k][tt - k] != v) ok = 0;
                if (ok) return v;
            }
        }
    }

    // Check draw
    BOOL anyEmpty = FALSE;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (boardDynamic[i][j] == 0) anyEmpty = TRUE;

    if (!anyEmpty) return 3; // draw
    return 0; // no winner
}

// ===================== Drawing =====================

void DrawGrid(HDC hdc, RECT* rc)
{
    int w = rc->right - rc->left;
    int h = rc->bottom - rc->top;
    int cellW = w / BoardSize;
    int cellH = h / BoardSize;

    HPEN hPenOld = (HPEN)SelectObject(hdc, GetStockObject(BLACK_PEN));

    for (int i = 1; i < BoardSize; ++i) {
        MoveToEx(hdc, rc->left + i*cellW, rc->top, NULL);
        LineTo(hdc, rc->left + i*cellW, rc->bottom);
        MoveToEx(hdc, rc->left, rc->top + i*cellH, NULL);
        LineTo(hdc, rc->right, rc->top + i*cellH);
    }

    SelectObject(hdc, hPenOld);
}

void DrawX(HDC hdc, RECT cellRect)
{
    int padX = (cellRect.right - cellRect.left) / 6;
    int padY = (cellRect.bottom - cellRect.top) / 6;
    HPEN hPen = CreatePen(PS_SOLID, 4, RGB(0,0,0));
    HPEN hOld = (HPEN)SelectObject(hdc, hPen);

    MoveToEx(hdc, cellRect.left + padX, cellRect.top + padY, NULL);
    LineTo(hdc, cellRect.right - padX, cellRect.bottom - padY);
    MoveToEx(hdc, cellRect.right - padX, cellRect.top + padY, NULL);
    LineTo(hdc, cellRect.left + padX, cellRect.bottom - padY);

    SelectObject(hdc, hOld);
    DeleteObject(hPen);
}

void DrawO(HDC hdc, RECT cellRect)
{
    int padX = (cellRect.right - cellRect.left) / 8;
    int padY = (cellRect.bottom - cellRect.top) / 8;
    HPEN hPen = CreatePen(PS_SOLID, 4, RGB(0,0,0));
    HPEN hOld = (HPEN)SelectObject(hdc, hPen);
    Ellipse(hdc, cellRect.left + padX, cellRect.top + padY,
                cellRect.right - padX, cellRect.bottom - padY);
    SelectObject(hdc, hOld);
    DeleteObject(hPen);
}

void PaintBoard(HDC hdc, RECT* rc)
{
    int w = rc->right - rc->left;
    int h = rc->bottom - rc->top;
    int cellW = w / BoardSize;
    int cellH = h / BoardSize;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, w, h);
    HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, bmp);

    HBRUSH hBr = CreateSolidBrush(RGB(240,240,240));
    FillRect(memDC, rc, hBr);
    DeleteObject(hBr);

    DrawGrid(memDC, rc);

    for (int y = 0; y < BoardSize; ++y) {
        for (int x = 0; x < BoardSize; ++x) {
            RECT cell;
            cell.left = rc->left + x * cellW;
            cell.top = rc->top + y * cellH;
            cell.right = cell.left + cellW;
            cell.bottom = cell.top + cellH;
            if (boardDynamic[y][x] == 1) DrawX(memDC, cell);
            else if (boardDynamic[y][x] == 2) DrawO(memDC, cell);
        }
    }

    if (gameOver) {
        HBRUSH br2 = CreateSolidBrush(RGB(220,220,220));
        RECT overlay = *rc;
        FillRect(memDC, &overlay, br2);
        DeleteObject(br2);

        const char* msg = NULL;
        if (winner == 1) msg = "X wins! (R = restart)";
        else if (winner == 2) msg = "O wins! (R = restart)";
        else if (winner == 3) msg = "Draw! (R = restart)";
        else msg = "Game Over (R = restart)";

        SetBkMode(memDC, TRANSPARENT);
        HFONT hFont = CreateFont(24,0,0,0,FW_BOLD,0,0,0,ANSI_CHARSET,OUT_DEFAULT_PRECIS,
                                 CLIP_DEFAULT_PRECIS, PROOF_QUALITY, DEFAULT_PITCH | FF_SWISS, "Arial");
        HFONT hOldFont = (HFONT)SelectObject(memDC, hFont);

        SIZE sz;
        GetTextExtentPoint32(memDC, msg, lstrlen(msg), &sz);
        int tx = rc->left + (w - sz.cx) / 2;
        int ty = rc->top + (h - sz.cy) / 2;
        SetTextColor(memDC, RGB(0,0,0));
        TextOut(memDC, tx, ty, msg, lstrlen(msg));

        SelectObject(memDC, hOldFont);
        DeleteObject(hFont);
    }

    BitBlt(hdc, rc->left, rc->top, w, h, memDC, 0, 0, SRCCOPY);

    SelectObject(memDC, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDC);
}

// ===================== Window Proc =====================

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
    case WM_CREATE:
        ResetGame();
        return 0;

    case WM_LBUTTONDOWN:
        if (!gameOver) {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            RECT rc;
            GetClientRect(hwnd, &rc);
            int w = rc.right - rc.left;
            int h = rc.bottom - rc.top;
            int cellW = w / BoardSize;
            int cellH = h / BoardSize;
            int cx = x / cellW;
            int cy = y / cellH;
            if (cx >= 0 && cx < BoardSize && cy >= 0 && cy < BoardSize) {
                if (boardDynamic[cy][cx] == 0) {
                    boardDynamic[cy][cx] = currentPlayer;
                    int res = CheckWinner();
                    if (res != 0) {
                        gameOver = TRUE;
                        winner = res;
                    } else {
                        currentPlayer = (currentPlayer == 1) ? 2 : 1;
                    }
                    InvalidateRect(hwnd, NULL, TRUE);
                }
            }
        }
        return 0;

    case WM_KEYDOWN:
        if (wParam == 'R') {
            ResetGame();
            InvalidateRect(hwnd, NULL, TRUE);
        } else if (wParam == VK_ESCAPE) {
            PostMessage(hwnd, WM_CLOSE, 0, 0);
        }
        return 0;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case ID_MENU_SIZE_3: BoardSize=3; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_SIZE_4: BoardSize=4; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_SIZE_5: BoardSize=5; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_SIZE_6: BoardSize=6; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_SIZE_7: BoardSize=7; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_SIZE_8: BoardSize=8; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_SIZE_9: BoardSize=9; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_SIZE_10: BoardSize=10; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_WIN_3: WinLength=3; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_WIN_4: WinLength=4; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        case ID_MENU_WIN_5: WinLength=5; ResetGame(); InvalidateRect(hwnd,NULL,TRUE); break;
        }
        return 0;

    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        RECT rc;
        GetClientRect(hwnd, &rc);
        PaintBoard(hdc, &rc);
        EndPaint(hwnd, &ps);
    }
        return 0;

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProc(hwnd, msg, wParam, lParam);
}

// ===================== WinMain =====================

int PASCAL WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    WNDCLASS wc;
    HWND hwnd;
    MSG Msg;

    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIcon(NULL, IDI_APPLICATION);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW+1);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = g_szClassName;

    if (!RegisterClass(&wc)) {
        MessageBox(NULL, "Failed to register window class", "Error", MB_ICONERROR);
        return 0;
    }

    HMENU hMenu = CreateMenu();
    HMENU hSize = CreatePopupMenu();
    HMENU hWin = CreatePopupMenu();
    AppendMenu(hSize, MF_STRING, ID_MENU_SIZE_3, "Board 3 x 3");
    AppendMenu(hSize, MF_STRING, ID_MENU_SIZE_4, "Board 4 x 4");
    AppendMenu(hSize, MF_STRING, ID_MENU_SIZE_5, "Board 5 x 5");
    AppendMenu(hSize, MF_STRING, ID_MENU_SIZE_6, "Board 6 x 6");
    AppendMenu(hSize, MF_STRING, ID_MENU_SIZE_7, "Board 7 x 7");
    AppendMenu(hSize, MF_STRING, ID_MENU_SIZE_8, "Board 8 x 8");
    AppendMenu(hSize, MF_STRING, ID_MENU_SIZE_9, "Board 9 x 9");
    AppendMenu(hSize, MF_STRING, ID_MENU_SIZE_10, "Board 10 x 10");
    AppendMenu(hWin, MF_STRING, ID_MENU_WIN_3, "Win Length = 3");
    AppendMenu(hWin, MF_STRING, ID_MENU_WIN_4, "Win Length = 4");
    AppendMenu(hWin, MF_STRING, ID_MENU_WIN_5, "Win Length = 5");
    AppendMenu(hMenu, MF_POPUP, (UINT)hSize, "Board Size");
    AppendMenu(hMenu, MF_POPUP, (UINT)hWin, "Win Rule");

    hwnd = CreateWindow(
        g_szClassName,
        "XO",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, WINDOW_WIDTH, WINDOW_HEIGHT,
        NULL,
        hMenu,
        hInstance, NULL);

    if (!hwnd) {
        MessageBox(NULL, "Window creation failed", "Error", MB_ICONERROR);
        return 0;
    }

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    while (GetMessage(&Msg, NULL, 0, 0) > 0) {
        TranslateMessage(&Msg);
        DispatchMessage(&Msg);
    }
    return (int)Msg.wParam;
}
