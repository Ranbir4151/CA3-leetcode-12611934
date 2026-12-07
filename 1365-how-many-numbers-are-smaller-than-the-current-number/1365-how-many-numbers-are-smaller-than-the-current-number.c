#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* smallerNumbersThanCurrent(int* nums, int numsSize, int* returnSize) {
    *returnSize = numsSize;
    if (nums == NULL || numsSize <= 0) {
        *returnSize = 0;
        return NULL;
    }

    int* ans = (int*)malloc(numsSize * sizeof(int));
    if (ans == NULL) {
        *returnSize = 0;
        return NULL;
    }

    // LeetCode constraints specify 0 <= nums[i] <= 100
    int count[101] = {0};
    for (int i = 0; i < numsSize; i++) {
        count[nums[i]]++;
    }

    // Convert count[v] to store how many numbers are strictly less than v
    int runningLess = 0;
    for (int v = 0; v <= 100; v++) {
        int c = count[v];
        count[v] = runningLess;
        runningLess += c;
    }

    for (int i = 0; i < numsSize; i++) {
        ans[i] = count[nums[i]];
    }

    return ans;
}