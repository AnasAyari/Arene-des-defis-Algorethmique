#include "../include/robot.h"
#include "../include/ui.h"

RobotState g_robot = {0};

// queue for bfs
typedef struct {
    Point points[GRID_SIZE * GRID_SIZE];
    int front, rear;
} Queue;

static void InitQueue(Queue* q) {
    q->front = q->rear = 0;
}

static bool IsQueueEmpty(Queue* q) {
    return q->front == q->rear;
}

static void Enqueue(Queue* q, Point p) {
    q->points[q->rear++] = p;
}

static Point Dequeue(Queue* q) {
    return q->points[q->front++];
}

// bfs pathfinding
static bool FindPath() {
    if (g_robot.start.x == -1 || g_robot.goal.x == -1) return false;
    
    Queue queue;
    InitQueue(&queue);
    
    bool visited[GRID_SIZE][GRID_SIZE] = {false};
    Point parent[GRID_SIZE][GRID_SIZE];
    
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            parent[i][j].x = -1;
            parent[i][j].y = -1;
        }
    }
    
    Enqueue(&queue, g_robot.start);
    visited[g_robot.start.y][g_robot.start.x] = true;
    
    int dx[] = {0, 0, 1, -1};
    int dy[] = {-1, 1, 0, 0};
    Direction dirs[] = {DIR_NORTH, DIR_SOUTH, DIR_EAST, DIR_WEST};
    
    bool found = false;
    
    while (!IsQueueEmpty(&queue)) {
        Point current = Dequeue(&queue);
        
        if (current.x == g_robot.goal.x && current.y == g_robot.goal.y) {
            found = true;
            break;
        }
        
        for (int i = 0; i < 4; i++) {
            int nx = current.x + dx[i];
            int ny = current.y + dy[i];
            
            if (nx >= 0 && nx < GRID_SIZE && ny >= 0 && ny < GRID_SIZE &&
                !visited[ny][nx] && g_robot.grid[ny][nx] != CELL_WALL) {
                visited[ny][nx] = true;
                parent[ny][nx] = current;
                Point next = {nx, ny};
                Enqueue(&queue, next);
            }
        }
    }
    
    if (!found) return false;
    
    // reconstruct path
    g_robot.pathLength = 0;
    Point current = g_robot.goal;
    Direction path[MAX_PATH];
    
    while (current.x != g_robot.start.x || current.y != g_robot.start.y) {
        Point prev = parent[current.y][current.x];
        
        if (current.x > prev.x) path[g_robot.pathLength++] = DIR_EAST;
        else if (current.x < prev.x) path[g_robot.pathLength++] = DIR_WEST;
        else if (current.y > prev.y) path[g_robot.pathLength++] = DIR_SOUTH;
        else path[g_robot.pathLength++] = DIR_NORTH;
        
        current = prev;
    }
    
    // reverse path
    for (int i = 0; i < g_robot.pathLength; i++) {
        g_robot.path[i] = path[g_robot.pathLength - 1 - i];
    }
    
    return true;
}

// init challenge
void InitRobot(HWND hwnd) {
    DestroyAllControls();
    
    // initialize state
    memset(&g_robot, 0, sizeof(RobotState));
    g_robot.start.x = -1;
    g_robot.start.y = -1;
    g_robot.goal.x = -1;
    g_robot.goal.y = -1;
    
    // create empty grid
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            g_robot.grid[i][j] = CELL_EMPTY;
        }
    }
    
    // create scrollable listbox for path moves
    CreateWindowEx(WS_EX_CLIENTEDGE, "LISTBOX", "",
        WS_VISIBLE | WS_CHILD | WS_VSCROLL | LBS_NOINTEGRALHEIGHT,
        630, 400, 290, 250,
        hwnd, (HMENU)ID_EDIT_INPUT, g_appState.hInstance, NULL);
}

// handle click
void HandleRobotClick(int x, int y) {
    int gridX = 100;
    int gridY = 150;
    
    if (x < gridX || y < gridY) return;
    
    int col = (x - gridX) / CELL_SIZE;
    int row = (y - gridY) / CELL_SIZE;
    
    if (col >= GRID_SIZE || row >= GRID_SIZE) return;
    
    // get keyboard state for modifiers
    bool shift = GetKeyState(VK_SHIFT) & 0x8000;
    bool ctrl = GetKeyState(VK_CONTROL) & 0x8000;
    
    if (shift) {
        // set start
        if (g_robot.start.x != -1) {
            g_robot.grid[g_robot.start.y][g_robot.start.x] = CELL_EMPTY;
        }
        g_robot.start.x = col;
        g_robot.start.y = row;
        g_robot.grid[row][col] = CELL_START;
    } else if (ctrl) {
        // set goal
        if (g_robot.goal.x != -1) {
            g_robot.grid[g_robot.goal.y][g_robot.goal.x] = CELL_EMPTY;
        }
        g_robot.goal.x = col;
        g_robot.goal.y = row;
        g_robot.grid[row][col] = CELL_GOAL;
    } else {
        // toggle wall
        if (g_robot.grid[row][col] == CELL_EMPTY) {
            g_robot.grid[row][col] = CELL_WALL;
        } else if (g_robot.grid[row][col] == CELL_WALL) {
            g_robot.grid[row][col] = CELL_EMPTY;
        }
    }
}

// solve path
void SolveRobotPath() {
    g_robot.solved = FindPath();
    g_robot.currentStep = 0;
    
    if (g_robot.solved) {
        g_robot.animating = true;
        
        // populate listbox with path moves
        HWND listbox = GetDlgItem(g_appState.mainWindow, ID_EDIT_INPUT);
        if (listbox) {
            SendMessage(listbox, LB_RESETCONTENT, 0, 0);
            
            const char* dirNames[] = {"North", "South", "East", "West"};
            char buffer[50];
            
            sprintf(buffer, "PATH FOUND! Length: %d steps", g_robot.pathLength);
            SendMessage(listbox, LB_ADDSTRING, 0, (LPARAM)buffer);
            SendMessage(listbox, LB_ADDSTRING, 0, (LPARAM)"");
            SendMessage(listbox, LB_ADDSTRING, 0, (LPARAM)"=== MOVES ===");
            
            for (int i = 0; i < g_robot.pathLength; i++) {
                sprintf(buffer, "%d. Move %s", i + 1, dirNames[g_robot.path[i]]);
                SendMessage(listbox, LB_ADDSTRING, 0, (LPARAM)buffer);
            }
        }
        
        int timeElapsed = (int)difftime(time(NULL), g_appState.challengeStartTime);
        int points = 50 + (MAX_PATH - g_robot.pathLength) / 10;
        if (timeElapsed < 45) points += 40;
        
        CompleteChallenge(CHALLENGE_ROBOT, timeElapsed, 1, true);
    } else {
        // show no path found message
        HWND listbox = GetDlgItem(g_appState.mainWindow, ID_EDIT_INPUT);
        if (listbox) {
            SendMessage(listbox, LB_RESETCONTENT, 0, 0);
            SendMessage(listbox, LB_ADDSTRING, 0, (LPARAM)"NO PATH FOUND!");
            SendMessage(listbox, LB_ADDSTRING, 0, (LPARAM)"");
            SendMessage(listbox, LB_ADDSTRING, 0, (LPARAM)"Try removing some walls");
        }
    }
}

// animate robot
void AnimateRobot(HWND hwnd) {
    if (!g_robot.animating) return;
    
    if (g_robot.currentStep < g_robot.pathLength) {
        g_robot.currentStep++;
        InvalidateRect(hwnd, NULL, FALSE);
    } else {
        g_robot.animating = false;
        MessageBox(hwnd, "Robot reached destination!", "Success", MB_OK | MB_ICONINFORMATION);
    }
}

// reset grid
void ResetRobotGrid() {
    g_robot.solved = false;
    g_robot.animating = false;
    g_robot.pathLength = 0;
    g_robot.currentStep = 0;
    
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            g_robot.grid[i][j] = CELL_EMPTY;
        }
    }
    
    g_robot.start.x = -1;
    g_robot.start.y = -1;
    g_robot.goal.x = -1;
    g_robot.goal.y = -1;
}

// paint challenge
void PaintRobot(HDC hdc) {
    // premium dark gradient background
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 18 + (i * 17 / WINDOW_HEIGHT);
        int g = 20 + (i * 28 / WINDOW_HEIGHT);
        int b = 28 + (i * 42 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // header panel with green theme
    RECT headerBox = {50, 15, 950, 78};
    for (int i = 3; i >= 0; i--) {
        RECT glowRect = {headerBox.left - i, headerBox.top - i, 
                         headerBox.right + i, headerBox.bottom + i};
        HPEN glowPen = CreatePen(PS_SOLID, 1, RGB(46 - i * 8, 204 - i * 25, 113 - i * 15));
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
    
    // title with glow
    HFONT titleFont = CreateFont(35, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);
    SetBkMode(hdc, TRANSPARENT);
    
    RECT titleRect = {50, 28, 950, 63};
    SetTextColor(hdc, RGB(46, 204, 113));
    DrawText(hdc, "ROBOT PATHFINDING", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SetTextColor(hdc, RGB(236, 240, 241));
    titleRect.top += 1; titleRect.bottom += 1;
    DrawText(hdc, "ROBOT PATHFINDING", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // instructions banner
    RECT instrBanner = {150, 93, 850, 118};
    HBRUSH instrBrush = CreateSolidBrush(RGB(39, 174, 96));
    FillRect(hdc, &instrBanner, instrBrush);
    DeleteObject(instrBrush);
    
    HFONT instrFont = CreateFont(13, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, instrFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "Click: Wall  |  Shift+Click: Start  |  Ctrl+Click: Goal", 
             -1, &instrBanner, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(instrFont);
    
    // grid area with shadow and modern styling
    int gridX = 100;
    int gridY = 150;
    
    // legend indicators with premium cards
    HFONT legendFont = CreateFont(13, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, legendFont);
    
    // start legend
    RECT startLegendShadow = {gridX + 2, gridY - 32, gridX + 87, gridY - 7};
    HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &startLegendShadow, shadowBrush);
    DeleteObject(shadowBrush);
    
    RECT startLegendCard = {gridX, gridY - 34, gridX + 85, gridY - 9};
    HBRUSH startCardBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &startLegendCard, startCardBrush);
    DeleteObject(startCardBrush);
    
    RECT startBox = {gridX + 3, gridY - 31, gridX + 23, gridY - 12};
    HBRUSH startBrush = CreateSolidBrush(RGB(46, 204, 113));
    FillRect(hdc, &startBox, startBrush);
    DeleteObject(startBrush);
    
    HFONT sFont = CreateFont(12, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, sFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "S", -1, &startBox, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(sFont);
    
    SelectObject(hdc, legendFont);
    SetTextColor(hdc, RGB(189, 195, 199));
    TextOut(hdc, gridX + 28, gridY - 28, "Start", 5);
    
    // goal legend
    RECT goalLegendShadow = {gridX + 97, gridY - 32, gridX + 177, gridY - 7};
    shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &goalLegendShadow, shadowBrush);
    DeleteObject(shadowBrush);
    
    RECT goalLegendCard = {gridX + 95, gridY - 34, gridX + 175, gridY - 9};
    HBRUSH goalCardBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &goalLegendCard, goalCardBrush);
    DeleteObject(goalCardBrush);
    
    RECT goalBox = {gridX + 98, gridY - 31, gridX + 118, gridY - 12};
    HBRUSH goalBrush = CreateSolidBrush(RGB(255, 107, 107));
    FillRect(hdc, &goalBox, goalBrush);
    DeleteObject(goalBrush);
    
    HFONT gFont = CreateFont(12, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, gFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "G", -1, &goalBox, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(gFont);
    
    SelectObject(hdc, legendFont);
    SetTextColor(hdc, RGB(189, 195, 199));
    TextOut(hdc, gridX + 123, gridY - 28, "Goal", 4);
    
    // wall legend
    RECT wallLegendShadow = {gridX + 187, gridY - 32, gridX + 267, gridY - 7};
    shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &wallLegendShadow, shadowBrush);
    DeleteObject(shadowBrush);
    
    RECT wallLegendCard = {gridX + 185, gridY - 34, gridX + 265, gridY - 9};
    HBRUSH wallCardBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &wallLegendCard, wallCardBrush);
    DeleteObject(wallCardBrush);
    
    RECT wallBox = {gridX + 188, gridY - 31, gridX + 208, gridY - 12};
    HBRUSH wallBrush = CreateSolidBrush(RGB(30, 30, 35));
    FillRect(hdc, &wallBox, wallBrush);
    DeleteObject(wallBrush);
    HPEN wallPen = CreatePen(PS_SOLID, 2, RGB(15, 15, 20));
    HPEN oldPen = (HPEN)SelectObject(hdc, wallPen);
    Rectangle(hdc, wallBox.left, wallBox.top, wallBox.right, wallBox.bottom);
    SelectObject(hdc, oldPen);
    DeleteObject(wallPen);
    
    SetTextColor(hdc, RGB(189, 195, 199));
    TextOut(hdc, gridX + 213, gridY - 28, "Wall", 4);
    DeleteObject(legendFont);
    
    // grid shadow
    RECT gridShadow = {gridX + 4, gridY + 4, gridX + GRID_SIZE * CELL_SIZE + 4, gridY + GRID_SIZE * CELL_SIZE + 4};
    HBRUSH gridShadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &gridShadow, gridShadowBrush);
    DeleteObject(gridShadowBrush);
    
    // grid cells with modern styling
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            RECT cellRect = {
                gridX + j * CELL_SIZE,
                gridY + i * CELL_SIZE,
                gridX + (j + 1) * CELL_SIZE,
                gridY + (i + 1) * CELL_SIZE
            };
            
            COLORREF color;
            switch (g_robot.grid[i][j]) {
                case CELL_WALL: color = RGB(30, 30, 35); break;
                case CELL_START: color = RGB(46, 204, 113); break;
                case CELL_GOAL: color = RGB(255, 107, 107); break;
                default: color = RGB(44, 62, 80); break;
            }
            
            HBRUSH brush = CreateSolidBrush(color);
            FillRect(hdc, &cellRect, brush);
            DeleteObject(brush);
            
            if (g_robot.grid[i][j] == CELL_WALL) {
                HPEN pen = CreatePen(PS_SOLID, 3, RGB(15, 15, 20));
                HPEN oldPen = (HPEN)SelectObject(hdc, pen);
                Rectangle(hdc, cellRect.left, cellRect.top, cellRect.right, cellRect.bottom);
                SelectObject(hdc, oldPen);
                DeleteObject(pen);
            } else {
                HPEN pen = CreatePen(PS_SOLID, 1, RGB(52, 73, 94));
                HPEN oldPen = (HPEN)SelectObject(hdc, pen);
                Rectangle(hdc, cellRect.left, cellRect.top, cellRect.right, cellRect.bottom);
                SelectObject(hdc, oldPen);
                DeleteObject(pen);
            }
            
            if (g_robot.grid[i][j] == CELL_START) {
                HFONT iconFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
                SelectObject(hdc, iconFont);
                SetTextColor(hdc, RGB(255, 255, 255));
                DrawText(hdc, "S", -1, &cellRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                DeleteObject(iconFont);
            } else if (g_robot.grid[i][j] == CELL_GOAL) {
                HFONT iconFont = CreateFont(16, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
                SelectObject(hdc, iconFont);
                SetTextColor(hdc, RGB(255, 255, 255));
                DrawText(hdc, "G", -1, &cellRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                DeleteObject(iconFont);
            }
        }
    }
    
    // animated robot
    if (g_robot.animating && g_robot.currentStep > 0) {
        Point robotPos = g_robot.start;
        for (int i = 0; i < g_robot.currentStep && i < g_robot.pathLength; i++) {
            switch (g_robot.path[i]) {
                case DIR_NORTH: robotPos.y--; break;
                case DIR_SOUTH: robotPos.y++; break;
                case DIR_EAST: robotPos.x++; break;
                case DIR_WEST: robotPos.x--; break;
            }
        }
        
        RECT robotRect = {
            gridX + robotPos.x * CELL_SIZE + 6,
            gridY + robotPos.y * CELL_SIZE + 6,
            gridX + (robotPos.x + 1) * CELL_SIZE - 6,
            gridY + (robotPos.y + 1) * CELL_SIZE - 6
        };
        
        HBRUSH robotBrush = CreateSolidBrush(RGB(52, 152, 219));
        HPEN robotPen = CreatePen(PS_SOLID, 3, RGB(255, 255, 255));
        HPEN oldPen = (HPEN)SelectObject(hdc, robotPen);
        SelectObject(hdc, robotBrush);
        Ellipse(hdc, robotRect.left, robotRect.top, robotRect.right, robotRect.bottom);
        SelectObject(hdc, oldPen);
        DeleteObject(robotBrush);
        DeleteObject(robotPen);
    }
    
    // info panel with premium styling
    if (g_robot.solved) {
        RECT panelShadow = {635, 285, 925, 375};
        HBRUSH pShadowBrush = CreateSolidBrush(RGB(0, 0, 0));
        FillRect(hdc, &panelShadow, pShadowBrush);
        DeleteObject(pShadowBrush);
        
        RECT panelRect = {630, 280, 920, 370};
        HBRUSH panelBrush = CreateSolidBrush(RGB(30, 39, 46));
        FillRect(hdc, &panelRect, panelBrush);
        DeleteObject(panelBrush);
        
        HPEN panelPen = CreatePen(PS_SOLID, 2, RGB(46, 204, 113));
        HPEN oldPen = (HPEN)SelectObject(hdc, panelPen);
        HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
        SelectObject(hdc, nullBrush);
        RoundRect(hdc, panelRect.left, panelRect.top, panelRect.right, panelRect.bottom, 12, 12);
        SelectObject(hdc, oldPen);
        DeleteObject(panelPen);
        
        RECT headerBar = {630, 280, 920, 315};
        HBRUSH headerBarBrush = CreateSolidBrush(RGB(46, 204, 113));
        FillRect(hdc, &headerBar, headerBarBrush);
        DeleteObject(headerBarBrush);
        RoundRect(hdc, headerBar.left, headerBar.top, headerBar.right, headerBar.bottom, 12, 12);
        
        HFONT headerFont = CreateFont(19, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, headerFont);
        SetTextColor(hdc, RGB(255, 255, 255));
        DrawText(hdc, "PATH FOUND!", -1, &headerBar, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
        DeleteObject(headerFont);
        
        HFONT infoFont = CreateFont(17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        SelectObject(hdc, infoFont);
        SetTextColor(hdc, RGB(189, 195, 199));
        
        char pathInfo[100];
        sprintf(pathInfo, "Length: %d steps", g_robot.pathLength);
        TextOut(hdc, 650, 330, pathInfo, strlen(pathInfo));
        
        SetTextColor(hdc, RGB(127, 140, 141));
        const char* scrollMsg = "All moves shown below";
        TextOut(hdc, 660, 350, scrollMsg, strlen(scrollMsg));
        
        DeleteObject(infoFont);
    }
    
    // draw styled buttons
    RECT solveBtn = {650, 680, 800, 730};
    RECT resetBtn = {810, 680, 960, 730};
    RECT backBtn = {1030, 680, 1180, 730};
    DrawStyledButton(hdc, solveBtn, "Solve Path", RGB(46, 204, 113), false);
    DrawStyledButton(hdc, resetBtn, "Reset Grid", RGB(243, 156, 18), false);
    DrawStyledButton(hdc, backBtn, "Back to Menu", RGB(231, 76, 60), false);
}

// cleanup
void CleanupRobot() {
    memset(&g_robot, 0, sizeof(RobotState));
}
