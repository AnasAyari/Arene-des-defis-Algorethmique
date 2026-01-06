#ifndef COMPTE_BON_H
#define COMPTE_BON_H

#include "common.h"

// Number Wordle Challenge
#define WORDLE_MAX_ATTEMPTS 6
#define NUMBER_LENGTH 4

typedef enum {
    DIGIT_CORRECT = 0,    // Green - correct digit, correct position
    DIGIT_WRONG_POS = 1,  // Yellow - correct digit, wrong position
    DIGIT_NOT_IN = 2,     // Gray - digit not in target
    DIGIT_EMPTY = 3       // Not yet guessed
} DigitStatus;

typedef struct {
    int digits[NUMBER_LENGTH];
    DigitStatus status[NUMBER_LENGTH];
} GuessAttempt;

typedef struct {
    int targetNumber[NUMBER_LENGTH];  // The secret number to guess
    GuessAttempt attempts[WORDLE_MAX_ATTEMPTS];
    int currentAttempt;
    bool solved;
    bool failed;
} CompteBonState;

// Functions
void InitCompteBon(HWND hwnd);
void PaintCompteBon(HDC hdc);
void HandleCompteBonInput(HWND hwnd);
void CleanupCompteBon();

extern CompteBonState g_compteBon;

#endif // COMPTE_BON_H
