
#include <stdlib.h>
#include <string.h>

char* convert(char* s, int numRows) {
    int len = strlen(s);

    if (numRows == 1 || numRows >= len) {
        return s;
    }

    char** rows = malloc(numRows * sizeof(char*));
    int* count = calloc(numRows, sizeof(int));

    for (int i = 0; i < numRows; i++) {
        rows[i] = malloc((len + 1) * sizeof(char));
    }

    int currentRow = 0;
    int direction = 1;

    // Arrange characters into zigzag rows
    for (int i = 0; i < len; i++) {
        rows[currentRow][count[currentRow]++] = s[i];

        if (currentRow == 0) {
            direction = 1;
        } else if (currentRow == numRows - 1) {
            direction = -1;
        }

        currentRow += direction;
    }

    // Combine all rows
    char* result = malloc((len + 1) * sizeof(char));
    int k = 0;

    for (int i = 0; i < numRows; i++) {
        for (int j = 0; j < count[i]; j++) {
            result[k++] = rows[i][j];
        }

        free(rows[i]);
    }

    result[k] = '\0';

    free(rows);
    free(count);

    return result;
}
