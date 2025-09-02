#include <iostream>
#include <algorithm>
#include <cstring>

using namespace std;

// === GLOBAL VARIABLES ===
// We store the original p and q here so all functions can see them.
int P_orig, Q_orig;
// This 3D array stores the answers we've already calculated to save time.
int dp[101][101][2];

// This function figures out the score for taking a piece.
// It needs to know the current board size to figure out the corner color.
int get_move_score(int move_rows, int move_cols, int board_h, int board_w) {
    // If a piece has an even number of squares, it's always half dark, half white. Score = 0.
    if ((long long)move_rows * move_cols % 2 == 0) {
        return 0;
    }

    // This trick checks if the corner of the current board should be dark or white.
    bool corner_is_dark = ((P_orig + Q_orig) % 2) == ((board_h + board_w) % 2);
    
    // If the corner is dark, the extra piece is dark (+1). Otherwise, it's white (-1).
    return corner_is_dark ? 1 : -1;
}

// This function is the main brain. It simulates the game.
// 'turn = 0' is you, 'turn = 1' is your sister.
int minimax(int p, int q, int turn) {
    // If the candy is gone, the game is over.
    if (p == 0 || q == 0) {
        return 0;
    }
    // If we've solved for this exact situation before, just return the stored answer.
    if (dp[p][q][turn] != -1) {
        return dp[p][q][turn];
    }

    int best_score;

    if (turn == 0) { // YOUR turn. You want the HIGHEST possible score.
        best_score = -1e9; // Start with a very low score.
        // Try every possible move (taking k columns).
        for (int k = 1; k <= q; ++k) {
            int your_gain = get_move_score(p, k, p, q);
            // See what score you'd get after your sister makes her best move.
            int final_score = your_gain + minimax(p, q - k, 1);
            best_score = max(best_score, final_score); // Keep the best score you've found.
        }
    } else { // SISTER's turn. She wants the LOWEST possible score for you.
        best_score = 1e9; // Start with a very high score.
        // She tries every possible move (taking k rows).
        for (int k = 1; k <= p; ++k) {
            int sister_gain = get_move_score(k, q, p, q);
            // See what score you'd get after you make your next move.
            // Her score is subtracted from the total.
            int final_score = -sister_gain + minimax(p - k, q, 0);
            best_score = min(best_score, final_score); // She keeps the move that results in the worst score for you.
        }
    }
    
    // Store the answer for this situation so we don't have to calculate it again.
    return dp[p][q][turn] = best_score;
}

int main() {
    // Read the starting size.
    cin >> P_orig >> Q_orig;
    
    // Set up the memory for storing answers. -1 means "not calculated yet".
    memset(dp, -1, sizeof(dp));
    
    // Start the game. It's your turn (0) on the full board.
    cout << minimax(P_orig, Q_orig, 0) << endl;
    
    return 0;
}