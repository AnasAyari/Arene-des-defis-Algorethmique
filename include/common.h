#ifndef COMMON_H
#define COMMON_H

#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

// Application constants
#define APP_TITLE "Arena de Defis Algorithmiques"
#define WINDOW_WIDTH 1280
#define WINDOW_HEIGHT 800
#define MAX_USERNAME 50
#define MAX_SCORES 100

// Challenge IDs
typedef enum {
    CHALLENGE_NONE = 0,
    CHALLENGE_COMPTE_BON,
    CHALLENGE_MASTERMIND,
    CHALLENGE_ROBOT,
    CHALLENGE_SORTING,
    CHALLENGE_MAZE
} ChallengeType;

// Individual game score
typedef struct {
    int points;
    int time_seconds;
    int attempts;
    bool completed;
} GameScore;

// Player session (stores all 5 game scores)
typedef struct {
    char username[MAX_USERNAME];
    GameScore gameScores[6]; // Index 0 unused, 1-5 for games
    int totalScore;
    time_t timestamp;
} PlayerSession;

// Global application state
typedef struct {
    HWND mainWindow;
    HINSTANCE hInstance;
    ChallengeType currentChallenge;
    char currentUser[MAX_USERNAME];
    PlayerSession sessions[MAX_SCORES];
    int sessionCount;
    PlayerSession currentSession;
    time_t challengeStartTime;
    int attemptCount;
    bool usernameEntered;
    bool allGamesCompleted;
} AppState;

// Global app state
extern AppState g_appState;

// Common utility functions
void LoadSessions();
void SaveSessions();
void ExportSessionsToText();
int CalculateChallengeScore(int time_seconds, int attempts, bool success);
void CompleteChallenge(ChallengeType challenge, int time_seconds, int attempts, bool success);
void CheckAllGamesCompleted();
void DrawButton(HDC hdc, RECT rect, const char* text, COLORREF bgColor);
void DrawTextCentered(HDC hdc, RECT rect, const char* text);

#endif // COMMON_H
