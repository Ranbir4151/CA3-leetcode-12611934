#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** fizzBuzz(int n, int* returnSize) {
    *returnSize = n;
    char** ans = (char**)malloc(n * sizeof(char*));
    if (ans == NULL) {
        *returnSize = 0;
        return NULL;
    }

    for (int i = 1; i <= n; i++) {
        if (i % 3 == 0 && i % 5 == 0) {
            ans[i - 1] = strdup("FizzBuzz");
        } else if (i % 3 == 0) {
            ans[i - 1] = strdup("Fizz");
        } else if (i % 5 == 0) {
            ans[i - 1] = strdup("Buzz");
        } else {
            ans[i - 1] = (char*)malloc(12 * sizeof(char));
            if (ans[i - 1] != NULL) {
                snprintf(ans[i - 1], 12, "%d", i);
            }
        }
    }

    return ans;
}