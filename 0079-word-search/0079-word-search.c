
#include <stdbool.h>
#include <string.h>

bool dfs(char** board, int m, int n, char* word,
         int i, int j, int index) {

    // Entire word has been found
    if (word[index] == '\0') {
        return true;
    }

    // Check boundaries and character match
    if (i < 0 || i >= m || j < 0 || j >= n ||
        board[i][j] != word[index]) {
        return false;
    }

    // Mark cell as visited
    char temp = board[i][j];
    board[i][j] = '#';

    // Explore all four directions
    bool found =
        dfs(board, m, n, word, i + 1, j, index + 1) ||
        dfs(board, m, n, word, i - 1, j, index + 1) ||
        dfs(board, m, n, word, i, j + 1, index + 1) ||
        dfs(board, m, n, word, i, j - 1, index + 1);

    // Restore original character (backtracking)
    board[i][j] = temp;

    return found;
}

bool exist(char** board, int boardSize, int* boardColSize,
           char* word) {

    int m = boardSize;
    int n = boardColSize[0];

    // Try starting from every cell
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (board[i][j] == word[0]) {
                if (dfs(board, m, n, word, i, j, 0)) {
                    return true;
                }
            }
        }
    }

    return false;
}
