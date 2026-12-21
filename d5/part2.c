#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OUTPUT 16384
#define MAX_DISPLAY_DIGITS 4
#define MAX_BUTTONS 16
#define MAX_BUTTON_LEN 8
#define BUFFER_SIZE MAX_BUTTONS *MAX_BUTTON_LEN

typedef enum {
    BUTTON_NUMBER = 0,
    BUTTON_MULTIPLY,
    BUTTON_DIVIDE,
    BUTTON_CHANGE,
    BUTTON_OCTAL,
    BUTTON_BACKSPACE
} ButtonCode;

typedef struct {
    ButtonCode code;
    int val[2];
} Button;

void do_button_action(Button *b, int *total) {
    int new = 0;
    switch (b->code) {
    case BUTTON_NUMBER:
        new = *total * 10 + b->val[0];
        break;
    case BUTTON_MULTIPLY:
        new = *total * b->val[0];
        break;
    case BUTTON_DIVIDE:
        new = *total / b->val[0];
        break;
    case BUTTON_CHANGE:
        char buff[MAX_DISPLAY_DIGITS + 1] = {0};
        char num[3] = {0};
        snprintf(buff, MAX_DISPLAY_DIGITS + 1, "%d", *total);
        snprintf(num, 3, "%d%d", b->val[0], b->val[1]);
        for (int i = 0; i < MAX_DISPLAY_DIGITS; i++) {
            if (buff[i] == '\0')
                break;
            if (buff[i] == num[0])
                buff[i] = num[1];
        }
        new = atoi(buff);
        break;
    case BUTTON_OCTAL:
        int res = 0;
        for (int i = 0; *total; i++) {
            res += ((int)pow(10, i)) * (*total % 8);
            *total /= 8;
        }
        new = res;
        break;
    case BUTTON_BACKSPACE:
        new = *total / 10;
        break;
    }
    if (new > 9999)
        return;
    *total = new;
}

int main(void) {
    char buff[BUFFER_SIZE] = {0};
    fgets(buff, BUFFER_SIZE, stdin);

    Button buttons[MAX_BUTTONS] = {0};
    int button_count = 0;
    for (int i = 0; i < BUFFER_SIZE; i++) {
        char c = buff[i];
        if (c == '\n' || c == '\0')
            break;
        if (c != '[')
            continue;
        Button b = {0};
        char text[MAX_BUTTON_LEN] = {0};
        int j = 0;
        i++;
        for (; j < BUFFER_SIZE - i && buff[i + j] != ']'; j++) {
            text[j] = buff[i + j];
        }
        if (!strcmp(text, "bksp")) {
            b.code = BUTTON_BACKSPACE;
        } else if (!strcmp(text, "oct")) {
            b.code = BUTTON_OCTAL;
        } else if (text[0] == '*') {
            b.code = BUTTON_MULTIPLY;
            b.val[0] = atoi(text + 1);
        } else if (text[0] == '/') {
            b.code = BUTTON_DIVIDE;
            b.val[0] = atoi(text + 1);
        } else if (text[1] == '-' && text[2] == '>') {
            b.code = BUTTON_CHANGE;
            text[1] = '\0';
            b.val[0] = atoi(text);
            b.val[1] = atoi(text + 3);
        } else {
            b.code = BUTTON_NUMBER;
            b.val[0] = atoi(text);
        }
        buttons[button_count++] = b;
        i += j;
    }
    int seen[MAX_OUTPUT] = {0};
    int new_finds = 0;

    for (int i = 0; i < button_count; i++) {
        int n = 0;
        do_button_action(&buttons[i], &n);
        seen[n] = 1;
    }

    do {
        new_finds = 0;
        for (int i = 0; i < button_count; i++) {
            Button b = buttons[i];
            for (int j = 1; j < MAX_OUTPUT; j++) {
                if (seen[j]) {
                    int n = j;
                    do_button_action(&b, &n);
                    if (n == j || seen[n])
                        continue;
                    seen[n] = 1;
                    new_finds++;
                }
            }
        }
    } while (new_finds);

    int res = 0;

    for (int i = 0; i < MAX_OUTPUT; i++) {
        if (seen[i]) {
            res += i;
        }
    }

    printf("o: %d\n", res);

    return 0;
}
