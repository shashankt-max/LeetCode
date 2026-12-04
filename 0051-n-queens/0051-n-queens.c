
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

char*** result;
int resultSize;
int n;

char board[9][10];
bool cols[9];
bool diag1[17];
bool diag2[17];

void backtrack(int row) {
    if (row == n) {
        result = realloc(result, (resultSize + 1) * sizeof(char**));
        result[resultSize] = malloc(n * sizeof(char*));

        for (int i = 0; i < n; i++) {
            result[resultSize][i] = malloc((n + 1) * sizeof(char));
            strcpy(result[resultSize][i], board[i]);
        }

        resultSize++;
        return;
    }

    for (int col = 0; col < n; col++) {
        int d1 = row - col + n - 1;
        int d2 = row + col;

        if (cols[col] || diag1[d1] || diag2[d2]) {
            continue;
        }

        // Place queen
        board[row][col] = 'Q';
        cols[col] = true;
        diag1[d1] = true;
        diag2[d2] = true;

        backtrack(row + 1);

        // Backtrack
        board[row][col] = '.';
        cols[col] = false;
        diag1[d1] = false;
        diag2[d2] = false;
    }
}

char*** solveNQueens(int N, int* returnSize, int** returnColumnSizes) {
    n = N;
    resultSize = 0;
    result = NULL;

    memset(cols, false, sizeof(cols));
    memset(diag1, false, sizeof(diag1));
    memset(diag2, false, sizeof(diag2));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            board[i][j] = '.';
        }
        board[i][n] = '\0';
    }

    backtrack(0);

    *returnSize = resultSize;

    *returnColumnSizes = malloc(resultSize * sizeof(int));
    for (int i = 0; i < resultSize; i++) {
        (*returnColumnSizes)[i] = n;
    }

    return result;
}
