#include <stdlib.h>

static int compareInts(const void* a, const void* b) {
    int intA = *(const int*)a;
    int intB = *(const int*)b;
    if (intA < intB) return -1;
    if (intA > intB) return 1;
    return 0;
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** threeSum(int* nums, int numsSize, int* returnSize, int** returnColumnSizes) {
    *returnSize = 0;
    *returnColumnSizes = NULL;

    if (nums == NULL || numsSize < 3) {
        return NULL;
    }

    qsort(nums, (size_t)numsSize, sizeof(int), compareInts);

    int capacity = 64;
    int** ans = (int**)malloc((size_t)capacity * sizeof(int*));
    int* colSizes = (int*)malloc((size_t)capacity * sizeof(int));
    if (ans == NULL || colSizes == NULL) {
        free(ans);
        free(colSizes);
        return NULL;
    }

    for (int i = 0; i < numsSize - 2; i++) {
        if (nums[i] > 0) {
            break;
        }
        if (i > 0 && nums[i] == nums[i - 1]) {
            continue;
        }

        int left = i + 1;
        int right = numsSize - 1;

        while (left < right) {
            long long sum = (long long)nums[i] + (long long)nums[left] + (long long)nums[right];
            if (sum == 0) {
                if (*returnSize == capacity) {
                    capacity *= 2;
                    int** newAns = (int**)realloc(ans, (size_t)capacity * sizeof(int*));
                    int* newColSizes = (int*)realloc(colSizes, (size_t)capacity * sizeof(int));
                    if (newAns == NULL || newColSizes == NULL) {
                        free(newAns ? newAns : ans);
                        free(newColSizes ? newColSizes : colSizes);
                        *returnSize = 0;
                        return NULL;
                    }
                    ans = newAns;
                    colSizes = newColSizes;
                }

                int* triplet = (int*)malloc(3 * sizeof(int));
                triplet[0] = nums[i];
                triplet[1] = nums[left];
                triplet[2] = nums[right];

                ans[*returnSize] = triplet;
                colSizes[*returnSize] = 3;
                (*returnSize)++;

                int prevLeft = nums[left];
                int prevRight = nums[right];
                while (left < right && nums[left] == prevLeft) {
                    left++;
                }
                while (left < right && nums[right] == prevRight) {
                    right--;
                }
            } else if (sum < 0) {
                left++;
            } else {
                right--;
            }
        }
    }

    *returnColumnSizes = colSizes;
    return ans;
}