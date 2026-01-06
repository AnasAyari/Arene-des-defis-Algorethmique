#include "../include/compte_bon.h"
#include "../include/ui.h"

CompteBonState g_compteBon = {0};
static HWND g_attemptInput;

// recursive solver
static bool SolveRecursive(int numbers[], int count, int target, OperationStep solution[], int* solutionLength) {
    if (count == 1) {
        return numbers[0] == target;
    }
    
    // try all pairs and operations
    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            int a = numbers[i];
            int b = numbers[j];
            
            // try each operation
            int results[4];
            Operation ops[4] = {OP_ADD, OP_SUB, OP_MUL, OP_DIV};
            results[0] = a + b;
            results[1] = a - b;
            results[2] = a * b;
            results[3] = (b != 0 && a % b == 0) ? a / b : -1;
            
            for (int op = 0; op < 4; op++) {
                if (results[op] < 0) continue;
                
                // create new array without i and j, add result
                int newNumbers[MAX_NUMBERS];
                int newCount = 0;
                for (int k = 0; k < count; k++) {
                    if (k != i && k != j) {
                        newNumbers[newCount++] = numbers[k];
                    }
                }
                newNumbers[newCount++] = results[op];
                
                // add this operation to solution
                solution[*solutionLength].operand1 = a;
                solution[*solutionLength].operand2 = b;
                solution[*solutionLength].op = ops[op];
                solution[*solutionLength].result = results[op];
                (*solutionLength)++;
                
                // recurse
                if (SolveRecursive(newNumbers, newCount, target, solution, solutionLength)) {
                    return true;
                }
                
                // backtrack
                (*solutionLength)--;
            }
        }
    }
    
    return false;
}

// public solver function
bool SolveCompteBon(int numbers[], int count, int target, OperationStep solution[], int* solutionLength) {
    *solutionLength = 0;
    return SolveRecursive(numbers, count, target, solution, solutionLength);
}

// init challenge
void InitCompteBon(HWND hwnd) {
    DestroyAllControls();
    
    // initialize state
    memset(&g_compteBon, 0, sizeof(CompteBonState));
    
    // generate random numbers
    srand(time(NULL));
    g_compteBon.numbers[0] = (rand() % 10 + 1) * 25; // 25, 50, 75, 100...
    for (int i = 1; i < MAX_NUMBERS; i++) {
        g_compteBon.numbers[i] = rand() % 10 + 1;
    }
    g_compteBon.numberCount = MAX_NUMBERS;
    g_compteBon.target = rand() % 900 + 100; // 100-999
    g_compteBon.solved = false;
    
    // create input field for user's equation
    g_attemptInput = CreateWindowEx(
        WS_EX_CLIENTEDGE,
        "EDIT", "",
        WS_VISIBLE | WS_CHILD | ES_CENTER,
        250, 620, 450, 45,
        hwnd, (HMENU)ID_EDIT_INPUT, g_appState.hInstance, NULL);
    
    // set font for input
    HFONT inputFont = CreateFont(24, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Consolas");
    SendMessage(g_attemptInput, WM_SETFONT, (WPARAM)inputFont, TRUE);
    SetFocus(g_attemptInput);
}

// evaluate a simple math expression and return result
static bool EvaluateExpression(const char* expr, int* result) {
    // remove spaces
    char clean[256];
    int writePos = 0;
    for (int i = 0; expr[i]; i++) {
        if (expr[i] != ' ') {
            clean[writePos++] = expr[i];
        }
    }
    clean[writePos] = '\0';
    
    // simple recursive descent parser
    double value = 0;
    double currentNum = 0;
    char lastOp = '+';
    double pending = 0;
    char pendingOp = 0;
    
    for (int i = 0; i <= writePos; i++) {
        char c = clean[i];
        
        if (isdigit(c)) {
            currentNum = currentNum * 10 + (c - '0');
        }
        
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '\0') {
            if (pendingOp == '*') {
                pending *= currentNum;
                currentNum = pending;
                pendingOp = 0;
            } else if (pendingOp == '/') {
                if (currentNum == 0) return false;
                pending /= currentNum;
                currentNum = pending;
                pendingOp = 0;
            }
            
            if (lastOp == '+') {
                value += currentNum;
            } else if (lastOp == '-') {
                value -= currentNum;
            }
            
            if (c == '*' || c == '/') {
                pending = currentNum;
                pendingOp = c;
            } else {
                lastOp = c;
            }
            
            currentNum = 0;
        }
    }
    
    *result = (int)(value + 0.5);
    return true;
}

// check if all numbers in equation are available
static bool ValidateNumbers(const char* equation, int availableNumbers[], int availCount, 
                           int previousResults[], int prevCount) {
    char temp[256];
    strcpy(temp, equation);
    bool usedFlags[MAX_NUMBERS] = {false};
    bool usedPrev[MAX_OPERATIONS] = {false};
    
    // extract numbers
    for (int i = 0; temp[i]; i++) {
        if (isdigit(temp[i])) {
            int num = 0;
            while (isdigit(temp[i])) {
                num = num * 10 + (temp[i] - '0');
                i++;
            }
            i--; // step back one
            
            // check if available
            bool found = false;
            for (int j = 0; j < availCount; j++) {
                if (!usedFlags[j] && availableNumbers[j] == num) {
                    usedFlags[j] = true;
                    found = true;
                    break;
                }
            }
            
            if (!found) {
                // check in previous results
                for (int j = 0; j < prevCount; j++) {
                    if (!usedPrev[j] && previousResults[j] == num) {
                        usedPrev[j] = true;
                        found = true;
                        break;
                    }
                }
            }
            
            if (!found) return false;
        }
    }
    return true;
}

// handle input
void HandleCompteBonInput(HWND hwnd) {
    if (g_compteBon.solved) return;
    
    // get user's equation
    char equation[256];
    GetWindowText(g_attemptInput, equation, sizeof(equation));
    
    if (strlen(equation) == 0) {
        MessageBox(hwnd, "Please enter an equation!\nExample: 25 + 50", "Empty Input", MB_OK | MB_ICONWARNING);
        return;
    }
    
    // validate numbers are available or from previous results
    if (!ValidateNumbers(equation, g_compteBon.numbers, g_compteBon.numberCount,
                        g_compteBon.userSteps, g_compteBon.userStepCount)) {
        MessageBox(hwnd, "Invalid! You can only use:\n- Available numbers\n- Results from previous equations", 
                   "Invalid Numbers", MB_OK | MB_ICONWARNING);
        return;
    }
    
    int result = 0;
    if (!EvaluateExpression(equation, &result)) {
        MessageBox(hwnd, "Invalid equation! Check your syntax.", "Error", MB_OK | MB_ICONWARNING);
        return;
    }
    
    // add to user steps
    if (g_compteBon.userStepCount < MAX_OPERATIONS) {
        g_compteBon.userSteps[g_compteBon.userStepCount++] = result;
    }
    
    g_appState.attemptCount++;
    
    // check if reached target
    if (result == g_compteBon.target) {
        g_compteBon.solved = true;
        
        // calculate and record completion
        int timeElapsed = (int)difftime(time(NULL), g_appState.challengeStartTime);
        CompleteChallenge(CHALLENGE_COMPTE_BON, timeElapsed, g_appState.attemptCount, true);
        
        char msg[200];
        sprintf(msg, "Congratulations! You reached %d in %d steps!", g_compteBon.target, g_compteBon.userStepCount);
        MessageBox(hwnd, msg, "Success! 🎉", MB_OK | MB_ICONINFORMATION);
    } else {
        char msg[150];
        sprintf(msg, "%s = %d\n\nKeep going! Target: %d", equation, result, g_compteBon.target);
        MessageBox(hwnd, msg, "Step Added", MB_OK | MB_ICONINFORMATION);
    }
    
    SetWindowText(g_attemptInput, "");
    InvalidateRect(hwnd, NULL, TRUE);
}

// paint challenge
void PaintCompteBon(HDC hdc) {
    // premium dark gradient background
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 15 + (i * 20 / WINDOW_HEIGHT);
        int g = 15 + (i * 30 / WINDOW_HEIGHT);
        int b = 25 + (i * 45 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // header panel with glow
    RECT headerBox = {50, 20, 950, 90};
    for (int i = 3; i >= 0; i--) {
        RECT glowRect = {headerBox.left - i, headerBox.top - i, 
                         headerBox.right + i, headerBox.bottom + i};
        HPEN glowPen = CreatePen(PS_SOLID, 1, RGB(52 - i * 10, 152 - i * 20, 219 - i * 30));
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
    
    // title with glow effect
    HFONT titleFont = CreateFont(38, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    SetBkMode(hdc, TRANSPARENT);
    
    RECT titleRect = {50, 35, 950, 75};
    SetTextColor(hdc, RGB(52, 152, 219));
    DrawText(hdc, "NUMBER TARGET", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SetTextColor(hdc, RGB(236, 240, 241));
    titleRect.top += 1; titleRect.bottom += 1;
    DrawText(hdc, "NUMBER TARGET", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // instructions banner
    RECT instrBanner = {200, 105, 800, 132};
    HBRUSH instrBrush = CreateSolidBrush(RGB(41, 128, 185));
    FillRect(hdc, &instrBanner, instrBrush);
    DeleteObject(instrBrush);
    
    HFONT instrFont = CreateFont(14, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, instrFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "Enter an equation using the numbers below (e.g., 25 + 50 * 2)", 
             -1, &instrBanner, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(instrFont);
    
    // numbers section header
    RECT numbersHeader = {80, 150, 280, 175};
    HFONT labelFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, labelFont);
    SetTextColor(hdc, RGB(52, 152, 219));
    DrawText(hdc, "AVAILABLE NUMBERS", -1, &numbersHeader, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    
    // target section header
    RECT targetHeader = {620, 150, 750, 175};
    DrawText(hdc, "TARGET", -1, &targetHeader, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(labelFont);
    
    // draw number cards with modern styling
    int cardY = 185;
    int cardW = 70;
    int cardH = 60;
    HFONT numberFont = CreateFont(26, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, numberFont);
    
    for (int i = 0; i < g_compteBon.numberCount; i++) {
        int cardX = 90 + i * 85;
        RECT cardRect = {cardX, cardY, cardX + cardW, cardY + cardH};
        
        // card shadow
        RECT shadowRect = {cardX + 3, cardY + 3, cardX + cardW + 3, cardY + cardH + 3};
        HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &shadowRect, shadowBrush);
        DeleteObject(shadowBrush);
        
        // card background
        HBRUSH cardBrush = CreateSolidBrush(RGB(44, 62, 80));
        FillRect(hdc, &cardRect, cardBrush);
        DeleteObject(cardBrush);
        
        // card border
        HPEN cardPen = CreatePen(PS_SOLID, 2, RGB(52, 152, 219));
        HPEN oldPen2 = (HPEN)SelectObject(hdc, cardPen);
        SelectObject(hdc, GetStockObject(NULL_BRUSH));
        RoundRect(hdc, cardX, cardY, cardX + cardW, cardY + cardH, 8, 8);
        SelectObject(hdc, oldPen2);
        DeleteObject(cardPen);
        
        // draw number
        char numStr[10];
        sprintf(numStr, "%d", g_compteBon.numbers[i]);
        SetTextColor(hdc, RGB(236, 240, 241));
        DrawText(hdc, numStr, -1, &cardRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    }
    
    // draw target card (larger and highlighted)
    int targetX = 650;
    int targetW = 100;
    int targetH = 80;
    RECT targetCard = {targetX, cardY - 10, targetX + targetW, cardY - 10 + targetH};
    
    // target shadow
    RECT targetShadow = {targetX + 4, cardY - 6, targetX + targetW + 4, cardY - 6 + targetH};
    HBRUSH tShadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &targetShadow, tShadowBrush);
    DeleteObject(tShadowBrush);
    
    // target background with golden glow
    HBRUSH targetBrush = CreateSolidBrush(RGB(241, 196, 15));
    FillRect(hdc, &targetCard, targetBrush);
    DeleteObject(targetBrush);
    
    // target border
    HPEN targetPen = CreatePen(PS_SOLID, 3, RGB(243, 156, 18));
    HPEN oldPen3 = (HPEN)SelectObject(hdc, targetPen);
    SelectObject(hdc, GetStockObject(NULL_BRUSH));
    RoundRect(hdc, targetCard.left, targetCard.top, targetCard.right, targetCard.bottom, 10, 10);
    SelectObject(hdc, oldPen3);
    DeleteObject(targetPen);
    
    // draw target number
    HFONT targetFont = CreateFont(36, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, targetFont);
    char targetStr[10];
    sprintf(targetStr, "%d", g_compteBon.target);
    SetTextColor(hdc, RGB(44, 62, 80));
    DrawText(hdc, targetStr, -1, &targetCard, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(targetFont);
    DeleteObject(numberFont);
    
    // solution panel with shadow
    RECT solutionShadow = {95, 295, 910, 530};
    HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &solutionShadow, shadowBrush);
    DeleteObject(shadowBrush);
    
    RECT solutionPanel = {90, 290, 905, 525};
    HBRUSH panelBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &solutionPanel, panelBrush);
    DeleteObject(panelBrush);
    
    HPEN panelPen = CreatePen(PS_SOLID, 2, RGB(52, 152, 219));
    HPEN oldPen = (HPEN)SelectObject(hdc, panelPen);
    HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
    SelectObject(hdc, nullBrush);
    RoundRect(hdc, solutionPanel.left, solutionPanel.top, 
              solutionPanel.right, solutionPanel.bottom, 10, 10);
    SelectObject(hdc, oldPen);
    DeleteObject(panelPen);
    
    // solution header bar
    RECT solutionHeaderRect = {90, 290, 280, 317};
    HBRUSH solutionHeaderBrush = CreateSolidBrush(RGB(52, 152, 219));
    FillRect(hdc, &solutionHeaderRect, solutionHeaderBrush);
    DeleteObject(solutionHeaderBrush);
    
    RoundRect(hdc, solutionHeaderRect.left, solutionHeaderRect.top,
              solutionHeaderRect.right, solutionHeaderRect.bottom, 8, 8);
    
    HFONT solutionFont = CreateFont(15, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, solutionFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "YOUR PROGRESS", -1, &solutionHeaderRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(solutionFont);
    
    int stepY = 340;
    HFONT stepFont = CreateFont(20, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Consolas");
    SelectObject(hdc, stepFont);
    
    // draw user's steps in green
    if (g_compteBon.userStepCount > 0) {
        SetTextColor(hdc, RGB(46, 204, 113));
        HFONT labelFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, labelFont);
        RECT labelRect = {110, stepY, 880, stepY + 20};
        DrawText(hdc, "Your Steps:", -1, &labelRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(labelFont);
        stepY += 25;
        
        SelectObject(hdc, stepFont);
        for (int i = 0; i < g_compteBon.userStepCount && i < 6; i++) {
            char line[100];
            sprintf(line, "  Step %d → Result: %d", i + 1, g_compteBon.userSteps[i]);
            
            RECT lineRect = {110, stepY, 880, stepY + 25};
            DrawText(hdc, line, -1, &lineRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            stepY += 28;
        }
        stepY += 10;
    }
    
    // draw hint steps in yellow
    if (g_compteBon.hintStepsRevealed > 0) {
        SetTextColor(hdc, RGB(241, 196, 15));
        HFONT labelFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, labelFont);
        RECT labelRect = {110, stepY, 880, stepY + 20};
        DrawText(hdc, "Hints:", -1, &labelRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(labelFont);
        stepY += 25;
        
        SelectObject(hdc, stepFont);
        for (int i = 0; i < g_compteBon.hintStepsRevealed && i < 6; i++) {
            const char* opStr = "";
            switch (g_compteBon.solution[i].op) {
                case OP_ADD: opStr = "+"; break;
                case OP_SUB: opStr = "-"; break;
                case OP_MUL: opStr = "*"; break;
                case OP_DIV: opStr = "/"; break;
            }
            
            char line[100];
            sprintf(line, "  %d %s %d = %d",
                g_compteBon.solution[i].operand1,
                opStr,
                g_compteBon.solution[i].operand2,
                g_compteBon.solution[i].result);
            
            RECT lineRect = {110, stepY, 880, stepY + 25};
            DrawText(hdc, line, -1, &lineRect, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
            stepY += 28;
        }
    }
    
    // show instructions if no progress yet
    if (g_compteBon.userStepCount == 0 && g_compteBon.hintStepsRevealed == 0) {
        HFONT hintFont = CreateFont(18, 0, 0, 0, FW_NORMAL, TRUE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, hintFont);
        SetTextColor(hdc, RGB(149, 165, 166));
        RECT hintRect = {110, 360, 880, 480};
        DrawText(hdc, "Enter equations one at a time.\nYou can use previous results in new equations!\n\nExample:\n  25 + 50\n  75 * 2", 
                 -1, &hintRect, DT_CENTER | DT_WORDBREAK);
        DeleteObject(hintFont);
    }
    
    DeleteObject(stepFont);
    
    // draw styled buttons
    RECT checkBtn = {730, 620, 880, 670};
    RECT hintBtn = {910, 620, 1060, 670};
    RECT solveBtn = {100, 680, 250, 730};
    RECT backBtn = {1030, 680, 1180, 730};
    
    DrawStyledButton(hdc, checkBtn, "CHECK", g_compteBon.solved ? RGB(100, 100, 100) : RGB(46, 204, 113), false);
    DrawStyledButton(hdc, hintBtn, "HINT", RGB(52, 152, 219), false);
    
    // solve button - only enabled after 3 hints
    COLORREF solveColor = g_compteBon.hintsUsed >= 3 ? RGB(241, 196, 15) : RGB(80, 80, 80);
    DrawStyledButton(hdc, solveBtn, "SOLVE", solveColor, false);
    DrawStyledButton(hdc, backBtn, "BACK", RGB(231, 76, 60), false);
    
    // show hint counter
    if (g_compteBon.hintsUsed < 3) {
        RECT hintCountRect = {100, 730, 250, 755};
        HFONT hintCountFont = CreateFont(14, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, hintCountFont);
        SetTextColor(hdc, RGB(150, 150, 150));
        char hintText[50];
        sprintf(hintText, "(%d/3 hints)", g_compteBon.hintsUsed);
        DrawText(hdc, hintText, -1, &hintCountRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(hintCountFont);
    }
    
    // input label
    RECT inputLabelRect = {80, 625, 240, 655};
    HFONT inputLabelFont = CreateFont(18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, inputLabelFont);
    SetTextColor(hdc, RGB(200, 200, 200));
    DrawText(hdc, "Your Equation:", -1, &inputLabelRect, DT_RIGHT | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(inputLabelFont);
}

// cleanup
void CleanupCompteBon() {
    memset(&g_compteBon, 0, sizeof(CompteBonState));
}
