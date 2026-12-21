#include <stdio.h>
#include <string.h>

#define BUFFER_SIZE 16

int main(void) {
    int res = 0;
    char buff[BUFFER_SIZE] = {0};
    int allowed[256] = {0};

    allowed['r'] = 1;
    allowed['o'] = 1;
    allowed['y'] = 1;
    allowed['g'] = 1;
    allowed['b'] = 1;
    allowed['v'] = 1;

    while (fgets(buff, BUFFER_SIZE, stdin)) {
        if (buff[0] == '\n' || buff[0] == '\0')
            break;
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
        memset(buff, 0, buffer_len);
        if (min <= 1) {
            res++;
            continue;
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
                res += l;
                break;
            }
        }
    }

    printf("o: %d", res);
    return 0;
}
