#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIGITS 4
#define MAX_NUMBER 1000
#define AMOUNT_OF_HIGHEST 3

// obviously should use some kind of stack/heap but im too lazy
int main(void) {
    char buff[DIGITS + 1] = {0};

    int nums[MAX_NUMBER] = {0};

    while (fgets(buff, sizeof(buff), stdin)) {
        int n = atoi(buff);
        nums[n]++;
        memset(buff, 0, DIGITS + 1);
        if (!n)
            break;
    }

    printf("\n");

    int indexes[AMOUNT_OF_HIGHEST] = {0};
    int amounts[AMOUNT_OF_HIGHEST] = {0};

    for (int i = 1; i < AMOUNT_OF_HIGHEST + 1; i++) {
        indexes[i] = i;
        amounts[i] = nums[i];
    }
    // sort so you can go highest to lowest and move rest down
    // obv should be a quicker sort than bubble (or just a heap in general but
    // meh)
    for (int i = 0; i < AMOUNT_OF_HIGHEST - 1; i++) {
        for (int j = 0; j < AMOUNT_OF_HIGHEST - i - 1; j++) {
            int curr = amounts[j];
            int next = amounts[j + 1];
            if (curr < next || next == 0) {
                int currIndex = indexes[j];
                amounts[j] = next;
                amounts[j + 1] = curr;
                indexes[j] = indexes[j + 1];
                indexes[j + 1] = currIndex;
            }
        }
    }
    for (int i = AMOUNT_OF_HIGHEST; i < MAX_NUMBER; i++) {
        int n = nums[i];
        if (n > 0 && (n < amounts[0] || amounts[0] == 0)) {
            amounts[0] = n;
            indexes[0] = i;
            for (int j = 0; j < AMOUNT_OF_HIGHEST - 1; j++) {
                int next = amounts[j + 1];
                if (next <= n && next > 0)
                    break;
                amounts[j] = next;
                amounts[j + 1] = n;
                indexes[j] = indexes[j + 1];
                indexes[j + 1] = i;
            }
        }
    }

    unsigned long long res = 1;
    for (int i = 0; i < AMOUNT_OF_HIGHEST; i++) {
        printf("n: %d a: %d\n", indexes[i], amounts[i]);
        res *= indexes[i];
    }
    printf("o: %llu\n", res);

    return 0;
}
