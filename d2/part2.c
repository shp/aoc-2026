#include <stdio.h>
#include <string.h>

#define KiB 1024
#define BUFFER_SIZE 16 * KiB

int main(void) {
    char buff[BUFFER_SIZE] = {0};
    int counts[256] = {0};
    while (fgets(buff, BUFFER_SIZE, stdin)) {
        if (buff[0] == '\0' || buff[0] == '\n')
            break;
        for (int i = 0; i < BUFFER_SIZE; i++) {
            if (buff[i] == '\n' || buff[i] == '\0')
                break;
            counts[(int)buff[i]]++;
        }
        memset(buff, 0, BUFFER_SIZE);
    }

    unsigned long long res = 0;

    // theres probably a better way to do the math but meh

    res += counts['r'] * 6;
    res += counts['o'] * 6;
    res += counts['y'] * 6;
    res += counts['g'] * 6;
    res += counts['b'] * 6;
    res += counts['v'] * 6;

    res -= (counts['o'] > 0) * 5;
    res -= (counts['o'] == 0 && counts['y'] > 0) * 4;
    res -= (counts['o'] == 0 && counts['y'] == 0 && counts['g'] > 0) * 3;
    res -= (counts['o'] == 0 && counts['y'] == 0 && counts['g'] == 0 &&
            counts['b'] > 0) *
           2;
    res -= (counts['o'] == 0 && counts['y'] == 0 && counts['g'] == 0 &&
            counts['b'] == 0 && counts['v'] > 0) *
           1;

    printf("\n");
    printf("o: %llu\n", res);
    return 0;
}
