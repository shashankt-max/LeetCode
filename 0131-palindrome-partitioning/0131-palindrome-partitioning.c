#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

bool dp[16][16];

char ***result;
int *colSizes;

int resultSize;
int capacity;

int pathStart[16];
int pathEnd[16];
int pathSize;

void backtrack(char *s, int start, int n) {

    if (start == n) {

        // Increase result capacity only when needed
        if (resultSize == capacity) {
            capacity = capacity == 0 ? 16 : capacity * 2;

            result = realloc(result, capacity * sizeof(char **));
            colSizes = realloc(colSizes, capacity * sizeof(int));
        }

        result[resultSize] = malloc(pathSize * sizeof(char *));

        // Create independent copies of each substring
        for (int i = 0; i < pathSize; i++) {

            int len = pathEnd[i] - pathStart[i] + 1;

            result[resultSize][i] = malloc(len + 1);

            memcpy(result[resultSize][i],
                   s + pathStart[i], len);

            result[resultSize][i][len] = '\0';
        }

        colSizes[resultSize] = pathSize;
        resultSize++;

        return;
    }

    for (int end = start; end < n; end++) {

        if (dp[start][end]) {

            pathStart[pathSize] = start;
            pathEnd[pathSize] = end;

            pathSize++;

            backtrack(s, end + 1, n);

            pathSize--;
        }
    }
}

char*** partition(char* s, int* returnSize,
                  int** returnColumnSizes) {

    int n = strlen(s);

    memset(dp, 0, sizeof(dp));

    // Precompute palindromes
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i; j < n; j++) {

            if (s[i] == s[j] &&
                (j - i <= 2 || dp[i + 1][j - 1])) {

                dp[i][j] = true;
            }
        }
    }

    result = NULL;
    colSizes = NULL;

    resultSize = 0;
    capacity = 0;
    pathSize = 0;

    backtrack(s, 0, n);

    *returnSize = resultSize;
    *returnColumnSizes = colSizes;

    return result;
}