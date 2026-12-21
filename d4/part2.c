#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KiB 1024
#define BUFFER_SIZE KiB * 64

// set stack size to higher to run this as is, i set mine to 0x10000000 (256MiB)

int main(void) {
    char buff[BUFFER_SIZE] = {0};
    int allowed[256] = {0};

    allowed['r'] = 1;
    allowed['o'] = 1;
    allowed['y'] = 1;
    allowed['g'] = 1;
    allowed['b'] = 1;
    allowed['v'] = 1;

    int offset = 0;
    while (fgets(buff + offset, BUFFER_SIZE - offset, stdin)) {
        if (buff[offset] == '\n' || buff[offset] == '\0')
            break;
        offset = strlen(buff) - 1;
    }
    int min = 0;
    int seen[256] = {0};
    int locations[256][BUFFER_SIZE] = {0};
    int buffer_len = strlen(buff);
    for (int i = 0; i < buffer_len; i++) {
        int c = (int)buff[i];
        if (!allowed[c])
            continue;
        locations[c][i] = 1;
        if (seen[c])
            continue;
        seen[c] = 1;
        min++;
    }
    if (min <= 1) {
        printf("o: 1");
        exit(0);
    }
    // so expected_spot % our_len = position should be
    for (int l = min; l < buffer_len; l++) {
        int new[BUFFER_SIZE] = {0};
        int possible = 1;
        for (int c = 0; c < 256 && possible; c++) {
            if (!seen[c])
                continue;
            for (int i = 0; i < BUFFER_SIZE; i++) {
                if (!locations[c][i])
                    continue;
                int p = i % l;
                if (new[p] && new[p] != c) {
                    possible = 0;
                    break;
                }
                new[p] = c;
            }
        }
        if (possible) {
            printf("o: %d", l);
            exit(0);
        }
    }

    return 1;
}
