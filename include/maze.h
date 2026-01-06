#ifndef MAZE_H
#define MAZE_H

#include "common.h"

// Maze Challenge
#define MAZE_SIZE 21  // Must be odd for generation algorithm
#define MAZE_CELL_SIZE 25

typedef enum {
    MAZE_WALL,
    MAZE_PATH,
    MAZE_START,
    MAZE_GOAL,
    MAZE_PLAYER
} MazeCellType;

typedef struct {
    int x, y;
} MazePoint;

typedef struct {
    MazeCellType grid[MAZE_SIZE][MAZE_SIZE];
    MazePoint player;
    MazePoint start;
    MazePoint goal;
    int moveCount;
    bool completed;
    time_t startTime;
} MazeState;

// Functions
void InitMaze(HWND hwnd);
void PaintMaze(HDC hdc);
void HandleMazeKeyboard(WPARAM wParam);
void GenerateMaze();
void ResetMaze();
void CleanupMaze();

extern MazeState g_maze;

#endif // MAZE_H
