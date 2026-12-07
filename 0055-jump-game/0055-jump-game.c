
#include <stdbool.h>

bool canJump(int* nums, int numsSize) {
    int farthest = 0;

    for (int i = 0; i < numsSize; i++) {
        // Current index is unreachable
        if (i > farthest)
            return false;

        // Update maximum reachable position
        if (i + nums[i] > farthest)
            farthest = i + nums[i];

        // Last index is reachable
        if (farthest >= numsSize - 1)
            return true;
    }

    return true;
}
