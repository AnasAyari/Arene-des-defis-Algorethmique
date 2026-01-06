#ifndef MASTERMIND_H
#define MASTERMIND_H

#include "common.h"

// Mastermind Wordle Challenge - 5-digit number guessing
#define MASTERMIND_MAX_ATTEMPTS 6
#define MASTERMIND_NUMBER_LENGTH 5

typedef enum {
    MM_CORRECT = 0,    // Green - correct digit, correct position
    MM_WRONG_POS = 1,  // Yellow - correct digit, wrong position
    MM_NOT_IN = 2,     // Gray - digit not in target
    MM_EMPTY = 3       // Not yet guessed
} MastermindDigitStatus;

typedef struct {
    int digits[MASTERMIND_NUMBER_LENGTH];
    MastermindDigitStatus status[MASTERMIND_NUMBER_LENGTH];
} MastermindGuess;

typedef struct {
    int targetNumber[MASTERMIND_NUMBER_LENGTH];
    MastermindGuess guesses[MASTERMIND_MAX_ATTEMPTS];
    int currentGuess;
    bool solved;
    bool failed;
} MastermindState;

// Functions
void InitMastermind(HWND hwnd);
void PaintMastermind(HDC hdc);
void HandleMastermindInput(HWND hwnd);
void CleanupMastermind();

extern MastermindState g_mastermind;

#endif // MASTERMIND_H
