#include "../include/sorting.h"
#include "../include/ui.h"

SortingState g_sorting = {0};

// generate random array
static void GenerateArray() {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        g_sorting.array[i] = rand() % 90 + 10; // 10-99
        g_sorting.originalArray[i] = g_sorting.array[i];
    }
}

// init challenge
void InitSorting(HWND hwnd) {
    DestroyAllControls();
    
    // Initialize state
    memset(&g_sorting, 0, sizeof(SortingState));
    GenerateArray();
    g_sorting.maxSwaps = 50;
    g_sorting.selectedIndex = -1;
}

// handle click
void HandleSortingClick(int x, int y) {
    int barWidth = 60;
    int barSpacing = 20;
    int startX = 100;
    int baseY = 450;
    
    if (y < 150 || y > baseY) return;
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int barX = startX + i * (barWidth + barSpacing);
        if (x >= barX && x <= barX + barWidth) {
            if (g_sorting.selectedIndex == -1) {
                g_sorting.selectedIndex = i;
            } else if (g_sorting.selectedIndex != i) {
                SwapElements(g_sorting.selectedIndex, i);
                g_sorting.selectedIndex = -1;
                CheckSorted();
            } else {
                g_sorting.selectedIndex = -1;
            }
            break;
        }
    }
}

// swap elements
void SwapElements(int index1, int index2) {
    if (g_sorting.sorted) return;
    
    int temp = g_sorting.array[index1];
    g_sorting.array[index1] = g_sorting.array[index2];
    g_sorting.array[index2] = temp;
    
    g_sorting.swapCount++;
    g_sorting.comparisonCount++;
    
    if (g_sorting.swapCount >= g_sorting.maxSwaps) {
        MessageBox(g_appState.mainWindow, 
                   "Swap limit reached! Try again.", 
                   "Limit", MB_OK | MB_ICONWARNING);
        g_sorting.sorted = true; // End game
    }
}

// check if sorted
void CheckSorted() {
    bool isSorted = true;
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        if (g_sorting.array[i] > g_sorting.array[i + 1]) {
            isSorted = false;
            break;
        }
    }
    
    if (isSorted && !g_sorting.sorted) {
        g_sorting.sorted = true;
        
        int timeElapsed = (int)difftime(time(NULL), g_appState.challengeStartTime);
        int points = 20 + (g_sorting.maxSwaps - g_sorting.swapCount) * 2;
        if (timeElapsed < 60) points += 20;
        if (g_sorting.swapCount <= ARRAY_SIZE) points += 30; // Efficient bonus
        
        CompleteChallenge(CHALLENGE_SORTING, timeElapsed, g_sorting.swapCount, true);
        
        char msg[100];
        sprintf(msg, "Congratulations! Sorted in %d swaps and %d comparisons!", 
                g_sorting.swapCount, g_sorting.comparisonCount);
        MessageBox(g_appState.mainWindow, msg, "Success", MB_OK | MB_ICONINFORMATION);
    }
}

// reset
void ResetSorting() {
    memcpy(g_sorting.array, g_sorting.originalArray, sizeof(g_sorting.array));
    g_sorting.swapCount = 0;
    g_sorting.comparisonCount = 0;
    g_sorting.sorted = false;
    g_sorting.selectedIndex = -1;
}

// paint challenge
void PaintSorting(HDC hdc) {
    // Premium dark gradient background
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 22 + (i * 13 / WINDOW_HEIGHT);
        int g = 17 + (i * 23 / WINDOW_HEIGHT);
        int b = 20 + (i * 38 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // Header panel with orange theme
    RECT headerBox = {50, 15, 950, 78};
    for (int i = 3; i >= 0; i--) {
        RECT glowRect = {headerBox.left - i, headerBox.top - i, 
                         headerBox.right + i, headerBox.bottom + i};
        HPEN glowPen = CreatePen(PS_SOLID, 1, RGB(243 - i * 18, 156 - i * 20, 18 - i * 3));
        HPEN oldPen = (HPEN)SelectObject(hdc, glowPen);
        HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
        SelectObject(hdc, nullBrush);
        RoundRect(hdc, glowRect.left, glowRect.top, glowRect.right, glowRect.bottom, 15, 15);
        SelectObject(hdc, oldPen);
        DeleteObject(glowPen);
    }
    
    HBRUSH headerBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &headerBox, headerBrush);
    DeleteObject(headerBrush);
    
    // Title with glow
    HFONT titleFont = CreateFont(35, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    SetBkMode(hdc, TRANSPARENT);
    
    RECT titleRect = {50, 28, 950, 63};
    SetTextColor(hdc, RGB(243, 156, 18));
    DrawText(hdc, "SORT MASTER", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SetTextColor(hdc, RGB(236, 240, 241));
    titleRect.top += 1; titleRect.bottom += 1;
    DrawText(hdc, "SORT MASTER", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // Instructions banner
    RECT instrBanner = {200, 93, 800, 118};
    HBRUSH instrBrush = CreateSolidBrush(RGB(211, 84, 0));
    FillRect(hdc, &instrBanner, instrBrush);
    DeleteObject(instrBrush);
    
    HFONT instrFont = CreateFont(13, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, instrFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "Click on two bars to swap them. Sort the array!", 
             -1, &instrBanner, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(instrFont);
    
    // Stats panel with premium styling
    RECT statsShadow = {195, 493, 810, 543};
    HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &statsShadow, shadowBrush);
    DeleteObject(shadowBrush);
    
    RECT statsPanelRect = {190, 488, 805, 538};
    HBRUSH statsBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &statsPanelRect, statsBrush);
    DeleteObject(statsBrush);
    
    HPEN statsPen = CreatePen(PS_SOLID, 2, RGB(243, 156, 18));
    HPEN oldPen = (HPEN)SelectObject(hdc, statsPen);
    RoundRect(hdc, statsPanelRect.left, statsPanelRect.top, statsPanelRect.right, statsPanelRect.bottom, 10, 10);
    SelectObject(hdc, oldPen);
    DeleteObject(statsPen);
    
    HFONT statsFont = CreateFont(17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, statsFont);
    
    char stats[200];
    sprintf(stats, "Swaps: %d / %d    Comparisons: %d", 
            g_sorting.swapCount, g_sorting.maxSwaps, g_sorting.comparisonCount);
    
    SetTextColor(hdc, RGB(189, 195, 199));
    DrawText(hdc, stats, -1, &statsPanelRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(statsFont);
    
    // Draw array as modern bars with shadows
    int barWidth = 60;
    int barSpacing = 20;
    int startX = 100;
    int baseY = 450;
    int maxHeight = 250;
    
    for (int i = 0; i < ARRAY_SIZE; i++) {
        int barX = startX + i * (barWidth + barSpacing);
        int barHeight = (g_sorting.array[i] * maxHeight) / 100;
        
        // Bar shadow
        RECT shadowRect = {barX + 4, baseY - barHeight + 4, barX + barWidth + 4, baseY + 4};
        HBRUSH barShadowBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &shadowRect, barShadowBrush);
        DeleteObject(barShadowBrush);
        
        RECT barRect = {barX, baseY - barHeight, barX + barWidth, baseY};
        
        // Premium color gradient
        COLORREF color;
        if (g_sorting.sorted) {
            color = RGB(46, 204, 113);
        } else if (i == g_sorting.selectedIndex) {
            color = RGB(243, 156, 18);
        } else {
            int val = g_sorting.array[i];
            color = RGB(52 + val, 73 + val / 2, 94 + val);
        }
        
        HBRUSH brush = CreateSolidBrush(color);
        FillRect(hdc, &barRect, brush);
        DeleteObject(brush);
        
        // Top glow effect
        for (int g = 0; g < 8; g++) {
            RECT glowLine = {barX, baseY - barHeight + g, barX + barWidth, baseY - barHeight + g + 1};
            int alpha = 255 - g * 25;
            COLORREF glowColor = RGB(
                min(255, GetRValue(color) + 30 - g * 3),
                min(255, GetGValue(color) + 30 - g * 3),
                min(255, GetBValue(color) + 30 - g * 3)
            );
            HBRUSH glowBrush = CreateSolidBrush(glowColor);
            FillRect(hdc, &glowLine, glowBrush);
            DeleteObject(glowBrush);
        }
        
        // Border
        HPEN borderPen = CreatePen(PS_SOLID, 2, RGB(44, 62, 80));
        oldPen = (HPEN)SelectObject(hdc, borderPen);
        SelectObject(hdc, GetStockObject(NULL_BRUSH));
        RoundRect(hdc, barRect.left, barRect.top, barRect.right, barRect.bottom, 8, 8);
        SelectObject(hdc, oldPen);
        DeleteObject(borderPen);
        
        // Value label with background
        char valueText[10];
        sprintf(valueText, "%d", g_sorting.array[i]);
        
        RECT valueBg = {barX + 10, baseY - barHeight - 30, barX + barWidth - 10, baseY - barHeight - 8};
        HBRUSH valueBgBrush = CreateSolidBrush(RGB(30, 39, 46));
        FillRect(hdc, &valueBg, valueBgBrush);
        DeleteObject(valueBgBrush);
        
        HPEN valueBorder = CreatePen(PS_SOLID, 1, RGB(243, 156, 18));
        oldPen = (HPEN)SelectObject(hdc, valueBorder);
        RoundRect(hdc, valueBg.left, valueBg.top, valueBg.right, valueBg.bottom, 5, 5);
        SelectObject(hdc, oldPen);
        DeleteObject(valueBorder);
        
        HFONT valueFont = CreateFont(14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, valueFont);
        SetTextColor(hdc, RGB(243, 156, 18));
        DrawText(hdc, valueText, -1, &valueBg, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(valueFont);
    }
    
    // Draw styled buttons
    RECT newArrayBtn = {100, 680, 250, 730};
    RECT backBtn = {1030, 680, 1180, 730};
    DrawStyledButton(hdc, newArrayBtn, "New Array", RGB(243, 156, 18), false);
    DrawStyledButton(hdc, backBtn, "Back to Menu", RGB(231, 76, 60), false);
}

// cleanup
void CleanupSorting() {
    memset(&g_sorting, 0, sizeof(SortingState));
}
