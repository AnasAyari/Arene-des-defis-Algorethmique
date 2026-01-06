#ifndef COMPTE_BON_H
#define COMPTE_BON_H

#include "common.h"

// Compte Bon Challenge (Number Target)
#define MAX_NUMBERS 6
#define MAX_OPERATIONS 10

typedef enum {
    OP_ADD,
    OP_SUB,
    OP_MUL,
    OP_DIV
} Operation;

typedef struct {
    int operand1;
    int operand2;
    Operation op;
    int result;
} OperationStep;

typedef struct {
    int numbers[MAX_NUMBERS];
    int numberCount;
    int target;
    OperationStep solution[MAX_OPERATIONS];
    int solutionLength;
    bool solved;
    int userSteps[MAX_OPERATIONS];  // Results from user's equations
    int userStepCount;
    int hintsUsed;
    int hintStepsRevealed;  // How many solution steps to show
} CompteBonState;

// Functions
void InitCompteBon(HWND hwnd);
void PaintCompteBon(HDC hdc);
void HandleCompteBonInput(HWND hwnd);
bool SolveCompteBon(int numbers[], int count, int target, OperationStep solution[], int* solutionLength);
void CleanupCompteBon();

extern CompteBonState g_compteBon;

#endif // COMPTE_BON_H
