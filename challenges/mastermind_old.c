#include "../include/mastermind.h"
#include "../include/ui.h"

MastermindState g_mastermind = {0};
static HWND g_guessInput;
static HWND g_attemptsText;

// Generate random secret code
static void GenerateSecretCode() {
    srand(time(NULL));
    for (int i = 0; i < CODE_LENGTH; i++) {
        g_mastermind.secretCode[i] = rand() % (MAX_DIGIT + 1);
    }
}

// Check guess against secret code
void CheckMastermindGuess(int guess[], int* correctPos, int* correctDigit) {
    *correctPos = 0;
    *correctDigit = 0;
    
    bool usedSecret[CODE_LENGTH] = {false};
    bool usedGuess[CODE_LENGTH] = {false};
    
    // First pass: exact matches
    for (int i = 0; i < CODE_LENGTH; i++) {
        if (guess[i] == g_mastermind.secretCode[i]) {
            (*correctPos)++;
            usedSecret[i] = true;
            usedGuess[i] = true;
        }
    }
    
    // Second pass: correct digits in wrong position
    for (int i = 0; i < CODE_LENGTH; i++) {
        if (!usedGuess[i]) {
            for (int j = 0; j < CODE_LENGTH; j++) {
                if (!usedSecret[j] && guess[i] == g_mastermind.secretCode[j]) {
                    (*correctDigit)++;
                    usedSecret[j] = true;
                    break;
                }
            }
        }
    }
}

// Initialize challenge
void InitMastermind(HWND hwnd) {
    DestroyAllControls();
    
    // Initialize state
    memset(&g_mastermind, 0, sizeof(MastermindState));
    GenerateSecretCode();
    g_mastermind.gameActive = true;
    
    // Input field
    g_guessInput = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER,
        300, 150, 150, 30,
        hwnd, (HMENU)ID_EDIT_INPUT, g_appState.hInstance, NULL);
    
    // Attempts display
    g_attemptsText = CreateWindow("EDIT", "",
        WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
        100, 230, 800, 300,
        hwnd, NULL, g_appState.hInstance, NULL);
}

// Handle input
void HandleMastermindInput(HWND hwnd) {
    if (!g_mastermind.gameActive) return;
    
    if (g_mastermind.attemptCount >= MAX_ATTEMPTS) {
        char msg[200];
        sprintf(msg, "Game Over! The code was: %d%d%d%d",
            g_mastermind.secretCode[0], g_mastermind.secretCode[1],
            g_mastermind.secretCode[2], g_mastermind.secretCode[3]);
        MessageBox(hwnd, msg, "Game Over", MB_OK | MB_ICONINFORMATION);
        g_mastermind.gameActive = false;
        return;
    }
    
    // Get guess
    char guessText[20];
    GetWindowText(g_guessInput, guessText, 20);
    
    if (strlen(guessText) != CODE_LENGTH) {
        MessageBox(hwnd, "Enter exactly 4 digits!", "Error", MB_OK | MB_ICONWARNING);
        return;
    }
    
    // Parse guess
    int guess[CODE_LENGTH];
    for (int i = 0; i < CODE_LENGTH; i++) {
        if (guessText[i] < '0' || guessText[i] > '0' + MAX_DIGIT) {
            MessageBox(hwnd, "Invalid digits!", "Error", MB_OK | MB_ICONWARNING);
            return;
        }
        guess[i] = guessText[i] - '0';
    }
    
    // Check guess
    int correctPos, correctDigit;
    CheckMastermindGuess(guess, &correctPos, &correctDigit);
    
    // Store attempt
    memcpy(g_mastermind.attempts[g_mastermind.attemptCount].guess, guess, sizeof(guess));
    g_mastermind.attempts[g_mastermind.attemptCount].correctPosition = correctPos;
    g_mastermind.attempts[g_mastermind.attemptCount].correctDigit = correctDigit;
    g_mastermind.attemptCount++;
    
    // Update display
    char attemptsText[2000] = "Tentatives:\r\n\r\n";
    char line[100];
    sprintf(line, "%-10s %-15s %-20s\r\n", "Essai", "Positions", "Chiffres corrects");
    strcat(attemptsText, line);
    strcat(attemptsText, "---------------------------------------------\r\n");
    
    for (int i = 0; i < g_mastermind.attemptCount; i++) {
        sprintf(line, "%d%d%d%d       %d              %d\r\n",
            g_mastermind.attempts[i].guess[0],
            g_mastermind.attempts[i].guess[1],
            g_mastermind.attempts[i].guess[2],
            g_mastermind.attempts[i].guess[3],
            g_mastermind.attempts[i].correctPosition,
            g_mastermind.attempts[i].correctDigit);
        strcat(attemptsText, line);
    }
    
    SetWindowText(g_attemptsText, attemptsText);
    SetWindowText(g_guessInput, "");
    
    // Check win
    if (correctPos == CODE_LENGTH) {
        g_mastermind.won = true;
        g_mastermind.gameActive = false;
        
        int timeElapsed = (int)difftime(time(NULL), g_appState.challengeStartTime);
        int points = 80 + (MAX_ATTEMPTS - g_mastermind.attemptCount) * 10;
        if (timeElapsed < 60) points += 30;
        
        CompleteChallenge(CHALLENGE_MASTERMIND, timeElapsed, g_mastermind.attemptCount, true);
        
        MessageBox(hwnd, "Congratulations! Code found!", "Victory", MB_OK | MB_ICONINFORMATION);
    }
}

// Paint challenge
void PaintMastermind(HDC hdc) {
    // Premium dark gradient background
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 20 + (i * 15 / WINDOW_HEIGHT);
        int g = 15 + (i * 25 / WINDOW_HEIGHT);
        int b = 25 + (i * 40 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // Header panel with red theme
    RECT headerBox = {50, 15, 950, 80};
    for (int i = 3; i >= 0; i--) {
        RECT glowRect = {headerBox.left - i, headerBox.top - i, 
                         headerBox.right + i, headerBox.bottom + i};
        HPEN glowPen = CreatePen(PS_SOLID, 1, RGB(231 - i * 15, 76 - i * 10, 60 - i * 8));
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
    HFONT titleFont = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    SetBkMode(hdc, TRANSPARENT);
    
    RECT titleRect = {50, 30, 950, 65};
    SetTextColor(hdc, RGB(231, 76, 60));
    DrawText(hdc, "CODE BREAKER", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SetTextColor(hdc, RGB(236, 240, 241));
    titleRect.top += 1; titleRect.bottom += 1;
    DrawText(hdc, "CODE BREAKER", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // Instructions banner
    RECT instrBanner = {200, 95, 800, 122};
    HBRUSH instrBrush = CreateSolidBrush(RGB(192, 57, 43));
    FillRect(hdc, &instrBanner, instrBrush);
    DeleteObject(instrBrush);
    
    HFONT instrFont = CreateFont(14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, instrFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "Guess the secret 4-digit code (0-9)", 
             -1, &instrBanner, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(instrFont);
    
    // Input section header
    HFONT labelFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, labelFont);
    SetTextColor(hdc, RGB(231, 76, 60));
    
    RECT guessHeader = {80, 155, 220, 175};
    DrawText(hdc, "YOUR GUESS", -1, &guessHeader, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    
    // Attempts badge with premium styling
    char buffer[60];
    sprintf(buffer, "%d / %d", MAX_ATTEMPTS - g_mastermind.attemptCount, MAX_ATTEMPTS);
    
    RECT attemptLabel = {620, 155, 750, 175};
    SetTextColor(hdc, RGB(231, 76, 60));
    DrawText(hdc, "ATTEMPTS LEFT", -1, &attemptLabel, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    
    RECT attemptBadge = {770, 153, 860, 183};
    COLORREF badgeColor = (MAX_ATTEMPTS - g_mastermind.attemptCount) > 5 ? 
                          RGB(46, 204, 113) : RGB(243, 156, 18);
    HBRUSH badgeBrush = CreateSolidBrush(badgeColor);
    FillRect(hdc, &attemptBadge, badgeBrush);
    DeleteObject(badgeBrush);
    
    HPEN badgePen = CreatePen(PS_SOLID, 2, RGB(255, 255, 255));
    HPEN oldPen = (HPEN)SelectObject(hdc, badgePen);
    RoundRect(hdc, attemptBadge.left, attemptBadge.top, 
              attemptBadge.right, attemptBadge.bottom, 8, 8);
    SelectObject(hdc, oldPen);
    DeleteObject(badgePen);
    
    HFONT badgeFont = CreateFont(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, badgeFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, buffer, -1, &attemptBadge, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(badgeFont);
    
    // History header with icon-style label
    RECT historyHeader = {80, 210, 200, 230};
    SetTextColor(hdc, RGB(231, 76, 60));
    DrawText(hdc, "HISTORY", -1, &historyHeader, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    DeleteObject(labelFont);
    
    // Draw styled buttons
    RECT checkBtn = {470, 680, 620, 730};
    RECT backBtn = {1030, 680, 1180, 730};
    DrawStyledButton(hdc, checkBtn, "Check Guess", RGB(46, 204, 113), false);
    DrawStyledButton(hdc, backBtn, "Back to Menu", RGB(231, 76, 60), false);
}

// Cleanup
void CleanupMastermind() {
    memset(&g_mastermind, 0, sizeof(MastermindState));
}
