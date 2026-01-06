#include "../include/maze.h"
#include "../include/ui.h"

MazeState g_maze = {0};

// maze generation using recursive backtracking (dfs)
static void CarvePassage(int x, int y) {
    g_maze.grid[y][x] = MAZE_PATH;
    
    // directions: n, s, e, w
    int dx[] = {0, 0, 2, -2};
    int dy[] = {-2, 2, 0, 0};
    
    // shuffle directions
    for (int i = 0; i < 4; i++) {
        int r = rand() % 4;
        int tempX = dx[i]; dx[i] = dx[r]; dx[r] = tempX;
        int tempY = dy[i]; dy[i] = dy[r]; dy[r] = tempY;
    }
    
    // try each direction
    for (int i = 0; i < 4; i++) {
        int nx = x + dx[i];
        int ny = y + dy[i];
        
        if (nx > 0 && nx < MAZE_SIZE - 1 && ny > 0 && ny < MAZE_SIZE - 1 &&
            g_maze.grid[ny][nx] == MAZE_WALL) {
            // carve wall between
            g_maze.grid[y + dy[i]/2][x + dx[i]/2] = MAZE_PATH;
            CarvePassage(nx, ny);
        }
    }
}

// generate maze
void GenerateMaze() {
    // fill with walls
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            g_maze.grid[i][j] = MAZE_WALL;
        }
    }
    
    // generate maze from center
    srand(time(NULL));
    CarvePassage(1, 1);
    
    // set start and goal
    g_maze.start.x = 1;
    g_maze.start.y = 1;
    g_maze.grid[1][1] = MAZE_START;
    
    // find farthest point for goal
    int maxDist = 0;
    for (int i = 1; i < MAZE_SIZE - 1; i += 2) {
        for (int j = 1; j < MAZE_SIZE - 1; j += 2) {
            if (g_maze.grid[i][j] == MAZE_PATH) {
                int dist = abs(i - g_maze.start.y) + abs(j - g_maze.start.x);
                if (dist > maxDist) {
                    maxDist = dist;
                    g_maze.goal.x = j;
                    g_maze.goal.y = i;
                }
            }
        }
    }
    
    g_maze.grid[g_maze.goal.y][g_maze.goal.x] = MAZE_GOAL;
    
    // place player
    g_maze.player = g_maze.start;
}

// init challenge
void InitMaze(HWND hwnd) {
    DestroyAllControls();
    
    // initialize state
    memset(&g_maze, 0, sizeof(MazeState));
    GenerateMaze();
    g_maze.startTime = time(NULL);
    g_maze.moveCount = 0;
    g_maze.completed = false;
}

// handle keyboard
void HandleMazeKeyboard(WPARAM wParam) {
    if (g_maze.completed) return;
    
    int newX = g_maze.player.x;
    int newY = g_maze.player.y;
    
    switch (wParam) {
        case VK_UP:
        case 'W':
        case 'Z': // French keyboard
            newY--;
            break;
        case VK_DOWN:
        case 'S':
            newY++;
            break;
        case VK_LEFT:
        case 'A':
        case 'Q': // French keyboard
            newX--;
            break;
        case VK_RIGHT:
        case 'D':
            newX++;
            break;
        default:
            return;
    }
    
    // check bounds
    if (newX < 0 || newX >= MAZE_SIZE || newY < 0 || newY >= MAZE_SIZE) return;
    
    // check wall
    if (g_maze.grid[newY][newX] == MAZE_WALL) return;
    
    // move player
    g_maze.player.x = newX;
    g_maze.player.y = newY;
    g_maze.moveCount++;
    
    // check win
    if (newX == g_maze.goal.x && newY == g_maze.goal.y) {
        g_maze.completed = true;
        
        int timeElapsed = (int)difftime(time(NULL), g_maze.startTime);
        int points = 60;
        if (timeElapsed < 60) points += 40;
        if (g_maze.moveCount < 100) points += 30;
        
        CompleteChallenge(CHALLENGE_MAZE, timeElapsed, g_maze.moveCount, true);
        
        char msg[150];
        sprintf(msg, "Maze solved!\nMoves: %d\nTime: %d seconds", 
                g_maze.moveCount, timeElapsed);
        MessageBox(g_appState.mainWindow, msg, "Victory", MB_OK | MB_ICONINFORMATION);
    }
}

// reset maze
void ResetMaze() {
    GenerateMaze();
    g_maze.startTime = time(NULL);
    g_maze.moveCount = 0;
    g_maze.completed = false;
}

// paint challenge
void PaintMaze(HDC hdc) {
    // premium dark gradient background
    for (int i = 0; i < WINDOW_HEIGHT; i++) {
        int r = 23 + (i * 12 / WINDOW_HEIGHT);
        int g = 15 + (i * 22 / WINDOW_HEIGHT);
        int b = 30 + (i * 35 / WINDOW_HEIGHT);
        HBRUSH gradBrush = CreateSolidBrush(RGB(r, g, b));
        RECT line = {0, i, WINDOW_WIDTH, i + 1};
        FillRect(hdc, &line, gradBrush);
        DeleteObject(gradBrush);
    }
    
    // header panel with purple theme
    RECT headerBox = {50, 15, 950, 78};
    for (int i = 3; i >= 0; i--) {
        RECT glowRect = {headerBox.left - i, headerBox.top - i, 
                         headerBox.right + i, headerBox.bottom + i};
        HPEN glowPen = CreatePen(PS_SOLID, 1, RGB(155 - i * 12, 89 - i * 10, 182 - i * 20));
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
    SetTextColor(hdc, RGB(155, 89, 182));
    DrawText(hdc, "LABYRINTH ESCAPE", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    SetTextColor(hdc, RGB(236, 240, 241));
    titleRect.top += 1; titleRect.bottom += 1;
    DrawText(hdc, "LABYRINTH ESCAPE", -1, &titleRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    
    // instructions banner
    RECT instrBanner = {200, 93, 800, 118};
    HBRUSH instrBrush = CreateSolidBrush(RGB(142, 68, 173));
    FillRect(hdc, &instrBanner, instrBrush);
    DeleteObject(instrBrush);
    
    HFONT instrFont = CreateFont(13, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, instrFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "Use arrow keys or WASD to move", 
             -1, &instrBanner, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(instrFont);
    
    // maze area with premium shadow
    int mazeX = 80;
    int mazeY = 150;
    
    RECT mazeShadow = {mazeX + 4, mazeY + 4, mazeX + MAZE_SIZE * MAZE_CELL_SIZE + 4, mazeY + MAZE_SIZE * MAZE_CELL_SIZE + 4};
    HBRUSH shadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &mazeShadow, shadowBrush);
    DeleteObject(shadowBrush);
    
    // draw maze cells with modern styling
    for (int i = 0; i < MAZE_SIZE; i++) {
        for (int j = 0; j < MAZE_SIZE; j++) {
            RECT cellRect = {
                mazeX + j * MAZE_CELL_SIZE,
                mazeY + i * MAZE_CELL_SIZE,
                mazeX + (j + 1) * MAZE_CELL_SIZE,
                mazeY + (i + 1) * MAZE_CELL_SIZE
            };
            
            COLORREF color;
            switch (g_maze.grid[i][j]) {
                case MAZE_WALL: color = RGB(52, 73, 94); break;
                case MAZE_PATH: color = RGB(44, 62, 80); break;
                case MAZE_START: color = RGB(46, 204, 113); break;
                case MAZE_GOAL: color = RGB(231, 76, 60); break;
                default: color = RGB(44, 62, 80); break;
            }
            
            HBRUSH brush = CreateSolidBrush(color);
            FillRect(hdc, &cellRect, brush);
            DeleteObject(brush);
            
            HPEN cellPen = CreatePen(PS_SOLID, 1, RGB(30, 39, 46));
            HPEN oldPen = (HPEN)SelectObject(hdc, cellPen);
            Rectangle(hdc, cellRect.left, cellRect.top, cellRect.right, cellRect.bottom);
            SelectObject(hdc, oldPen);
            DeleteObject(cellPen);
            
            if (g_maze.grid[i][j] == MAZE_START) {
                HFONT iconFont = CreateFont(14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
                SelectObject(hdc, iconFont);
                SetTextColor(hdc, RGB(255, 255, 255));
                DrawText(hdc, "S", -1, &cellRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                DeleteObject(iconFont);
            } else if (g_maze.grid[i][j] == MAZE_GOAL) {
                HFONT iconFont = CreateFont(14, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                    DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                    ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
                SelectObject(hdc, iconFont);
                SetTextColor(hdc, RGB(255, 255, 255));
                DrawText(hdc, "G", -1, &cellRect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
                DeleteObject(iconFont);
            }
        }
    }
    
    // player with premium styling
    RECT playerRect = {
        mazeX + g_maze.player.x * MAZE_CELL_SIZE + 4,
        mazeY + g_maze.player.y * MAZE_CELL_SIZE + 4,
        mazeX + (g_maze.player.x + 1) * MAZE_CELL_SIZE - 4,
        mazeY + (g_maze.player.y + 1) * MAZE_CELL_SIZE - 4
    };
    
    HBRUSH playerBrush = CreateSolidBrush(RGB(155, 89, 182));
    HPEN playerPen = CreatePen(PS_SOLID, 3, RGB(255, 255, 255));
    HPEN oldPen = (HPEN)SelectObject(hdc, playerPen);
    SelectObject(hdc, playerBrush);
    Ellipse(hdc, playerRect.left, playerRect.top, playerRect.right, playerRect.bottom);
    SelectObject(hdc, oldPen);
    DeleteObject(playerBrush);
    DeleteObject(playerPen);
    
    // stats panel with modern design
    RECT statsShadow = {635, 205, 925, 315};
    HBRUSH statsShadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &statsShadow, statsShadowBrush);
    DeleteObject(statsShadowBrush);
    
    RECT statsPanelRect = {630, 200, 920, 310};
    HBRUSH panelBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &statsPanelRect, panelBrush);
    DeleteObject(panelBrush);
    
    HPEN panelPen = CreatePen(PS_SOLID, 2, RGB(155, 89, 182));
    oldPen = (HPEN)SelectObject(hdc, panelPen);
    HBRUSH nullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);
    SelectObject(hdc, nullBrush);
    RoundRect(hdc, statsPanelRect.left, statsPanelRect.top, statsPanelRect.right, statsPanelRect.bottom, 12, 12);
    SelectObject(hdc, oldPen);
    DeleteObject(panelPen);
    
    RECT statsHeader = {630, 200, 920, 235};
    HBRUSH statsHeaderBrush = CreateSolidBrush(RGB(155, 89, 182));
    FillRect(hdc, &statsHeader, statsHeaderBrush);
    DeleteObject(statsHeaderBrush);
    RoundRect(hdc, statsHeader.left, statsHeader.top, statsHeader.right, statsHeader.bottom, 12, 12);
    
    HFONT headerFont = CreateFont(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, headerFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "STATISTICS", -1, &statsHeader, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(headerFont);
    
    HFONT statsFont = CreateFont(17, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, statsFont);
    SetTextColor(hdc, RGB(189, 195, 199));
    
    char stats[100];
    sprintf(stats, "Moves: %d", g_maze.moveCount);
    TextOut(hdc, 650, 250, stats, strlen(stats));
    
    int timeElapsed = (int)difftime(time(NULL), g_maze.startTime);
    sprintf(stats, "Time: %d s", timeElapsed);
    TextOut(hdc, 650, 280, stats, strlen(stats));
    DeleteObject(statsFont);
    
    // legend panel
    RECT legendShadow = {635, 345, 925, 525};
    HBRUSH legendShadowBrush = CreateSolidBrush(RGB(0, 0, 0));
    FillRect(hdc, &legendShadow, legendShadowBrush);
    DeleteObject(legendShadowBrush);
    
    RECT legendPanelRect = {630, 340, 920, 520};
    HBRUSH legendPanelBrush = CreateSolidBrush(RGB(30, 39, 46));
    FillRect(hdc, &legendPanelRect, legendPanelBrush);
    DeleteObject(legendPanelBrush);
    
    HPEN legendPen = CreatePen(PS_SOLID, 2, RGB(155, 89, 182));
    oldPen = (HPEN)SelectObject(hdc, legendPen);
    RoundRect(hdc, legendPanelRect.left, legendPanelRect.top, legendPanelRect.right, legendPanelRect.bottom, 12, 12);
    SelectObject(hdc, oldPen);
    DeleteObject(legendPen);
    
    RECT legendHeader = {630, 340, 920, 375};
    HBRUSH legendHeaderBrush = CreateSolidBrush(RGB(155, 89, 182));
    FillRect(hdc, &legendHeader, legendHeaderBrush);
    DeleteObject(legendHeaderBrush);
    RoundRect(hdc, legendHeader.left, legendHeader.top, legendHeader.right, legendHeader.bottom, 12, 12);
    
    HFONT legendHeaderFont = CreateFont(18, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, legendHeaderFont);
    SetTextColor(hdc, RGB(255, 255, 255));
    DrawText(hdc, "LEGEND", -1, &legendHeader, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
    DeleteObject(legendHeaderFont);
    
    HFONT legendFont = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
        DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
    SelectObject(hdc, legendFont);
    
    // start legend
    RECT legendStart = {650, 395, 685, 430};
    HBRUSH brush1 = CreateSolidBrush(RGB(46, 204, 113));
    FillRect(hdc, &legendStart, brush1);
    DeleteObject(brush1);
    HPEN border1 = CreatePen(PS_SOLID, 2, RGB(39, 174, 96));
    oldPen = (HPEN)SelectObject(hdc, border1);
    Rectangle(hdc, legendStart.left, legendStart.top, legendStart.right, legendStart.bottom);
    SelectObject(hdc, oldPen);
    DeleteObject(border1);
    SetTextColor(hdc, RGB(189, 195, 199));
    TextOut(hdc, 695, 405, "Start", 5);
    
    // goal legend
    RECT legendGoal = {650, 440, 685, 475};
    HBRUSH brush2 = CreateSolidBrush(RGB(231, 76, 60));
    FillRect(hdc, &legendGoal, brush2);
    DeleteObject(brush2);
    HPEN border2 = CreatePen(PS_SOLID, 2, RGB(192, 57, 43));
    oldPen = (HPEN)SelectObject(hdc, border2);
    Rectangle(hdc, legendGoal.left, legendGoal.top, legendGoal.right, legendGoal.bottom);
    SelectObject(hdc, oldPen);
    DeleteObject(border2);
    TextOut(hdc, 695, 450, "Goal", 4);
    
    // player legend
    RECT legendPlayer = {650, 485, 685, 520};
    HBRUSH brush3 = CreateSolidBrush(RGB(155, 89, 182));
    HPEN playerLegendPen = CreatePen(PS_SOLID, 3, RGB(255, 255, 255));
    oldPen = (HPEN)SelectObject(hdc, playerLegendPen);
    SelectObject(hdc, brush3);
    Ellipse(hdc, legendPlayer.left, legendPlayer.top, legendPlayer.right, legendPlayer.bottom);
    SelectObject(hdc, oldPen);
    DeleteObject(brush3);
    DeleteObject(playerLegendPen);
    TextOut(hdc, 695, 495, "Player", 6);
    
    DeleteObject(legendFont);
    
    // draw styled buttons
    RECT newMazeBtn = {650, 680, 800, 730};
    RECT backBtn = {1030, 680, 1180, 730};
    DrawStyledButton(hdc, newMazeBtn, "New Maze", RGB(155, 89, 182), false);
    DrawStyledButton(hdc, backBtn, "Back to Menu", RGB(231, 76, 60), false);
}

// cleanup
void CleanupMaze() {
    memset(&g_maze, 0, sizeof(MazeState));
}
