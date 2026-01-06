#include "../include/compte_bon.h"
#include "../include/ui.h"

CompteBonState g_compteBon = {0};
static HWND g_guessInput;

// init challenge - generate random 4-digit number
void InitCompteBon(HWND hwnd) {
    DestroyAllControls();
    
    // init state
    memset(&g_compteBon, 0, sizeof(CompteBonState));
    
    // Generate random 4-digit target (no repeated digits for fairness)
    srand(time(NULL));
    bool usedDigits[10] = {false};
    
    for (int i = 0; i < NUMBER_LENGTH; i++) {
        int digit;
        do {
            digit = rand() % 10;
        } while (usedDigits[digit]);
        
        g_compteBon.targetNumber[i] = digit;
        usedDigits[digit] = true;
    }
    
    // Initialize all attempts as empty
    for (int i = 0; i < WORDLE_MAX_ATTEMPTS; i++) {
        for (int j = 0; j < NUMBER_LENGTH; j++) {
            g_compteBon.attempts[i].digits[j] = -1;
            g_compteBon.attempts[i].status[j] = DIGIT_EMPTY;
        }
    }
    
    g_compteBon.currentAttempt = 0;
    g_compteBon.solved = false;
    g_compteBon.failed = false;
    
    // Create input field for guess with modern styling
    g_guessInput = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "EDIT", "",
        WS_VISIBLE | WS_CHILD | ES_CENTER | ES_NUMBER,
        490, 620, 300, 50,
        hwnd, (HMENU)ID_EDIT_INPUT, g_appState.hInstance, NULL);
    
    // Set font for input
    HFONT inputFont = CreateFont(32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SendMessage(g_guessInput, WM_SETFONT, (WPARAM)inputFont, TRUE);
    SendMessage(g_guessInput, EM_SETLIMITTEXT, NUMBER_LENGTH, 0);
    SetFocus(g_guessInput);
}

// evaluate a guess and update status
void EvaluateGuess(int guessDigits[NUMBER_LENGTH], DigitStatus status[NUMBER_LENGTH]) {
    bool targetUsed[NUMBER_LENGTH] = {false};
    bool guessUsed[NUMBER_LENGTH] = {false};
    
    // First pass: mark correct positions (green)
    for (int i = 0; i < NUMBER_LENGTH; i++) {
        if (guessDigits[i] == g_compteBon.targetNumber[i]) {
            status[i] = DIGIT_CORRECT;
            targetUsed[i] = true;
            guessUsed[i] = true;
        }
    }
    
    // Second pass: mark wrong positions (yellow)
    for (int i = 0; i < NUMBER_LENGTH; i++) {
        if (!guessUsed[i]) {
            bool found = false;
            for (int j = 0; j < NUMBER_LENGTH; j++) {
                if (!targetUsed[j] && guessDigits[i] == g_compteBon.targetNumber[j]) {
                    status[i] = DIGIT_WRONG_POS;
                    targetUsed[j] = true;
                    found = true;
                    break;
                }
            }
            if (!found) {
                status[i] = DIGIT_NOT_IN;
            }
        }
    }
}

// handle input
void HandleCompteBonInput(HWND hwnd) {
    if (g_compteBon.solved || g_compteBon.failed) {
        MessageBox(hwnd, "Game over! Start a new game.", "Info", MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    // Get guess from input
    char guessText[10];
    GetWindowText(g_guessInput, guessText, 10);
    
    // Validate input
    if (strlen(guessText) != NUMBER_LENGTH) {
        MessageBox(hwnd, "Please enter exactly 4 digits!", "Invalid Input", MB_OK | MB_ICONWARNING);
        return;
    }
    
    // Parse digits
    int guessDigits[NUMBER_LENGTH];
    for (int i = 0; i < NUMBER_LENGTH; i++) {
        if (guessText[i] < '0' || guessText[i] > '9') {
            MessageBox(hwnd, "Please enter only digits 0-9!", "Invalid Input", MB_OK | MB_ICONWARNING);
            return;
        }
        guessDigits[i] = guessText[i] - '0';
    }
    
    // Store guess
    for (int i = 0; i < NUMBER_LENGTH; i++) {
        g_compteBon.attempts[g_compteBon.currentAttempt].digits[i] = guessDigits[i];
    }
    
    // Evaluate guess
    EvaluateGuess(guessDigits, g_compteBon.attempts[g_compteBon.currentAttempt].status);
    
    // Check if correct
    bool allCorrect = true;
    for (int i = 0; i < NUMBER_LENGTH; i++) {
        if (g_compteBon.attempts[g_compteBon.currentAttempt].status[i] != DIGIT_CORRECT) {
            allCorrect = false;
            break;
        }
    }
    
    if (allCorrect) {
        g_compteBon.solved = true;
        int timeElapsed = (int)difftime(time(NULL), g_appState.challengeStartTime);
        CompleteChallenge(CHALLENGE_COMPTE_BON, timeElapsed, g_compteBon.currentAttempt + 1, true);
        MessageBox(hwnd, "Congratulations! You guessed the number!", "Success", MB_OK | MB_ICONINFORMATION);
    } else {
        g_compteBon.currentAttempt++;
        if (g_compteBon.currentAttempt >= WORDLE_MAX_ATTEMPTS) {
            g_compteBon.failed = true;
            char msg[100];
            sprintf(msg, "Game Over! The number was: %d%d%d%d", 
                g_compteBon.targetNumber[0], g_compteBon.targetNumber[1],
                g_compteBon.targetNumber[2], g_compteBon.targetNumber[3]);
            MessageBox(hwnd, msg, "Failed", MB_OK | MB_ICONINFORMATION);
        }
    }
    
    // Clear input
    SetWindowText(g_guessInput, "");
    InvalidateRect(hwnd, NULL, TRUE);
}

// paint challenge
void PaintCompteBon(HDC hdc) {
    // Premium dark gradient background
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 15 + (i * 20 / WINDOW_HEIGHT);
        int g = 15 + (i * 30 / WINDOW_HEIGHT);
        int b = 25 + (i * 45 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // Header panel
    RECT headerBox = {50, 20, 1230, 90};
    HBRUSH headerBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &headerBox, headerBrush);
    DeleteObject(headerBrush);
    
    HPEN headerPen = CreatePen(PS_SOLID, 2, RGB(52, 152, 219));
    HPEN oldPen = (HPEN)SelectObject(hdc, headerPen);
    HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
    SelectObject(hdc, nullBrush);
    RoundRect(hdc, headerBox.left, headerBox.top, headerBox.right, headerBox.bottom, 15, 15);
    SelectObject(hdc, oldPen);
    DeleteObject(headerPen);
    
    // Title
    HFONT titleFont = CreateFont(38, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    SetBkMode(hdc, TRANSPARENT);
    
    RECT titleRect = {50, 35, 1230, 75};
    SetTextColor(hdc, RGB(236, 240, 241));
    DrawText(hdc, "NUMBER WORDLE", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // Instructions
    RECT instrRect = {200, 105, 1080, 140};
    HBRUSH instrBrush = CreateSolidBrush(RGB(41, 128, 185));
    FillRect(hdc, &instrRect, instrBrush);
    DeleteObject(instrBrush);
    
    HFONT instrFont = CreateFont(14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, instrFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "Guess the 4-digit number! Green = Correct, Yellow = Wrong Position, Gray = Not in Number", 
             -1, &instrRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(instrFont);
    
    // Draw attempts grid
    int gridStartX = 440;
    int gridStartY = 160;
    int cellSize = 70;
    int cellSpacing = 10;
    
    HFONT digitFont = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    
    for (int row = 0; row < WORDLE_MAX_ATTEMPTS; row++) {
        for (int col = 0; col < NUMBER_LENGTH; col++) {
            int x = gridStartX + col * (cellSize + cellSpacing);
            int y = gridStartY + row * (cellSize + cellSpacing);
            
            RECT cellRect = {x, y, x + cellSize, y + cellSize};
            
            // Determine cell color based on status
            COLORREF cellColor;
            COLORREF textColor = RGB(255, 255, 255);
            
            if (g_compteBon.attempts[row].status[col] == DIGIT_EMPTY) {
                cellColor = RGB(58, 67, 75);  // Dark gray for empty
                textColor = RGB(120, 120, 120);
            } else if (g_compteBon.attempts[row].status[col] == DIGIT_CORRECT) {
                cellColor = RGB(46, 204, 113);  // Green
            } else if (g_compteBon.attempts[row].status[col] == DIGIT_WRONG_POS) {
                cellColor = RGB(241, 196, 15);  // Yellow
                textColor = RGB(44, 62, 80);
            } else {
                cellColor = RGB(127, 140, 141);  // Gray
            }
            
            // Draw cell shadow
            RECT shadowRect = {x + 4, y + 4, x + cellSize + 4, y + cellSize + 4};
            HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
            FillRect(hdc, &shadowRect, shadowBrush);
            DeleteObject(shadowBrush);
            
            // Draw cell
            HBRUSH cellBrush = CreateSolidBrush(cellColor);
            FillRect(hdc, &cellRect, cellBrush);
            DeleteObject(cellBrush);
            
            // Draw cell border - darken the cell color
            int r = GetRValue(cellColor);
            int g = GetGValue(cellColor);
            int b = GetBValue(cellColor);
            r = (r > 30) ? r - 30 : 0;
            g = (g > 30) ? g - 30 : 0;
            b = (b > 30) ? b - 30 : 0;
            HPEN cellPen = CreatePen(PS_SOLID, 3, RGB(r, g, b));
            oldPen = (HPEN)SelectObject(hdc, cellPen);
            RoundRect(hdc, cellRect.left, cellRect.top, cellRect.right, cellRect.bottom, 12, 12);
            SelectObject(hdc, oldPen);
            DeleteObject(cellPen);
            
            // Draw digit
            if (g_compteBon.attempts[row].digits[col] != -1) {
                SelectObject(hdc, digitFont);
                SetTextColor(hdc, textColor);
                char digitStr[2];
                sprintf(digitStr, "%d", g_compteBon.attempts[row].digits[col]);
                DrawText(hdc, digitStr, -1, &cellRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
        }
        
        // Draw attempt number
        char attemptStr[10];
        sprintf(attemptStr, "%d", row + 1);
        RECT attemptNumRect = {gridStartX - 50, gridStartY + row * (cellSize + cellSpacing), gridStartX - 10, gridStartY + row * (cellSize + cellSpacing) + cellSize};
        HFONT smallFont = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, smallFont);
        SetTextColor(hdc, RGB(127, 140, 141));
        DrawText(hdc, attemptStr, -1, &attemptNumRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(smallFont);
    }
    
    DeleteObject(digitFont);
    
    // Input label
    RECT labelRect = {390, 585, 490, 605};
    HFONT labelFont = CreateFont(16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, labelFont);
    SetTextColor(hdc, RGB(52, 152, 219));
    DrawText(hdc, "Your Guess:", -1, &labelRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(labelFont);
    
    // Draw styled buttons
    RECT submitBtn = {820, 620, 970, 670};
    RECT backBtn = {1030, 680, 1180, 730};
    DrawStyledButton(hdc, submitBtn, "Submit", RGB(46, 204, 113), false);
    DrawStyledButton(hdc, backBtn, "Back to Menu", RGB(231, 76, 60), false);
    
    // Status message
    if (g_compteBon.solved) {
        RECT statusRect = {300, 145, 980, 175};
        SetTextColor(hdc, RGB(46, 204, 113));
        HFONT statusFont = CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, statusFont);
        char msg[50];
        sprintf(msg, "Solved in %d attempts!", g_compteBon.currentAttempt + 1);
        DrawText(hdc, msg, -1, &statusRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(statusFont);
    } else if (g_compteBon.failed) {
        RECT statusRect = {300, 145, 980, 175};
        SetTextColor(hdc, RGB(231, 76, 60));
        HFONT statusFont = CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, statusFont);
        DrawText(hdc, "Game Over - Out of Attempts!", -1, &statusRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(statusFont);
    }
}

// cleanup
void CleanupCompteBon() {
    memset(&g_compteBon, 0, sizeof(CompteBonState));
}
