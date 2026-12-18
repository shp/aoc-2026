#include <stdio.h>
#include <string.h>

#define KiB 1024
#define BUFFER_SIZE 16 * KiB

int main(void) {

    int char_map[256] = {0};
    char_map['r'] = 1;
    char_map['o'] = 2;
    char_map['y'] = 3;
    char_map['g'] = 4;
    char_map['b'] = 5;
    char_map['v'] = 6;

    unsigned long long res = 0;
    char buff[BUFFER_SIZE] = {0};
    while (fgets(buff, BUFFER_SIZE, stdin)) {
        if (buff[0] == '\0' || buff[0] == '\n')
            break;
        int s = char_map[(int)buff[0]];
        res += (s == 1) * 6 + s - 1;
        for (int i = 1; i < BUFFER_SIZE; i++) {
            if (buff[i] == '\n' || buff[i] == '\0')
                break;
            int p = char_map[(int)buff[i - 1]];
            int c = char_map[(int)buff[i]];
            res += (int)(p >= c) * 6 + c - p;
        }
        memset(buff, 0, BUFFER_SIZE);
    }

    printf("\n");
    printf("o: %llu\n", res);
    return 0;
}
