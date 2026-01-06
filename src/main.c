#include "../include/common.h"
#include "../include/ui.h"
#include "../include/compte_bon.h"
#include "../include/mastermind.h"
#include "../include/robot.h"
#include "../include/sorting.h"
#include "../include/maze.h"

// global application state
AppState g_appState = {0};

// window procedure forward declaration
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

// entry point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // register window class
    WNDCLASSEX wc = {0};
    wc.cbSize = sizeof(WNDCLASSEX);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = "ArenaWindowClass";
    
    if (!RegisterClassEx(&wc)) {
        MessageBox(NULL, "Window Registration Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }
    
    // create window
    HWND hwnd = CreateWindowEx(
        0,
        "ArenaWindowClass",
        APP_TITLE,
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        NULL, NULL, hInstance, NULL
    );
    
    if (!hwnd) {
        MessageBox(NULL, "Window Creation Failed!", "Error", MB_ICONEXCLAMATION | MB_OK);
        return 0;
    }
    
    // initialize application state
    g_appState.mainWindow = hwnd;
    g_appState.hInstance = hInstance;
    g_appState.currentChallenge = CHALLENGE_NONE;
    strcpy(g_appState.currentUser, "Player");
    g_appState.sessionCount = 0;
    g_appState.usernameEntered = false;
    g_appState.allGamesCompleted = false;
    memset(&g_appState.currentSession, 0, sizeof(PlayerSession));
    
    // load sessions from file
    LoadSessions();
    
    // show window
    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);
    
    // message loop
    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    
    // save sessions before exit
    SaveSessions();
    
    return msg.wParam;
}

// window procedure
LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE:
            // show username screen first if not entered
            if (!g_appState.usernameEntered) {
                ShowUsernameScreen(hwnd);
                
                // create username input
                CreateWindow("EDIT", "",
                    WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER | ES_AUTOHSCROLL,
                    260, 315, 475, 40,
                    hwnd, (HMENU)ID_EDIT_USERNAME, g_appState.hInstance, NULL);
                
                // create Start button
                CreateWindow("BUTTON", "START PLAYING",
                    WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON,
                    350, 480, 300, 60,
                    hwnd, (HMENU)ID_BTN_START, g_appState.hInstance, NULL);
            } else {
                ShowMainMenu(hwnd);
            }
            // set timer for animations (100ms)
            SetTimer(hwnd, 1, 100, NULL);
            break;
            
        case WM_TIMER:
            // handle animations
            if (g_appState.currentChallenge == CHALLENGE_ROBOT && g_robot.animating) {
                AnimateRobot(hwnd);
            }
            break;
            
        case WM_KEYDOWN:
            // handle Enter key for username and game submissions
            if (wParam == VK_RETURN) {
                if (!g_appState.usernameEntered) {
                    // submit username
                    SendMessage(hwnd, WM_COMMAND, ID_BTN_START, 0);
                } else if (g_appState.currentChallenge == CHALLENGE_COMPTE_BON ||
                          g_appState.currentChallenge == CHALLENGE_MASTERMIND) {
                    // submit guess in number games
                    SendMessage(hwnd, WM_COMMAND, ID_BTN_SUBMIT, 0);
                }
            }
            // handle maze keyboard controls
            if (g_appState.currentChallenge == CHALLENGE_MAZE) {
                HandleMazeKeyboard(wParam);
                InvalidateRect(hwnd, NULL, TRUE);
            }
            break;
            
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case ID_BTN_START: {
                    // get username from input
                    char username[MAX_USERNAME];
                    GetWindowText(GetDlgItem(hwnd, ID_EDIT_USERNAME), username, MAX_USERNAME);
                    
                    if (strlen(username) == 0) {
                        MessageBox(hwnd, "Please enter your name!", "Name Required", MB_OK | MB_ICONWARNING);
                    } else {
                        strcpy(g_appState.currentUser, username);
                        g_appState.usernameEntered = true;
                        g_appState.allGamesCompleted = false;
                        
                        // initialize new session
                        memset(&g_appState.currentSession, 0, sizeof(PlayerSession));
                        strcpy(g_appState.currentSession.username, username);
                        
                        ShowMainMenu(hwnd);
                        InvalidateRect(hwnd, NULL, TRUE);
                    }
                    break;
                }
                    
                case ID_BTN_COMPTE_BON:
                    if (!g_appState.usernameEntered) {
                        MessageBox(hwnd, "Please enter your name first!", "Name Required", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    g_appState.currentChallenge = CHALLENGE_COMPTE_BON;
                    g_appState.challengeStartTime = time(NULL);
                    g_appState.attemptCount = 0;
                    InitCompteBon(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_MASTERMIND:
                    if (!g_appState.usernameEntered) {
                        MessageBox(hwnd, "Please enter your name first!", "Name Required", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    g_appState.currentChallenge = CHALLENGE_MASTERMIND;
                    g_appState.challengeStartTime = time(NULL);
                    g_appState.attemptCount = 0;
                    InitMastermind(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_ROBOT:
                    if (!g_appState.usernameEntered) {
                        MessageBox(hwnd, "Please enter your name first!", "Name Required", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    g_appState.currentChallenge = CHALLENGE_ROBOT;
                    g_appState.challengeStartTime = time(NULL);
                    g_appState.attemptCount = 0;
                    InitRobot(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_SORTING:
                    if (!g_appState.usernameEntered) {
                        MessageBox(hwnd, "Please enter your name first!", "Name Required", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    g_appState.currentChallenge = CHALLENGE_SORTING;
                    g_appState.challengeStartTime = time(NULL);
                    g_appState.attemptCount = 0;
                    InitSorting(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_MAZE:
                    if (!g_appState.usernameEntered) {
                        MessageBox(hwnd, "Please enter your name first!", "Name Required", MB_OK | MB_ICONWARNING);
                        break;
                    }
                    g_appState.currentChallenge = CHALLENGE_MAZE;
                    g_appState.challengeStartTime = time(NULL);
                    g_appState.attemptCount = 0;
                    InitMaze(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_SCORES:
                    if (!g_appState.allGamesCompleted) {
                        MessageBox(hwnd, "Complete all 5 games to view leaderboard!", "Not Ready", MB_OK | MB_ICONINFORMATION);
                        break;
                    }
                    g_appState.currentChallenge = CHALLENGE_NONE;
                    ShowScoresScreen(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_BACK:
                    // cleanup current challenge
                    switch (g_appState.currentChallenge) {
                        case CHALLENGE_COMPTE_BON: CleanupCompteBon(); break;
                        case CHALLENGE_MASTERMIND: CleanupMastermind(); break;
                        case CHALLENGE_ROBOT: CleanupRobot(); break;
                        case CHALLENGE_SORTING: CleanupSorting(); break;
                        case CHALLENGE_MAZE: CleanupMaze(); break;
                    }
                    g_appState.currentChallenge = CHALLENGE_NONE;
                    ShowMainMenu(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_SUBMIT:
                    g_appState.attemptCount++;
                    if (g_appState.currentChallenge == CHALLENGE_COMPTE_BON) {
                        HandleCompteBonInput(hwnd);
                    } else if (g_appState.currentChallenge == CHALLENGE_MASTERMIND) {
                        HandleMastermindInput(hwnd);
                    }
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_RESET:
                    switch (g_appState.currentChallenge) {
                        case CHALLENGE_ROBOT: ResetRobotGrid(); break;
                        case CHALLENGE_SORTING: ResetSorting(); break;
                        case CHALLENGE_MAZE: ResetMaze(); break;
                    }
                    InvalidateRect(hwnd, NULL, TRUE);
                    break;
                    
                case ID_BTN_SOLVE:
                    if (g_appState.currentChallenge == CHALLENGE_ROBOT) {
                        SolveRobotPath();
                        InvalidateRect(hwnd, NULL, TRUE);
                    }
                    break;
            }
            break;
            
        case WM_LBUTTONDOWN: {
            int x = LOWORD(lParam);
            int y = HIWORD(lParam);
            
            // handle main menu clicks
            if (g_appState.currentChallenge == CHALLENGE_NONE && !GetDlgItem(hwnd, ID_BTN_BACK)) {
                // new card layout positions (matching PaintMainMenu)
                int cardW = 280;
                int cardH = 130;
                int grid2Cols[] = {180, 540, 180, 540, 360};
                int grid2Rows[] = {180, 180, 340, 340, 500};
                
                // check challenge cards (0-4)
                for (int i = 0; i < 5; i++) {
                    int cx = grid2Cols[i];
                    int cy = grid2Rows[i];
                    int cw = (i == 4) ? cardW * 2 + 80 : cardW;
                    
                    RECT cardRect = {cx, cy, cx + cw, cy + cardH};
                    if (x >= cardRect.left && x <= cardRect.right && 
                        y >= cardRect.top && y <= cardRect.bottom) {
                        switch (i) {
                            case 0: SendMessage(hwnd, WM_COMMAND, ID_BTN_COMPTE_BON, 0); break;
                            case 1: SendMessage(hwnd, WM_COMMAND, ID_BTN_MASTERMIND, 0); break;
                            case 2: SendMessage(hwnd, WM_COMMAND, ID_BTN_ROBOT, 0); break;
                            case 3: SendMessage(hwnd, WM_COMMAND, ID_BTN_SORTING, 0); break;
                            case 4: SendMessage(hwnd, WM_COMMAND, ID_BTN_MAZE, 0); break;
                        }
                        break;
                    }
                }
                
                // check leaderboard button
                RECT leaderRect = {635, 643, 915, 673};
                if (x >= leaderRect.left && x <= leaderRect.right && 
                    y >= leaderRect.top && y <= leaderRect.bottom) {
                    SendMessage(hwnd, WM_COMMAND, ID_BTN_SCORES, 0);
                }
            }
            // handle challenge-specific clicks
            else if (g_appState.currentChallenge == CHALLENGE_COMPTE_BON) {
                // check button: 730, 620, 880, 670
                if (x >= 730 && x <= 880 && y >= 620 && y <= 670) {
                    HandleCompteBonInput(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                }
                // hint button: 910, 620, 1060, 670
                else if (x >= 910 && x <= 1060 && y >= 620 && y <= 670) {
                    // show solution as hint (one step at a time)
                    if (!g_compteBon.solved) {
                        // generate solution if not already done
                        if (g_compteBon.solutionLength == 0) {
                            bool canSolve = SolveCompteBon(g_compteBon.numbers, g_compteBon.numberCount,
                                                           g_compteBon.target, g_compteBon.solution,
                                                           &g_compteBon.solutionLength);
                            if (!canSolve) {
                                MessageBox(hwnd, "No solution exists with these numbers.", "No Solution", MB_OK | MB_ICONINFORMATION);
                                InvalidateRect(hwnd, NULL, TRUE);
                                return 0;
                            }
                        }
                        
                        // reveal one more step
                        if (g_compteBon.hintStepsRevealed < g_compteBon.solutionLength) {
                            g_compteBon.hintStepsRevealed++;
                            g_compteBon.hintsUsed++;
                            
                            const char* opStr = "";
                            switch (g_compteBon.solution[g_compteBon.hintStepsRevealed - 1].op) {
                                case OP_ADD: opStr = "+"; break;
                                case OP_SUB: opStr = "-"; break;
                                case OP_MUL: opStr = "*"; break;
                                case OP_DIV: opStr = "/"; break;
                            }
                            
                            char msg[200];
                            sprintf(msg, "Hint %d: %d %s %d = %d\n\n%s",
                                    g_compteBon.hintsUsed,
                                    g_compteBon.solution[g_compteBon.hintStepsRevealed - 1].operand1,
                                    opStr,
                                    g_compteBon.solution[g_compteBon.hintStepsRevealed - 1].operand2,
                                    g_compteBon.solution[g_compteBon.hintStepsRevealed - 1].result,
                                    g_compteBon.hintsUsed >= 3 ? "SOLVE button unlocked!" : "");
                            MessageBox(hwnd, msg, "Hint Revealed", MB_OK | MB_ICONINFORMATION);
                        } else {
                            MessageBox(hwnd, "All solution steps already revealed!", "No More Hints", MB_OK | MB_ICONINFORMATION);
                        }
                        InvalidateRect(hwnd, NULL, TRUE);
                    }
                }
                // solve button: 100, 680, 250, 730
                else if (x >= 100 && x <= 250 && y >= 680 && y <= 730) {
                    if (g_compteBon.hintsUsed >= 3 && !g_compteBon.solved) {
                        g_compteBon.solved = true;
                        
                        // calculate and record completion with penalty
                        int timeElapsed = (int)difftime(time(NULL), g_appState.challengeStartTime);
                        CompleteChallenge(CHALLENGE_COMPTE_BON, timeElapsed, g_appState.attemptCount + 10, true);
                        
                        MessageBox(hwnd, "Challenge auto-solved!\n\n(Note: Using auto-solve adds a penalty to your score)", "Auto-Solved", MB_OK | MB_ICONINFORMATION);
                        InvalidateRect(hwnd, NULL, TRUE);
                    } else if (g_compteBon.hintsUsed < 3) {
                        char msg[100];
                        sprintf(msg, "Use %d more hint%s to unlock the SOLVE button.", 
                                3 - g_compteBon.hintsUsed, 
                                (3 - g_compteBon.hintsUsed) == 1 ? "" : "s");
                        MessageBox(hwnd, msg, "Locked", MB_OK | MB_ICONINFORMATION);
                    }
                }
                // back button: 1030, 680, 1180, 730
                else if (x >= 1030 && x <= 1180 && y >= 680 && y <= 730) {
                    SendMessage(hwnd, WM_COMMAND, ID_BTN_BACK, 0);
                }
            }
            else if (g_appState.currentChallenge == CHALLENGE_MASTERMIND) {
                // submit button: 820, 650, 970, 710
                if (x >= 820 && x <= 970 && y >= 650 && y <= 710) {
                    g_appState.attemptCount++;
                    HandleMastermindInput(hwnd);
                    InvalidateRect(hwnd, NULL, TRUE);
                }
                // back button: 1030, 680, 1180, 730
                else if (x >= 1030 && x <= 1180 && y >= 680 && y <= 730) {
                    SendMessage(hwnd, WM_COMMAND, ID_BTN_BACK, 0);
                }
            }
            else if (g_appState.currentChallenge == CHALLENGE_ROBOT) {
                // solve button: 650, 680, 800, 730
                if (x >= 650 && x <= 800 && y >= 680 && y <= 730) {
                    SolveRobotPath();
                    InvalidateRect(hwnd, NULL, TRUE);
                }
                // reset button: 810, 680, 960, 730
                else if (x >= 810 && x <= 960 && y >= 680 && y <= 730) {
                    ResetRobotGrid();
                    InvalidateRect(hwnd, NULL, TRUE);
                }
                // back button: 1030, 680, 1180, 730
                else if (x >= 1030 && x <= 1180 && y >= 680 && y <= 730) {
                    SendMessage(hwnd, WM_COMMAND, ID_BTN_BACK, 0);
                }
                // grid clicks
                else {
                    HandleRobotClick(x, y);
                    InvalidateRect(hwnd, NULL, TRUE);
                }
            }
            else if (g_appState.currentChallenge == CHALLENGE_SORTING) {
                // new Array button: 100, 680, 250, 730
                if (x >= 100 && x <= 250 && y >= 680 && y <= 730) {
                    ResetSorting();
                    InvalidateRect(hwnd, NULL, TRUE);
                }
                // back button: 1030, 680, 1180, 730
                else if (x >= 1030 && x <= 1180 && y >= 680 && y <= 730) {
                    SendMessage(hwnd, WM_COMMAND, ID_BTN_BACK, 0);
                }
                // bar clicks
                else {
                    HandleSortingClick(x, y);
                    InvalidateRect(hwnd, NULL, TRUE);
                }
            }
            else if (g_appState.currentChallenge == CHALLENGE_MAZE) {
                // new Maze button: 650, 680, 800, 730
                if (x >= 650 && x <= 800 && y >= 680 && y <= 730) {
                    ResetMaze();
                    InvalidateRect(hwnd, NULL, TRUE);
                }
                // back button: 1030, 680, 1180, 730
                else if (x >= 1030 && x <= 1180 && y >= 680 && y <= 730) {
                    SendMessage(hwnd, WM_COMMAND, ID_BTN_BACK, 0);
                }
            }
            break;
        }
        
        case WM_VSCROLL: {
            // handle scrolling for scores screen
            if (g_appState.currentChallenge == CHALLENGE_NONE && GetDlgItem(hwnd, ID_BTN_BACK)) {
                SCROLLINFO si;
                si.cbSize = sizeof(si);
                si.fMask = SIF_ALL;
                GetScrollInfo(hwnd, SB_VERT, &si);
                
                int oldPos = si.nPos;
                
                switch (LOWORD(wParam)) {
                    case SB_LINEUP:   si.nPos -= 1; break;
                    case SB_LINEDOWN: si.nPos += 1; break;
                    case SB_PAGEUP:   si.nPos -= si.nPage; break;
                    case SB_PAGEDOWN: si.nPos += si.nPage; break;
                    case SB_THUMBTRACK: si.nPos = si.nTrackPos; break;
                }
                
                si.fMask = SIF_POS;
                SetScrollInfo(hwnd, SB_VERT, &si, TRUE);
                GetScrollInfo(hwnd, SB_VERT, &si);
                
                if (si.nPos != oldPos) {
                    InvalidateRect(hwnd, NULL, TRUE);
                }
            }
            break;
        }
            
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            
            // set background
            RECT clientRect;
            GetClientRect(hwnd, &clientRect);
            HBRUSH bgBrush = CreateSolidBrush(RGB(240, 240, 240));
            FillRect(hdc, &clientRect, bgBrush);
            DeleteObject(bgBrush);
            
            // paint based on current screen
            switch (g_appState.currentChallenge) {
                case CHALLENGE_NONE:
                    // check if we're showing username entry
                    if (!g_appState.usernameEntered) {
                        PaintUsernameScreen(hdc);
                    }
                    // check if we're showing scores
                    else if (GetDlgItem(hwnd, ID_BTN_BACK)) {
                        PaintScoresScreen(hdc);
                    } else {
                        PaintMainMenu(hdc);
                    }
                    break;
                case CHALLENGE_COMPTE_BON: PaintCompteBon(hdc); break;
                case CHALLENGE_MASTERMIND: PaintMastermind(hdc); break;
                case CHALLENGE_ROBOT: PaintRobot(hdc); break;
                case CHALLENGE_SORTING: PaintSorting(hdc); break;
                case CHALLENGE_MAZE: PaintMaze(hdc); break;
            }
            
            EndPaint(hwnd, &ps);
            break;
        }
        
        case WM_DESTROY:
            SaveSessions();
            PostQuitMessage(0);
            break;
            
        default:
            return DefWindowProc(hwnd, uMsg, wParam, lParam);
    }
    
    return 0;
}
