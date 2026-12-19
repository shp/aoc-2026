#include <stdio.h>
#include <string.h>

#define KiB 1024
#define BUFFER_SIZE KiB * 64

int main(void) {
    char buff[BUFFER_SIZE] = {0};
    fgets(buff, BUFFER_SIZE, stdin);
    int rowLen = strlen(buff) - 1;
    int offset = rowLen;
    while (fgets(buff + offset, BUFFER_SIZE - offset, stdin)) {
        if (buff[offset] == '\n' || buff[offset] == '\0')
            break;
        offset += rowLen;
    }

    printf("\n");
    int res = 0;

    // so i = row, j = column, k = distance
    for (int i = 0; i < rowLen - 1; i++) {
        for (int j = 0; j < rowLen - 1; j++) {
            const int n = i * rowLen + j;
            if (buff[n] == '.')
                continue;
            for (int k = 1; k < rowLen - j && k < rowLen - i; k++) {
                if (buff[n + k] == '#' && buff[n + k * rowLen] == '#' &&
                    buff[n + k + k * rowLen] == '#') {
                    res++;
                }
            }
        }
    }

    printf("o: %d\n", res);
    return 0;
}
