#ifndef ROBOT_H
#define ROBOT_H

#include "common.h"

// Robot Challenge
#define GRID_SIZE 15
#define CELL_SIZE 35
#undef MAX_PATH
#define MAX_PATH 500

typedef enum {
    CELL_EMPTY,
    CELL_WALL,
    CELL_START,
    CELL_GOAL
} CellType;

typedef enum {
    DIR_NORTH, DIR_SOUTH, DIR_EAST, DIR_WEST
} Direction;

typedef struct {
    int x, y;
} Point;

typedef struct {
    CellType grid[GRID_SIZE][GRID_SIZE];
    Point start;
    Point goal;
    Direction path[MAX_PATH];
    int pathLength;
    int currentStep;
    bool solved;
    bool animating;
} RobotState;

// Functions
void InitRobot(HWND hwnd);
void PaintRobot(HDC hdc);
void HandleRobotClick(int x, int y);
void SolveRobotPath();
void AnimateRobot(HWND hwnd);
void ResetRobotGrid();
void CleanupRobot();

extern RobotState g_robot;

#endif // ROBOT_H
