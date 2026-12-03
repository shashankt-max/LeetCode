
#include <stdlib.h>

int result[720][6];
int returnColumnSizes[720];
int resultSize = 0;

int path[6];
int used[6];

void backtrack(int* nums, int numsSize, int depth) {
    if (depth == numsSize) {
        for (int i = 0; i < numsSize; i++) {
            result[resultSize][i] = path[i];
        }

        returnColumnSizes[resultSize] = numsSize;
        resultSize++;
        return;
    }

    for (int i = 0; i < numsSize; i++) {
        if (!used[i]) {
            used[i] = 1;
            path[depth] = nums[i];

            backtrack(nums, numsSize, depth + 1);

            used[i] = 0;
        }
    }
}

int** permute(int* nums, int numsSize,
              int* returnSize, int** returnColumnSizesPtr) {
    resultSize = 0;

    for (int i = 0; i < numsSize; i++) {
        used[i] = 0;
    }

    backtrack(nums, numsSize, 0);

    int** answer = malloc(resultSize * sizeof(int*));

    for (int i = 0; i < resultSize; i++) {
        answer[i] = malloc(numsSize * sizeof(int));

        for (int j = 0; j < numsSize; j++) {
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
