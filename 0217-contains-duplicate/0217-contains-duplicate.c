#include <stdbool.h>
#include <stdlib.h>

static int compareInts(const void* a, const void* b) {
    int intA = *(const int*)a;
    int intB = *(const int*)b;
    if (intA < intB) return -1;
    if (intA > intB) return 1;
    return 0;
}

bool containsDuplicate(int* nums, int numsSize) {
    if (nums == NULL || numsSize <= 1) {
        return false;
    }

    qsort(nums, (size_t)numsSize, sizeof(int), compareInts);

    for (int i = 1; i < numsSize; i++) {
        if (nums[i] == nums[i - 1]) {
            return true;
        }
    }

    return false;
}
