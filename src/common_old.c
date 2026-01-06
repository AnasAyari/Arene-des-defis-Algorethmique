#include "../include/common.h"

// Load scores from file
void LoadScores() {
    FILE* file = fopen("data/scores.dat", "rb");
    if (!file) {
        g_appState.scoreCount = 0;
        return;
    }
    
    fread(&g_appState.scoreCount, sizeof(int), 1, file);
    if (g_appState.scoreCount > MAX_SCORES) {
        g_appState.scoreCount = MAX_SCORES;
    }
    
    fread(g_appState.scores, sizeof(Score), g_appState.scoreCount, file);
    fclose(file);
}

// Save scores to file
void SaveScores() {
    FILE* file = fopen("data/scores.dat", "wb");
    if (!file) {
        return;
    }
    
    fwrite(&g_appState.scoreCount, sizeof(int), 1, file);
    fwrite(g_appState.scores, sizeof(Score), g_appState.scoreCount, file);
    fclose(file);
}

// Add a new score
void AddScore(ChallengeType challenge, int points, int timeSeconds, int attempts) {
    if (g_appState.scoreCount >= MAX_SCORES) {
        // Remove lowest score
        int lowestIdx = 0;
        for (int i = 1; i < g_appState.scoreCount; i++) {
            if (g_appState.scores[i].points < g_appState.scores[lowestIdx].points) {
                lowestIdx = i;
            }
        }
        
        // Don't add if new score is lower than lowest
        if (points <= g_appState.scores[lowestIdx].points) {
            return;
        }
        
        // Replace lowest
        g_appState.scoreCount--;
        for (int i = lowestIdx; i < g_appState.scoreCount; i++) {
            g_appState.scores[i] = g_appState.scores[i + 1];
        }
    }
    
    // Add new score
    Score newScore;
    strcpy(newScore.username, g_appState.currentUser);
    newScore.challenge = challenge;
    newScore.points = points;
    newScore.time_seconds = timeSeconds;
    newScore.attempts = attempts;
    newScore.timestamp = time(NULL);
    
    g_appState.scores[g_appState.scoreCount++] = newScore;
    
    // Sort scores by points (descending)
    for (int i = 0; i < g_appState.scoreCount - 1; i++) {
        for (int j = 0; j < g_appState.scoreCount - i - 1; j++) {
            if (g_appState.scores[j].points < g_appState.scores[j + 1].points) {
                Score temp = g_appState.scores[j];
                g_appState.scores[j] = g_appState.scores[j + 1];
                g_appState.scores[j + 1] = temp;
            }
        }
    }
    
    SaveScores();
    ExportScoresToText();
}

// Export scores to readable text file
void ExportScoresToText() {
    FILE* file = fopen("data/leaderboard.txt", "w");
    if (!file) {
        return;
    }
    
    fprintf(file, "========================================\n");
    fprintf(file, "    ARENA - HALL OF FAME\n");
    fprintf(file, "========================================\n\n");
    
    const char* challengeNames[] = {
        "Unknown",
        "Number Target",
        "Code Breaker",
        "Robot Pathfinding",
        "Sort Master",
        "Labyrinth Escape"
    };
    
    fprintf(file, "Total Scores: %d\n", g_appState.scoreCount);
    
    if (g_appState.scoreCount > 0) {
        fprintf(file, "Top Player: %s\n", g_appState.scores[0].username);
        fprintf(file, "Highest Score: %d\n", g_appState.scores[0].points);
    }
    
    fprintf(file, "\n========================================\n");
    fprintf(file, "Rank | Player          | Challenge           | Score | Time  | Attempts\n");
    fprintf(file, "-----|-----------------|---------------------|-------|-------|----------\n");
    
    for (int i = 0; i < g_appState.scoreCount; i++) {
        int challengeIdx = g_appState.scores[i].challenge;
        if (challengeIdx < 0 || challengeIdx > 5) challengeIdx = 0;
        
        fprintf(file, "%-4d | %-15s | %-19s | %-5d | %-5ds | %d\n",
            i + 1,
            g_appState.scores[i].username,
            challengeNames[challengeIdx],
            g_appState.scores[i].points,
            g_appState.scores[i].time_seconds,
            g_appState.scores[i].attempts);
    }
    
    fprintf(file, "\n========================================\n");
    fprintf(file, "Generated: %s", ctime(&g_appState.scores[0].timestamp));
    
    fclose(file);
}

// Draw a button with GDI
void DrawButton(HDC hdc, RECT rect, const char* text, COLORREF bgColor) {
    // Draw button background
    HBRUSH brush = CreateSolidBrush(bgColor);
    FillRect(hdc, &rect, brush);
    DeleteObject(brush);
    
    // Draw border
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
    
    // Draw text
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(0, 0, 0));
    DrawText(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

// Draw centered text
void DrawTextCentered(HDC hdc, RECT rect, const char* text) {
    SetBkMode(hdc, TRANSPARENT);
    DrawText(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
