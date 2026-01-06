#ifndef MASTERMIND_H
#define MASTERMIND_H

#include "common.h"

// Mastermind Challenge
#define CODE_LENGTH 4
#define MAX_ATTEMPTS 10
#define MAX_DIGIT 9

typedef struct {
    int guess[CODE_LENGTH];
    int correctPosition;
    int correctDigit;
} MastermindAttempt;

typedef struct {
    int secretCode[CODE_LENGTH];
    MastermindAttempt attempts[MAX_ATTEMPTS];
    int attemptCount;
    bool won;
    bool gameActive;
} MastermindState;

// Functions
void InitMastermind(HWND hwnd);
void PaintMastermind(HDC hdc);
void HandleMastermindInput(HWND hwnd);
void CheckMastermindGuess(int guess[], int* correctPos, int* correctDigit);
void CleanupMastermind();

extern MastermindState g_mastermind;

#endif // MASTERMIND_H
