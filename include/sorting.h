#ifndef SORTING_H
#define SORTING_H

#include "common.h"

// Sorting Challenge
#define ARRAY_SIZE 12
#define MAX_SWAPS 100

typedef struct {
    int array[ARRAY_SIZE];
    int originalArray[ARRAY_SIZE];
    int swapCount;
    int comparisonCount;
    bool sorted;
    int maxSwaps;
    int selectedIndex;
} SortingState;

// Functions
void InitSorting(HWND hwnd);
void PaintSorting(HDC hdc);
void HandleSortingClick(int x, int y);
void SwapElements(int index1, int index2);
void CheckSorted();
void ResetSorting();
void CleanupSorting();

extern SortingState g_sorting;

#endif // SORTING_H
