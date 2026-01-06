#include "../include/common.h"
#include "../include/ui.h"

// load sessions from file
void LoadSessions() {
    FILE* file = fopen("data/sessions.dat", "rb");
    if (!file) {
        g_appState.sessionCount = 0;
        return;
    }
    
    fread(&g_appState.sessionCount, sizeof(int), 1, file);
    if (g_appState.sessionCount > MAX_SCORES) {
        g_appState.sessionCount = MAX_SCORES;
    }
    
    fread(g_appState.sessions, sizeof(PlayerSession), g_appState.sessionCount, file);
    fclose(file);
}

// save sessions to file
void SaveSessions() {
    FILE* file = fopen("data/sessions.dat", "wb");
    if (!file) {
        return;
    }
    
    fwrite(&g_appState.sessionCount, sizeof(int), 1, file);
    fwrite(g_appState.sessions, sizeof(PlayerSession), g_appState.sessionCount, file);
    fclose(file);
}

// calculate score for a challenge
int CalculateChallengeScore(int time_seconds, int attempts, bool success) {
    if (!success) return 0;
    
    int baseScore = 1000;
    int timeBonus = (300 - time_seconds) * 2; // Faster = more points
    if (timeBonus < 0) timeBonus = 0;
    
    int attemptPenalty = (attempts - 1) * 50; // Fewer attempts = more points
    
    int finalScore = baseScore + timeBonus - attemptPenalty;
    if (finalScore < 100) finalScore = 100; // Minimum score
    
    return finalScore;
}

// mark a challenge as complete and calculate score
void CompleteChallenge(ChallengeType challenge, int time_seconds, int attempts, bool success) {
    int points = CalculateChallengeScore(time_seconds, attempts, success);
    
    g_appState.currentSession.gameScores[challenge].points = points;
    g_appState.currentSession.gameScores[challenge].time_seconds = time_seconds;
    g_appState.currentSession.gameScores[challenge].attempts = attempts;
    g_appState.currentSession.gameScores[challenge].completed = true;
    
    CheckAllGamesCompleted();
}

// check if all games are completed
void CheckAllGamesCompleted() {
    bool allCompleted = true;
    g_appState.currentSession.totalScore = 0;
    
    for (int i = 1; i <= 5; i++) {
        if (!g_appState.currentSession.gameScores[i].completed) {
            allCompleted = false;
        } else {
            g_appState.currentSession.totalScore += g_appState.currentSession.gameScores[i].points;
        }
    }
    
    g_appState.allGamesCompleted = allCompleted;
    
    if (allCompleted) {
        // Save the session
        strcpy(g_appState.currentSession.username, g_appState.currentUser);
        g_appState.currentSession.timestamp = time(NULL);
        
        // Add to sessions array
        if (g_appState.sessionCount >= MAX_SCORES) {
            // Remove lowest scoring session
            int lowestIdx = 0;
            for (int i = 1; i < g_appState.sessionCount; i++) {
                if (g_appState.sessions[i].totalScore < g_appState.sessions[lowestIdx].totalScore) {
                    lowestIdx = i;
                }
            }
            
            if (g_appState.currentSession.totalScore > g_appState.sessions[lowestIdx].totalScore) {
                g_appState.sessions[lowestIdx] = g_appState.currentSession;
            }
        } else {
            g_appState.sessions[g_appState.sessionCount++] = g_appState.currentSession;
        }
        
        // Sort sessions by total score (descending)
        for (int i = 0; i < g_appState.sessionCount - 1; i++) {
            for (int j = 0; j < g_appState.sessionCount - i - 1; j++) {
                if (g_appState.sessions[j].totalScore < g_appState.sessions[j + 1].totalScore) {
                    PlayerSession temp = g_appState.sessions[j];
                    g_appState.sessions[j] = g_appState.sessions[j + 1];
                    g_appState.sessions[j + 1] = temp;
                }
            }
        }
        
        SaveSessions();
        ExportSessionsToText();
        
        // Show leaderboard
        ShowScoresScreen(g_appState.mainWindow);
        InvalidateRect(g_appState.mainWindow, NULL, TRUE);
    }
}

// export sessions to readable text file
void ExportSessionsToText() {
    FILE* file = fopen("data/leaderboard.txt", "w");
    if (!file) {
        return;
    }
    
    fprintf(file, "========================================\n");
    fprintf(file, "    ARENA - HALL OF FAME\n");
    fprintf(file, "========================================\n\n");
    
    const char* gameNames[] = {
        "Unknown",
        "Number Target",
        "Code Breaker",
        "Robot Path",
        "Sort Master",
        "Labyrinth"
    };
    
    fprintf(file, "Total Sessions: %d\n", g_appState.sessionCount);
    
    if (g_appState.sessionCount > 0) {
        fprintf(file, "Champion: %s\n", g_appState.sessions[0].username);
        fprintf(file, "Highest Total: %d points\n", g_appState.sessions[0].totalScore);
    }
    
    fprintf(file, "\n========================================\n\n");
    
    for (int i = 0; i < g_appState.sessionCount; i++) {
        fprintf(file, "Rank #%d: %s - %d points total\n", 
            i + 1, 
            g_appState.sessions[i].username,
            g_appState.sessions[i].totalScore);
        
        for (int g = 1; g <= 5; g++) {
            if (g_appState.sessions[i].gameScores[g].completed) {
                fprintf(file, "  %s: %d pts (%ds, %d attempts)\n",
                    gameNames[g],
                    g_appState.sessions[i].gameScores[g].points,
                    g_appState.sessions[i].gameScores[g].time_seconds,
                    g_appState.sessions[i].gameScores[g].attempts);
            }
        }
        fprintf(file, "\n");
    }
    
    fprintf(file, "========================================\n");
    if (g_appState.sessionCount > 0) {
        fprintf(file, "Last Updated: %s", ctime(&g_appState.sessions[0].timestamp));
    }
    
    fclose(file);
}

// Draw a button with GDI
void DrawButton(HDC hdc, RECT rect, const char* text, COLORREF bgColor) {
    HBRUSH brush = CreateSolidBrush(bgColor);
    FillRect(hdc, &rect, brush);
    DeleteObject(brush);
    
    HPEN pen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
    HPEN oldPen = (HPEN)SelectObject(hdc, pen);
    Rectangle(hdc, rect.left, rect.top, rect.right, rect.bottom);
    SelectObject(hdc, oldPen);
    DeleteObject(pen);
    
    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(0, 0, 0));
    DrawText(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

// Draw centered text
void DrawTextCentered(HDC hdc, RECT rect, const char* text) {
    SetBkMode(hdc, TRANSPARENT);
    DrawText(hdc, text, -1, &rect, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}
