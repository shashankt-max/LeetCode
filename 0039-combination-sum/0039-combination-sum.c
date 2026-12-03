
#include <stdlib.h>

int result[150][40];
int returnColumnSizes[150];
int resultSize = 0;

int path[40];
int pathSize = 0;

void backtrack(int* candidates, int candidatesSize, int target, int start) {
    if (target == 0) {
        for (int i = 0; i < pathSize; i++) {
            result[resultSize][i] = path[i];
        }

        returnColumnSizes[resultSize] = pathSize;
        resultSize++;
        return;
    }

    for (int i = start; i < candidatesSize; i++) {
        if (candidates[i] > target) {
            continue;
        }

        path[pathSize++] = candidates[i];

        // Pass i again because the same number can be reused.
        backtrack(candidates, candidatesSize, target - candidates[i], i);

        pathSize--;
    }
}

int** combinationSum(int* candidates, int candidatesSize, int target,
                     int* returnSize, int** returnColumnSizesPtr) {
    resultSize = 0;
    pathSize = 0;

    backtrack(candidates, candidatesSize, target, 0);

    int** answer = malloc(resultSize * sizeof(int*));

    for (int i = 0; i < resultSize; i++) {
        answer[i] = malloc(returnColumnSizes[i] * sizeof(int));

        for (int j = 0; j < returnColumnSizes[i]; j++) {
            answer[i][j] = result[i][j];
        }
    }

    *returnSize = resultSize;
    *returnColumnSizesPtr = malloc(resultSize * sizeof(int));

    for (int i = 0; i < resultSize; i++) {
        (*returnColumnSizesPtr)[i] = returnColumnSizes[i];
    }

    return answer;
}
