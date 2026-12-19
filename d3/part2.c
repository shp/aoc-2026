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

    // so i = row, j = column, k = distance, l = rotation offset
    // only have to go 180 degrees around the pivot (n)
    for (int i = 0; i < rowLen - 1; i++) {
        for (int j = 0; j < rowLen - 1; j++) {
            const int n = i * rowLen + j;
            if (buff[n] == '.')
                continue;
            for (int k = 1; k < rowLen; k++) {
                for (int l = 0; l < k; l++) {
                    if (j + k - l >= rowLen || j - l < 0 || j + k - (l * 2) < 0)
                        continue;
                    if (buff[n + k - l + rowLen * l] == '#' &&
                        buff[n - l + (k - l) * rowLen] == '#' &&
                        buff[n + k - (l * 2) + k * rowLen] == '#') {
                        res++;
                    }
                }
            }
        }
    }

    printf("o: %d\n", res);
    return 0;
}

/*

    1 got 1 variation
    2 got 2 variations
    3 got 3 etc..


    ..#...#
    .......
    .......
    .......
    ..#...#
    .......
    .......

    ..#....
    .....#.
    .......
    .#.....
    ....#..
    .......
    .......

    ..#....
    .......
    #...#..
    .......
    ..#....
    .......
    .......

    invalid but example:
    ..#....
   #.......
    .......
    ...#...
    #......
    .......
    .......

*/
