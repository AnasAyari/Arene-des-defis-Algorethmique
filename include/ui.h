#ifndef UI_H
#define UI_H

#include "common.h"

// UI Component IDs
#define ID_BTN_COMPTE_BON    1001
#define ID_BTN_MASTERMIND    1002
#define ID_BTN_ROBOT         1003
#define ID_BTN_SORTING       1004
#define ID_BTN_MAZE          1005
#define ID_BTN_SCORES        1006
#define ID_BTN_BACK          1007
#define ID_BTN_SUBMIT        1008
#define ID_BTN_RESET         1009
#define ID_BTN_SOLVE         1010
#define ID_EDIT_INPUT        1011
#define ID_EDIT_USERNAME     1012
#define ID_BTN_START         1013

// UI Functions
void CreateMainMenu(HWND hwnd);
void DestroyAllControls();
void ShowMainMenu(HWND hwnd);
void ShowScoresScreen(HWND hwnd);
void ShowUsernameScreen(HWND hwnd);
void PaintMainMenu(HDC hdc);
void PaintScoresScreen(HDC hdc);
void PaintUsernameScreen(HDC hdc);

// Helper function to draw styled buttons
void DrawStyledButton(HDC hdc, RECT rect, const char* text, COLORREF color, bool isHovered);

#endif // UI_H
