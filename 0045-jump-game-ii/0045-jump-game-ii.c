
int jump(int* nums, int numsSize) {
    int jumps = 0;
    int currentEnd = 0;
    int farthest = 0;

    for (int i = 0; i < numsSize - 1; i++) {
        // Find the farthest position reachable
        if (i + nums[i] > farthest)
            farthest = i + nums[i];

        // End of current jump range
        if (i == currentEnd) {
            jumps++;
            currentEnd = farthest;

            // Reached or crossed the last index
            if (currentEnd >= numsSize - 1)
                break;
        }
    }

    return jumps;
}
