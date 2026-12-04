
#include <stdlib.h>

int** result;
int* returnColumnSizes;
int resultSize;
int path[10];
int pathSize;

void backtrack(int* nums, int numsSize, int start) {
    // Store the current subset
    result = realloc(result, (resultSize + 1) * sizeof(int*));
    returnColumnSizes = realloc(returnColumnSizes,
                                (resultSize + 1) * sizeof(int));

    result[resultSize] = malloc((pathSize > 0 ? pathSize : 1) * sizeof(int));

    for (int i = 0; i < pathSize; i++) {
        result[resultSize][i] = path[i];
    }

    returnColumnSizes[resultSize] = pathSize;
    resultSize++;

    // Try adding remaining elements
    for (int i = start; i < numsSize; i++) {
        path[pathSize++] = nums[i];

        backtrack(nums, numsSize, i + 1);

        pathSize--;
    }
}

int** subsets(int* nums, int numsSize, int* returnSize,
              int** returnColumnSizesPtr) {

    result = NULL;
    returnColumnSizes = NULL;
    resultSize = 0;
    pathSize = 0;

    backtrack(nums, numsSize, 0);

    *returnSize = resultSize;
    *returnColumnSizesPtr = returnColumnSizes;

    return result;
}
