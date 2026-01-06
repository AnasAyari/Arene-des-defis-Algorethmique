#include "../include/mastermind.h"
#include "../include/ui.h"

MastermindState g_mastermind = {0};
static HWND g_guessInput;

// init challenge - generate random 5-digit number
void InitMastermind(HWND hwnd) {
    DestroyAllControls();
    
    // init state
    memset(&g_mastermind, 0, sizeof(MastermindState));
    
    // Generate random 5-digit target (allowing repeated digits for higher difficulty)
    srand(time(NULL) + 123); // Different seed from compte_bon
    
    for (int i = 0; i < MASTERMIND_NUMBER_LENGTH; i++) {
        g_mastermind.targetNumber[i] = rand() % 10;
    }
    
    // Initialize all guesses as empty
    for (int i = 0; i < MASTERMIND_MAX_ATTEMPTS; i++) {
        for (int j = 0; j < MASTERMIND_NUMBER_LENGTH; j++) {
            g_mastermind.guesses[i].status[j] = MM_EMPTY;
            g_mastermind.guesses[i].digits[j] = -1;
        }
    }
    
    // Create input field with modern styling
    g_guessInput = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "EDIT", "",
        WS_VISIBLE | WS_CHILD | ES_CENTER | ES_NUMBER,
        490, 650, 300, 50,
        hwnd, (HMENU)ID_EDIT_INPUT, g_appState.hInstance, NULL);
    
    // Set font for input
    HFONT hFont = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SendMessage(g_guessInput, WM_SETFONT, (WPARAM)hFont, TRUE);
    SendMessage(g_guessInput, EM_SETLIMITTEXT, MASTERMIND_NUMBER_LENGTH, 0);
    SetFocus(g_guessInput);
}

// evaluate a guess and assign status to each digit
static void EvaluateGuess(int guess[], MastermindDigitStatus status[]) {
    bool targetUsed[MASTERMIND_NUMBER_LENGTH] = {false};
    bool guessUsed[MASTERMIND_NUMBER_LENGTH] = {false};
    
    // First pass: Mark exact matches (green)
    for (int i = 0; i < MASTERMIND_NUMBER_LENGTH; i++) {
        if (guess[i] == g_mastermind.targetNumber[i]) {
            status[i] = MM_CORRECT;
            targetUsed[i] = true;
            guessUsed[i] = true;
        } else {
            status[i] = MM_NOT_IN; // Default to gray
        }
    }
    
    // Second pass: Mark wrong positions (yellow)
    for (int i = 0; i < MASTERMIND_NUMBER_LENGTH; i++) {
        if (!guessUsed[i]) {
            for (int j = 0; j < MASTERMIND_NUMBER_LENGTH; j++) {
                if (!targetUsed[j] && guess[i] == g_mastermind.targetNumber[j]) {
                    status[i] = MM_WRONG_POS;
                    targetUsed[j] = true;
                    break;
                }
            }
        }
    }
}

// handle input submission
void HandleMastermindInput(HWND hwnd) {
    if (g_mastermind.solved || g_mastermind.failed) {
        return;
    }
    
    // Get guess from input field
    char buffer[32];
    GetWindowText(g_guessInput, buffer, sizeof(buffer));
    
    // Validate input
    if (strlen(buffer) != MASTERMIND_NUMBER_LENGTH) {
        MessageBox(hwnd, "Please enter exactly 5 digits!", "Invalid Input", MB_OK | MB_ICONWARNING);
        return;
    }
    
    // Parse digits
    int guess[MASTERMIND_NUMBER_LENGTH];
    for (int i = 0; i < MASTERMIND_NUMBER_LENGTH; i++) {
        if (buffer[i] < '0' || buffer[i] > '9') {
            MessageBox(hwnd, "Please enter only digits 0-9!", "Invalid Input", MB_OK | MB_ICONWARNING);
            return;
        }
        guess[i] = buffer[i] - '0';
    }
    
    // Store guess
    for (int i = 0; i < MASTERMIND_NUMBER_LENGTH; i++) {
        g_mastermind.guesses[g_mastermind.currentGuess].digits[i] = guess[i];
    }
    
    // Evaluate guess
    EvaluateGuess(guess, g_mastermind.guesses[g_mastermind.currentGuess].status);
    
    // Clear input
    SetWindowText(g_guessInput, "");
    
    // Check if won
    bool allCorrect = true;
    for (int i = 0; i < MASTERMIND_NUMBER_LENGTH; i++) {
        if (g_mastermind.guesses[g_mastermind.currentGuess].status[i] != MM_CORRECT) {
            allCorrect = false;
            break;
        }
    }
    
    if (allCorrect) {
        g_mastermind.solved = true;
        
        // Calculate score
        int attempts = g_mastermind.currentGuess + 1;
        int timeSpent = (int)difftime(time(NULL), g_appState.challengeStartTime);
        
        CompleteChallenge(CHALLENGE_MASTERMIND, timeSpent, attempts, true);
        
        char msg[100];
        sprintf(msg, "Congratulations! You cracked the code in %d attempt%s!", attempts, attempts == 1 ? "" : "s");
        MessageBox(hwnd, msg, "Success", MB_OK | MB_ICONINFORMATION);
    } else {
        g_mastermind.currentGuess++;
        if (g_mastermind.currentGuess >= MASTERMIND_MAX_ATTEMPTS) {
            g_mastermind.failed = true;
            char msg[150];
            sprintf(msg, "Game Over! The number was: %d%d%d%d%d\n\nYou used all %d attempts.", 
                g_mastermind.targetNumber[0], g_mastermind.targetNumber[1],
                g_mastermind.targetNumber[2], g_mastermind.targetNumber[3],
                g_mastermind.targetNumber[4], MASTERMIND_MAX_ATTEMPTS);
            MessageBox(hwnd, msg, "Game Over", MB_OK | MB_ICONINFORMATION);
            
            // Record failure - still give points but with penalty
            int timeSpent = (int)difftime(time(NULL), g_appState.challengeStartTime);
            CompleteChallenge(CHALLENGE_MASTERMIND, timeSpent, MASTERMIND_MAX_ATTEMPTS, false);
        }
    }
    
    InvalidateRect(hwnd, NULL, TRUE);
}

// paint the game screen
void PaintMastermind(HDC hdc) {
    // Background gradient
    RECT fullRect = {0, 0, 1280, 800};
    TRIVERTEX vertices[2] = {
        {0, 0, 0x2000, 0x2800, 0x3000, 0xFF00},
        {1280, 800, 0x1000, 0x1800, 0x2000, 0xFF00}
    };
    GRADIENT_RECT gRect = {0, 1};
    GdiGradientFill(hdc, vertices, 2, &gRect, 1, GRADIENT_FILL_RECT_V);
    
    // Title
    RECT titleRect = {0, 30, 1280, 90};
    HFONT titleFont = CreateFont(48, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, titleFont);
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 215, 0));
    DrawText(hdc, "MASTERMIND - Number Code Breaker", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(titleFont);
    
    // Instructions with elegant background
    RECT instrBackRect = {200, 110, 1080, 145};
    HBRUSH instrBrush = CreateSolidBrush(RGB(40, 44, 52));
    FillRect(hdc, &instrBackRect, instrBrush);
    DeleteObject(instrBrush);
    
    RECT instrRect = {200, 110, 1080, 145};
    HFONT instrFont = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, instrFont);
    SetTextColor(hdc, RGB(200, 200, 200));
    DrawText(hdc, "Crack the 5-digit code! 🟢 Correct | 🟡 Wrong Position | ⚪ Not Present", 
             -1, &instrRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(instrFont);
    
    // Draw guesses grid with elevation
    int gridStartX = 370;
    int gridStartY = 170;
    int cellSize = 80;
    int cellSpacing = 12;
    
    HFONT digitFont = CreateFont(42, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    
    for (int row = 0; row < MASTERMIND_MAX_ATTEMPTS; row++) {
        int rowY = gridStartY + row * (cellSize + cellSpacing);
        
        for (int col = 0; col < MASTERMIND_NUMBER_LENGTH; col++) {
            int x = gridStartX + col * (cellSize + cellSpacing);
            int y = rowY;
            
            RECT cellRect = {x, y, x + cellSize, y + cellSize};
            
            // Determine cell color and styling
            COLORREF cellColor;
            COLORREF textColor = RGB(255, 255, 255);
            int elevation = 0;
            
            if (g_mastermind.guesses[row].status[col] == MM_EMPTY) {
                cellColor = RGB(45, 52, 60);  // Dark slate for empty
                textColor = RGB(90, 90, 90);
                elevation = 2;
            } else if (g_mastermind.guesses[row].status[col] == MM_CORRECT) {
                cellColor = RGB(106, 170, 100);  // Softer green
                elevation = 4;
            } else if (g_mastermind.guesses[row].status[col] == MM_WRONG_POS) {
                cellColor = RGB(201, 180, 88);  // Golden yellow
                elevation = 4;
            } else {
                cellColor = RGB(120, 124, 126);  // Medium gray
                elevation = 3;
            }
            
            // Draw elevation shadow
            for (int e = elevation; e > 0; e--) {
                RECT shadowRect = {x + e, y + e, x + cellSize + e, y + cellSize + e};
                HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
                FrameRect(hdc, &shadowRect, shadowBrush);
                DeleteObject(shadowBrush);
            }
            
            // Draw main cell with gradient effect
            HBRUSH cellBrush = CreateSolidBrush(cellColor);
            FillRect(hdc, &cellRect, cellBrush);
            DeleteObject(cellBrush);
            
            // Draw cell border with enhanced color
            BYTE r = GetRValue(cellColor);
            BYTE g = GetGValue(cellColor);
            BYTE b = GetBValue(cellColor);
            r = (r > 40) ? r - 40 : 0;
            g = (g > 40) ? g - 40 : 0;
            b = (b > 40) ? b - 40 : 0;
            HPEN cellPen = CreatePen(PS_SOLID, 3, RGB(r, g, b));
            HPEN oldPen = SelectObject(hdc, cellPen);
            SelectObject(hdc, GetStockObject(NULL_BRUSH));
            RoundRect(hdc, x, y, x + cellSize, y + cellSize, 12, 12);
            SelectObject(hdc, oldPen);
            DeleteObject(cellPen);
            
            // Draw digit if present
            if (g_mastermind.guesses[row].digits[col] >= 0) {
                char digitStr[2];
                sprintf(digitStr, "%d", g_mastermind.guesses[row].digits[col]);
                
                SelectObject(hdc, digitFont);
                SetTextColor(hdc, textColor);
                DrawText(hdc, digitStr, -1, &cellRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
            }
        }
        
        // Draw attempt number with style
        char attemptLabel[10];
        sprintf(attemptLabel, "#%d", row + 1);
        RECT labelRect = {gridStartX - 70, rowY, gridStartX - 10, rowY + cellSize};
        HFONT labelFont = CreateFont(24, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, labelFont);
        SetTextColor(hdc, row == g_mastermind.currentGuess ? RGB(255, 215, 0) : RGB(150, 150, 150));
        DrawText(hdc, attemptLabel, -1, &labelRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(labelFont);
    }
    DeleteObject(digitFont);
    
    // Input label
    RECT inputLabelRect = {360, 615, 480, 640};
    HFONT inputLabelFont = CreateFont(22, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, inputLabelFont);
    SetTextColor(hdc, RGB(200, 200, 200));
    DrawText(hdc, "Your Guess:", -1, &inputLabelRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(inputLabelFont);
    
    // Submit button
    RECT submitRect = {820, 650, 970, 710};
    COLORREF submitColor = (!g_mastermind.solved && !g_mastermind.failed) ? RGB(52, 152, 219) : RGB(100, 100, 100);
    DrawStyledButton(hdc, submitRect, "SUBMIT", submitColor, false);
    
    // Back button
    RECT backRect = {1030, 680, 1180, 730};
    DrawStyledButton(hdc, backRect, "BACK", RGB(231, 76, 60), false);
    
    // Status message
    if (g_mastermind.solved || g_mastermind.failed) {
        RECT statusRect = {300, 720, 980, 760};
        HFONT statusFont = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, statusFont);
        SetTextColor(hdc, g_mastermind.solved ? RGB(106, 170, 100) : RGB(231, 76, 60));
        const char* statusText = g_mastermind.solved ? "🎉 CODE CRACKED!" : "💥 OUT OF ATTEMPTS";
        DrawText(hdc, statusText, -1, &statusRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(statusFont);
    }
}

void CleanupMastermind() {
    DestroyAllControls();
}
