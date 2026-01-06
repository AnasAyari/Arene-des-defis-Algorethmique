#include "../include/ui.h"

// Destroy all child controls
void DestroyAllControls() {
    HWND child = GetWindow(g_appState.mainWindow, GW_CHILD);
    while (child) {
        HWND next = GetWindow(child, GW_HWNDNEXT);
        DestroyWindow(child);
        child = next;
    }
}

// Create and show main menu
void ShowMainMenu(HWND hwnd) {
    DestroyAllControls();
    
    // Title is painted, no controls for main menu buttons
    // We'll use custom painting
}

// Show scores screen
void ShowScoresScreen(HWND hwnd) {
    DestroyAllControls();
    
    // Create back button
    CreateWindow("BUTTON", "Back to Menu",
        WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
        50, 700, 150, 40,
        hwnd, (HMENU)ID_BTN_BACK, g_appState.hInstance, NULL);
    
    // Setup scroll bar for scores if needed
    SCROLLINFO si;
    si.cbSize = sizeof(si);
    si.fMask = SIF_RANGE | SIF_PAGE | SIF_POS;
    si.nMin = 0;
    si.nMax = g_appState.sessionCount > 10 ? g_appState.sessionCount - 1 : 0;
    si.nPage = 10;
    si.nPos = 0;
    SetScrollInfo(hwnd, SB_VERT, &si, TRUE);
    
    // Enable/disable scrollbar
    EnableScrollBar(hwnd, SB_VERT, g_appState.sessionCount > 10 ? ESB_ENABLE_BOTH : ESB_DISABLE_BOTH);
}

// Show username entry screen
void ShowUsernameScreen(HWND hwnd) {
    DestroyAllControls();
    g_appState.currentChallenge = CHALLENGE_NONE;
    InvalidateRect(hwnd, NULL, TRUE);
}

// Paint main menu
void PaintMainMenu(HDC hdc) {
    // Premium dark gradient background
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 15 + (i * 25 / WINDOW_HEIGHT);
        int g = 15 + (i * 35 / WINDOW_HEIGHT);
        int b = 25 + (i * 50 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // Decorative geometric patterns (top corners)
    HPEN accentPen = CreatePen(PS_SOLID, 2, RGB(52, 152, 219));
    HPEN oldPen = (HPEN)SelectObject(hdc, accentPen);
    for (int i = 0; i < 3; i++) {
        MoveToEx(hdc, 50 + i * 30, 20, NULL);
        LineTo(hdc, 80 + i * 30, 20);
        LineTo(hdc, 80 + i * 30, 50);
        
        MoveToEx(hdc, WINDOW_WIDTH - 80 - i * 30, 20, NULL);
        LineTo(hdc, WINDOW_WIDTH - 50 - i * 30, 20);
        LineTo(hdc, WINDOW_WIDTH - 50 - i * 30, 50);
    }
    SelectObject(hdc, oldPen);
    DeleteObject(accentPen);
    
    // Hero section with premium title
    RECT heroBox = {150, 35, 850, 120};
    HBRUSH heroBrush = CreateSolidBrush(RGB(20, 30, 48));
    FillRect(hdc, &heroBox, heroBrush);
    DeleteObject(heroBrush);
    
    // Title container border with neon effect
    for (int i = 0; i < 3; i++) {
        HPEN neonPen = CreatePen(PS_SOLID, 1, RGB(52 - i * 15, 152 - i * 30, 219 - i * 40));
        oldPen = (HPEN)SelectObject(hdc, neonPen);
        RECT neonRect = {heroBox.left - i, heroBox.top - i, heroBox.right + i, heroBox.bottom + i};
        HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
        SelectObject(hdc, nullBrush);
        RoundRect(hdc, neonRect.left, neonRect.top, neonRect.right, neonRect.bottom, 20, 20);
        SelectObject(hdc, oldPen);
        DeleteObject(neonPen);
    }
    
    // Title with premium typography
    HFONT titleFont = CreateFont(52, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    
    // Title glow effect
    SetBkMode(hdc, TRANSPARENT);
    for (int blur = 3; blur > 0; blur--) {
        RECT glowRect = {150 - blur, 50 - blur, 850 + blur, 100 + blur};
        SetTextColor(hdc, RGB(52, 152, 219));
        DrawText(hdc, APP_TITLE, -1, &glowRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    
    // Main title
    RECT titleRect = {150, 50, 850, 100};
    SetTextColor(hdc, RGB(236, 240, 241));
    DrawText(hdc, APP_TITLE, -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // Subtitle banner
    RECT subBanner = {200, 130, 800, 158};
    HBRUSH subBrush = CreateSolidBrush(RGB(52, 152, 219));
    FillRect(hdc, &subBanner, subBrush);
    DeleteObject(subBrush);
    
    HFONT subFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, subFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "SELECT YOUR CHALLENGE", -1, &subBanner, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(subFont);
    
    // Premium challenge cards with depth
    COLORREF primaryColors[] = {
        RGB(52, 152, 219),   // Bright Blue
        RGB(231, 76, 60),    // Vibrant Red
        RGB(46, 204, 113),   // Emerald Green
        RGB(243, 156, 18),   // Sunflower
        RGB(155, 89, 182)    // Purple
    };
    
    COLORREF accentColors[] = {
        RGB(41, 128, 185),
        RGB(192, 57, 43),
        RGB(39, 174, 96),
        RGB(211, 84, 0),
        RGB(142, 68, 173)
    };
    
    const char* titles[] = {
        "NUMBER TARGET",
        "CODE BREAKER",
        "ROBOT PATHFINDING",
        "SORT MASTER",
        "LABYRINTH ESCAPE"
    };
    
    const char* descriptions[] = {
        "Solve complex calculations",
        "Crack the 5-digit code",
        "Navigate optimal paths",
        "Master sorting algorithms",
        "Explore maze algorithms"
    };
    
    const char* difficulty[] = {"HARD", "MEDIUM", "MEDIUM", "EASY", "HARD"};
    
    int cardW = 280;
    int cardH = 130;
    int grid2Cols[] = {180, 540, 180, 540, 360};
    int grid2Rows[] = {180, 180, 340, 340, 500};
    
    HFONT cardTitleFont = CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT cardDescFont = CreateFont(13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT diffFont = CreateFont(11, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    
    for (int i = 0; i < 5; i++) {
        int x = grid2Cols[i];
        int y = grid2Rows[i];
        int w = (i == 4) ? cardW * 2 + 80 : cardW;
        
        // Multi-layer shadow for depth
        for (int s = 8; s >= 0; s -= 2) {
            RECT shadowRect = {x + s, y + s, x + w + s, y + cardH + s};
            int shadowAlpha = 30 - s * 3;
            HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
            FillRect(hdc, &shadowRect, shadowBrush);
            DeleteObject(shadowBrush);
        }
        
        // Card base
        RECT cardRect = {x, y, x + w, y + cardH};
        HBRUSH cardBrush = CreateSolidBrush(RGB(30, 39, 46));
        FillRect(hdc, &cardRect, cardBrush);
        DeleteObject(cardBrush);
        
        // Accent bar (left side)
        RECT accentBar = {x, y, x + 8, y + cardH};
        HBRUSH accentBrush = CreateSolidBrush(primaryColors[i]);
        FillRect(hdc, &accentBar, accentBrush);
        DeleteObject(accentBrush);
        
        // Top gradient strip
        for (int j = 0; j < 35; j++) {
            int r = (primaryColors[i] & 0xFF) - j * 2;
            int g = ((primaryColors[i] >> 8) & 0xFF) - j * 2;
            int b = ((primaryColors[i] >> 16) & 0xFF) - j * 2;
            HBRUSH stripBrush = CreateSolidBrush(RGB(r > 0 ? r : 0, g > 0 ? g : 0, b > 0 ? b : 0));
            RECT strip = {x + 8, y + j, x + w, y + j + 1};
            FillRect(hdc, &strip, stripBrush);
            DeleteObject(stripBrush);
        }
        
        // Card border
        HPEN borderPen = CreatePen(PS_SOLID, 2, primaryColors[i]);
        oldPen = (HPEN)SelectObject(hdc, borderPen);
        HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
        SelectObject(hdc, nullBrush);
        RoundRect(hdc, x, y, x + w, y + cardH, 12, 12);
        SelectObject(hdc, oldPen);
        DeleteObject(borderPen);
        
        // Title
        RECT titleRect = {x + 20, y + 12, x + w - 20, y + 38};
        SelectObject(hdc, cardTitleFont);
        SetTextColor(hdc, RGB(255, 255, 255));
        DrawText(hdc, titles[i], -1, &titleRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        
        // Description
        RECT descRect = {x + 20, y + 44, x + w - 20, y + 70};
        SelectObject(hdc, cardDescFont);
        SetTextColor(hdc, RGB(189, 195, 199));
        DrawText(hdc, descriptions[i], -1, &descRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        
        // Difficulty badge
        RECT badgeRect = {x + 20, y + 85, x + 90, y + 108};
        HBRUSH badgeBrush = CreateSolidBrush(accentColors[i]);
        FillRect(hdc, &badgeRect, badgeBrush);
        DeleteObject(badgeBrush);
        
        HPEN badgePen = CreatePen(PS_SOLID, 1, primaryColors[i]);
        oldPen = (HPEN)SelectObject(hdc, badgePen);
        RoundRect(hdc, badgeRect.left, badgeRect.top, badgeRect.right, badgeRect.bottom, 5, 5);
        SelectObject(hdc, oldPen);
        DeleteObject(badgePen);
        
        SelectObject(hdc, diffFont);
        SetTextColor(hdc, RGB(255, 255, 255));
        DrawText(hdc, difficulty[i], -1, &badgeRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        
        // Play indicator
        RECT playRect = {x + w - 60, y + 85, x + w - 20, y + 108};
        
        // Check if this game is completed
        bool isCompleted = g_appState.currentSession.gameScores[i + 1].completed;
        
        if (isCompleted) {
            // Show checkmark instead of GO
            HBRUSH completeBrush = CreateSolidBrush(RGB(46, 204, 113));
            FillRect(hdc, &playRect, completeBrush);
            DeleteObject(completeBrush);
            RoundRect(hdc, playRect.left, playRect.top, playRect.right, playRect.bottom, 8, 8);
            
            SetTextColor(hdc, RGB(255, 255, 255));
            SelectObject(hdc, diffFont);
            DrawText(hdc, "OK", -1, &playRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            
            // Show score next to it
            char scoreText[20];
            sprintf(scoreText, "%d pts", g_appState.currentSession.gameScores[i + 1].points);
            RECT scoreRect = {x + w - 145, y + 85, x + w - 65, y + 108};
            SetTextColor(hdc, RGB(46, 204, 113));
            DrawText(hdc, scoreText, -1, &scoreRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        } else {
            HBRUSH playBrush = CreateSolidBrush(primaryColors[i]);
            FillRect(hdc, &playRect, playBrush);
            DeleteObject(playBrush);
            RoundRect(hdc, playRect.left, playRect.top, playRect.right, playRect.bottom, 8, 8);
            
            SetTextColor(hdc, RGB(255, 255, 255));
            DrawText(hdc, "GO", -1, &playRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        }
    }
    
    DeleteObject(cardTitleFont);
    DeleteObject(cardDescFont);
    DeleteObject(diffFont);
    
    // Leaderboard special card
    RECT leaderShadow = {640, 648, 920, 678};
    HBRUSH lshadow = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &leaderShadow, lshadow);
    DeleteObject(lshadow);
    
    RECT leaderRect = {635, 643, 915, 673};
    
    // Only enable if all games completed
    if (g_appState.allGamesCompleted) {
        HBRUSH leaderBrush = CreateSolidBrush(RGB(241, 196, 15));
        FillRect(hdc, &leaderRect, leaderBrush);
        DeleteObject(leaderBrush);
        
        HPEN leaderPen = CreatePen(PS_SOLID, 3, RGB(243, 156, 18));
        oldPen = (HPEN)SelectObject(hdc, leaderPen);
        RoundRect(hdc, leaderRect.left, leaderRect.top, leaderRect.right, leaderRect.bottom, 10, 10);
        SelectObject(hdc, oldPen);
        DeleteObject(leaderPen);
        
        HFONT leaderFont = CreateFont(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, leaderFont);
        SetTextColor(hdc, RGB(44, 62, 80));
        DrawText(hdc, "VIEW LEADERBOARD", -1, &leaderRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(leaderFont);
    } else {
        // Grayed out
        HBRUSH leaderBrush = CreateSolidBrush(RGB(127, 140, 141));
        FillRect(hdc, &leaderRect, leaderBrush);
        DeleteObject(leaderBrush);
        
        HPEN leaderPen = CreatePen(PS_SOLID, 3, RGB(100, 100, 100));
        oldPen = (HPEN)SelectObject(hdc, leaderPen);
        RoundRect(hdc, leaderRect.left, leaderRect.top, leaderRect.right, leaderRect.bottom, 10, 10);
        SelectObject(hdc, oldPen);
        DeleteObject(leaderPen);
        
        HFONT leaderFont = CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, leaderFont);
        SetTextColor(hdc, RGB(60, 60, 60));
        DrawText(hdc, "Complete all games first", -1, &leaderRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(leaderFont);
    }
    
    // Footer with version
    HFONT footerFont = CreateFont(11, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, footerFont);
    SetTextColor(hdc, RGB(127, 140, 141));
    TextOut(hdc, 50, WINDOW_HEIGHT - 25, "Algorithmic Arena v1.0", 22);
    TextOut(hdc, WINDOW_WIDTH - 200, WINDOW_HEIGHT - 25, "Click any card to start", 23);
    DeleteObject(footerFont);
}

// Paint scores screen
void PaintScoresScreen(HDC hdc) {
    // Dark premium gradient
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 20 + (i * 20 / WINDOW_HEIGHT);
        int g = 30 + (i * 32 / WINDOW_HEIGHT);
        int b = 48 + (i * 27 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // Premium header panel
    RECT headerPanel = {50, 20, WINDOW_WIDTH - 50, 100};
    for (int i = 0; i < 5; i++) {
        HBRUSH headerBrush = CreateSolidBrush(RGB(44 - i * 2, 62 - i * 3, 80 - i * 4));
        RECT headerLayer = {headerPanel.left - i, headerPanel.top - i, headerPanel.right + i, headerPanel.bottom + i};
        FillRect(hdc, &headerLayer, headerBrush);
        DeleteObject(headerBrush);
    }
    
    // Gold accent borders
    HPEN goldPen = CreatePen(PS_SOLID, 3, RGB(241, 196, 15));
    HPEN oldPen = (HPEN)SelectObject(hdc, goldPen);
    HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
    SelectObject(hdc, nullBrush);
    RoundRect(hdc, headerPanel.left, headerPanel.top, headerPanel.right, headerPanel.bottom, 15, 15);
    SelectObject(hdc, oldPen);
    DeleteObject(goldPen);
    
    // Trophy icon (simplified geometric)
    HBRUSH trophyBrush = CreateSolidBrush(RGB(241, 196, 15));
    RECT trophy = {90, 45, 120, 75};
    FillRect(hdc, &trophy, trophyBrush);
    RECT trophyTop = {85, 35, 125, 45};
    FillRect(hdc, &trophyTop, trophyBrush);
    RECT trophyBase = {95, 75, 115, 85};
    FillRect(hdc, &trophyBase, trophyBrush);
    DeleteObject(trophyBrush);
    
    // Title with glow
    HFONT titleFont = CreateFont(44, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    
    SetBkMode(hdc, TRANSPARENT);
    RECT titleRect = {150, 35, WINDOW_WIDTH - 50, 85};
    for (int blur = 2; blur > 0; blur--) {
        RECT glowRect = {titleRect.left - blur, titleRect.top - blur, titleRect.right + blur, titleRect.bottom + blur};
        SetTextColor(hdc, RGB(241, 196, 15));
        DrawText(hdc, "HALL OF FAME", -1, &glowRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    }
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "HALL OF FAME", -1, &titleRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // Stats cards
    RECT statsPanel = {50, 115, WINDOW_WIDTH - 50, 180};
    HBRUSH statsBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &statsPanel, statsBrush);
    DeleteObject(statsBrush);
    
    HPEN statsPen = CreatePen(PS_SOLID, 2, RGB(52, 152, 219));
    oldPen = (HPEN)SelectObject(hdc, statsPen);
    RoundRect(hdc, statsPanel.left, statsPanel.top, statsPanel.right, statsPanel.bottom, 12, 12);
    SelectObject(hdc, oldPen);
    DeleteObject(statsPen);
    
    HFONT statsLabelFont = CreateFont(13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT statsValueFont = CreateFont(26, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    
    const char* statLabels[] = {"TOTAL SCORES", "TOP PLAYER", "HIGHEST SCORE"};
    COLORREF statColors[] = {RGB(52, 152, 219), RGB(46, 204, 113), RGB(241, 196, 15)};
    
    for (int i = 0; i < 3; i++) {
        int statX = 80 + i * 300;
        
        SelectObject(hdc, statsLabelFont);
        SetTextColor(hdc, RGB(149, 165, 166));
        TextOut(hdc, statX, 128, statLabels[i], strlen(statLabels[i]));
        
        SelectObject(hdc, statsValueFont);
        SetTextColor(hdc, statColors[i]);
        char value[20];
        if (i == 0) sprintf(value, "%d", g_appState.sessionCount);
        else if (i == 1) sprintf(value, "%s", g_appState.sessionCount > 0 ? g_appState.sessions[0].username : "---");
        else sprintf(value, "%d", g_appState.sessionCount > 0 ? g_appState.sessions[0].totalScore : 0);
        TextOut(hdc, statX, 148, value, strlen(value));
    }
    DeleteObject(statsLabelFont);
    DeleteObject(statsValueFont);
    
    // Modern table
    RECT tableContainer = {50, 200, WINDOW_WIDTH - 50, 630};
    
    // Table shadow layers
    for (int s = 5; s >= 0; s--) {
        RECT shadow = {tableContainer.left + s, tableContainer.top + s, 
                       tableContainer.right + s, tableContainer.bottom + s};
        HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &shadow, shadowBrush);
        DeleteObject(shadowBrush);
    }
    
    // Table base
    HBRUSH tableBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &tableContainer, tableBrush);
    DeleteObject(tableBrush);
    
    HPEN tablePen = CreatePen(PS_SOLID, 2, RGB(52, 152, 219));
    oldPen = (HPEN)SelectObject(hdc, tablePen);
    RoundRect(hdc, tableContainer.left, tableContainer.top, tableContainer.right, tableContainer.bottom, 12, 12);
    SelectObject(hdc, oldPen);
    DeleteObject(tablePen);
    
    // Table header
    HFONT headerFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, headerFont);
    
    int tableX = 80;
    int tableY = 225;
    int rowHeight = 40;
    
    // Header row
    RECT headerRow = {tableContainer.left, tableY - 15, tableContainer.right, tableY + 25};
    for (int i = 0; i < 40; i++) {
        int r = 52 + i;
        int g = 152 - i;
        int b = 219 - i;
        HBRUSH hBrush = CreateSolidBrush(RGB(r, g, b));
        RECT hLine = {headerRow.left, headerRow.top + i, headerRow.right, headerRow.top + i + 1};
        FillRect(hdc, &hLine, hBrush);
        DeleteObject(hBrush);
    }
    
    // Headers
    SetTextColor(hdc, RGB(255, 255, 255));
    TextOut(hdc, tableX, tableY, "#", 1);
    TextOut(hdc, tableX + 70, tableY, "PLAYER", 6);
    TextOut(hdc, tableX + 260, tableY, "TOTAL", 5);
    TextOut(hdc, tableX + 380, tableY, "G1", 2);
    TextOut(hdc, tableX + 450, tableY, "G2", 2);
    TextOut(hdc, tableX + 520, tableY, "G3", 2);
    TextOut(hdc, tableX + 590, tableY, "G4", 2);
    TextOut(hdc, tableX + 660, tableY, "G5", 2);
    
    SelectObject(hdc, oldFont);
    DeleteObject(headerFont);
    
    // Scores data with modern styling
    const char* challengeNames[] = {"", "NUMBER TARGET", "CODE BREAKER", "PATHFINDING", "SORT MASTER", "LABYRINTH"};
    COLORREF rankColors[] = {
        RGB(241, 196, 15),  // Gold
        RGB(192, 192, 192), // Silver
        RGB(205, 127, 50)   // Bronze
    };
    
    HFONT normalFont = CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT boldFont = CreateFont(15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    
    // Get scroll position
    SCROLLINFO si;
    si.cbSize = sizeof(si);
    si.fMask = SIF_POS;
    GetScrollInfo(g_appState.mainWindow, SB_VERT, &si);
    int scrollPos = si.nPos;
    
    int maxRows = (g_appState.sessionCount - scrollPos < 10) ? g_appState.sessionCount - scrollPos : 10;
    
    for (int i = 0; i < maxRows; i++) {
        int scoreIdx = scrollPos + i;
        int y = tableY + 50 + i * rowHeight;
        char buffer[256];
        
        // Row background with hover-like effect for top 3
        RECT rowRect = {tableContainer.left + 10, y - 12, tableContainer.right - 10, y + 28};
        if (scoreIdx < 3) {
            HBRUSH topBrush = CreateSolidBrush(RGB(40 + scoreIdx * 5, 49 + scoreIdx * 5, 56 + scoreIdx * 5));
            FillRect(hdc, &rowRect, topBrush);
            DeleteObject(topBrush);
            
            HPEN topPen = CreatePen(PS_SOLID, 2, rankColors[scoreIdx]);
            oldPen = (HPEN)SelectObject(hdc, topPen);
            RoundRect(hdc, rowRect.left, rowRect.top, rowRect.right, rowRect.bottom, 8, 8);
            SelectObject(hdc, oldPen);
            DeleteObject(topPen);
        }
        
        // Rank with medal for top 3
        if (scoreIdx < 3) {
            RECT medalRect = {tableX - 5, y - 8, tableX + 25, y + 22};
            HBRUSH medalBrush = CreateSolidBrush(rankColors[scoreIdx]);
            FillRect(hdc, &medalRect, medalBrush);
            DeleteObject(medalBrush);
            
            HPEN medalPen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
            oldPen = (HPEN)SelectObject(hdc, medalPen);
            Ellipse(hdc, medalRect.left, medalRect.top, medalRect.right, medalRect.bottom);
            SelectObject(hdc, oldPen);
            DeleteObject(medalPen);
            
            SelectObject(hdc, boldFont);
            sprintf(buffer, "%d", scoreIdx + 1);
            RECT rankTextRect = {tableX - 5, y - 8, tableX + 25, y + 22};
            SetTextColor(hdc, RGB(44, 62, 80));
            DrawText(hdc, buffer, -1, &rankTextRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        } else {
            SelectObject(hdc, normalFont);
            sprintf(buffer, "%d", scoreIdx + 1);
            SetTextColor(hdc, RGB(149, 165, 166));
            TextOut(hdc, tableX + 5, y, buffer, strlen(buffer));
        }
        
        // Player name
        SelectObject(hdc, scoreIdx < 3 ? boldFont : normalFont);
        SetTextColor(hdc, scoreIdx < 3 ? RGB(236, 240, 241) : RGB(189, 195, 199));
        TextOut(hdc, tableX + 70, y, g_appState.sessions[scoreIdx].username, strlen(g_appState.sessions[scoreIdx].username));
        
        // Total score display
        sprintf(buffer, "%d", g_appState.sessions[scoreIdx].totalScore);
        SelectObject(hdc, boldFont);
        SetTextColor(hdc, scoreIdx < 3 ? RGB(241, 196, 15) : RGB(52, 152, 219));
        TextOut(hdc, tableX + 260, y, buffer, strlen(buffer));
        
        // Show individual game scores
        int gx = tableX + 380;
        SelectObject(hdc, normalFont);
        SetTextColor(hdc, scoreIdx < 3 ? RGB(236, 240, 241) : RGB(189, 195, 199));
        for (int g = 1; g <= 5; g++) {
            if (g_appState.sessions[scoreIdx].gameScores[g].completed) {
                sprintf(buffer, "%d", g_appState.sessions[scoreIdx].gameScores[g].points);
                TextOut(hdc, gx, y, buffer, strlen(buffer));
            } else {
                TextOut(hdc, gx, y, "-", 1);
            }
            gx += 70;
        }
        
        // Skip old challenge display code
        int challengeIdx = 0;
        RECT challengeBox = {tableX + 255, y - 6, tableX + 270, y + 18};
        COLORREF challengeColor = RGB(52, 152, 219);
        if (challengeIdx == 1) challengeColor = RGB(52, 152, 219);
        else if (challengeIdx == 2) challengeColor = RGB(231, 76, 60);
        else if (challengeIdx == 3) challengeColor = RGB(46, 204, 113);
        else if (challengeIdx == 4) challengeColor = RGB(243, 156, 18);
        else if (challengeIdx == 5) challengeColor = RGB(155, 89, 182);
        
        HBRUSH cBrush = CreateSolidBrush(challengeColor);
        FillRect(hdc, &challengeBox, cBrush);
        DeleteObject(cBrush);
        RoundRect(hdc, challengeBox.left, challengeBox.top, challengeBox.right, challengeBox.bottom, 4, 4);
        
        // Note: challengeIdx set to 0 above, skip old display
    }
    
    DeleteObject(normalFont);
    DeleteObject(boldFont);
    
    if (g_appState.sessionCount == 0) {
        RECT noScoresRect = {tableContainer.left, 350, tableContainer.right, 420};
        HFONT emptyFont = CreateFont(24, 0, 0, 0, FW_NORMAL, TRUE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, emptyFont);
        SetTextColor(hdc, RGB(127, 140, 141));
        DrawText(hdc, "No scores recorded yet", -1, &noScoresRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        
        RECT tipRect = {tableContainer.left, 430, tableContainer.right, 460};
        HFONT tipFont = CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, tipFont);
        SetTextColor(hdc, RGB(149, 165, 166));
        DrawText(hdc, "Complete challenges to appear on the leaderboard!", -1, &tipRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(emptyFont);
        DeleteObject(tipFont);
    }
}

// Paint username entry screen
void PaintUsernameScreen(HDC hdc) {
    // Premium dark gradient background
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 15 + (i * 25 / WINDOW_HEIGHT);
        int g = 15 + (i * 35 / WINDOW_HEIGHT);
        int b = 25 + (i * 50 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // Welcome panel with glow
    RECT welcomeBox = {200, 150, 800, 250};
    for (int i = 3; i >= 0; i--) {
        RECT glowRect = {welcomeBox.left - i, welcomeBox.top - i, 
                         welcomeBox.right + i, welcomeBox.bottom + i};
        HPEN glowPen = CreatePen(PS_SOLID, 1, RGB(52 - i * 10, 152 - i * 20, 219 - i * 30));
        HPEN oldPen = (HPEN)SelectObject(hdc, glowPen);
        HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
        SelectObject(hdc, nullBrush);
        RoundRect(hdc, glowRect.left, glowRect.top, glowRect.right, glowRect.bottom, 15, 15);
        SelectObject(hdc, oldPen);
        DeleteObject(glowPen);
    }
    
    HBRUSH welcomeBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &welcomeBox, welcomeBrush);
    DeleteObject(welcomeBrush);
    
    // Title with glow
    HFONT titleFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    SetBkMode(hdc, TRANSPARENT);
    
    for (int blur = 2; blur > 0; blur--) {
        RECT glowRect = {200 - blur, 170 - blur, 800 + blur, 230 + blur};
        SetTextColor(hdc, RGB(52, 152, 219));
        DrawText(hdc, "WELCOME", -1, &glowRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    
    RECT titleRect = {200, 170, 800, 230};
    SetTextColor(hdc, RGB(236, 240, 241));
    DrawText(hdc, "WELCOME", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // Input panel with shadow
    RECT inputShadow = {255, 315, 750, 365};
    HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &inputShadow, shadowBrush);
    DeleteObject(shadowBrush);
    
    RECT inputPanel = {250, 310, 745, 360};
    HBRUSH inputBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &inputPanel, inputBrush);
    DeleteObject(inputBrush);
    
    HPEN inputPen = CreatePen(PS_SOLID, 2, RGB(52, 152, 219));
    HPEN oldPen = (HPEN)SelectObject(hdc, inputPen);
    RoundRect(hdc, inputPanel.left, inputPanel.top, inputPanel.right, inputPanel.bottom, 10, 10);
    SelectObject(hdc, oldPen);
    DeleteObject(inputPen);
    
    // Label
    RECT labelRect = {250, 270, 750, 300};
    HFONT labelFont = CreateFont(20, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, labelFont);
    SetTextColor(hdc, RGB(189, 195, 199));
    DrawText(hdc, "Enter Your Name:", -1, &labelRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(labelFont);
    
    // Instructions
    RECT instrRect = {250, 380, 750, 410};
    HFONT instrFont = CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, instrFont);
    SetTextColor(hdc, RGB(127, 140, 141));
    DrawText(hdc, "Your name will appear on the leaderboard", -1, &instrRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(instrFont);
    
    // Start button hint
    RECT buttonHint = {350, 480, 650, 540};
    HBRUSH btnShadow = CreateSolidBrush(RGB(0, 0, 0));
    RECT btnShadowRect = {buttonHint.left + 4, buttonHint.top + 4, buttonHint.right + 4, buttonHint.bottom + 4};
    FillRect(hdc, &btnShadowRect, btnShadow);
    DeleteObject(btnShadow);
    
    HBRUSH btnBrush = CreateSolidBrush(RGB(52, 152, 219));
    FillRect(hdc, &buttonHint, btnBrush);
    DeleteObject(btnBrush);
    
    HPEN btnPen = CreatePen(PS_SOLID, 3, RGB(41, 128, 185));
    oldPen = (HPEN)SelectObject(hdc, btnPen);
    RoundRect(hdc, buttonHint.left, buttonHint.top, buttonHint.right, buttonHint.bottom, 12, 12);
    SelectObject(hdc, oldPen);
    DeleteObject(btnPen);
    
    HFONT btnFont = CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, btnFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "START PLAYING", -1, &buttonHint, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(btnFont);
}

// Helper function to draw styled buttons
void DrawStyledButton(HDC hdc, RECT rect, const char* text, COLORREF color, bool isHovered) {
    // Draw shadow
    RECT shadowRect = {rect.left + 3, rect.top + 3, rect.right + 3, rect.bottom + 3};
    HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &shadowRect, shadowBrush);
    DeleteObject(shadowBrush);
    
    // Draw button base
    HBRUSH btnBrush;
    if (isHovered) {
        int r = GetRValue(color) + 20;
        int g = GetGValue(color) + 20;
        int b = GetBValue(color) + 20;
        if (r > 255) r = 255;
        if (g > 255) g = 255;
        if (b > 255) b = 255;
        btnBrush = CreateSolidBrush(RGB(r, g, b));
    } else {
        btnBrush = CreateSolidBrush(color);
    }
    FillRect(hdc, &rect, btnBrush);
    DeleteObject(btnBrush);
    
    // Draw rounded border
    int r = GetRValue(color) - 30;
    int g = GetGValue(color) - 30;
    int b = GetBValue(color) - 30;
    if (r < 0) r = 0;
    if (g < 0) g = 0;
    if (b < 0) b = 0;
    
    HPEN borderPen = CreatePen(PS_SOLID, 2, RGB(r, g, b));
    HPEN oldPen = (HPEN)SelectObject(hdc, borderPen);
    HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
    SelectObject(hdc, nullBrush);
    RoundRect(hdc, rect.left, rect.top, rect.right, rect.bottom, 10, 10);
    SelectObject(hdc, oldPen);
    DeleteObject(borderPen);
    
    // Draw text
    HFONT btnFont = CreateFont(16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, btnFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(btnFont);
}
