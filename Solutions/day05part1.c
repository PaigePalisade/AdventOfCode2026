#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define INPUT_FILE "example.txt"

typedef struct {
    char a;
    char b;
    char instr;
} Button;

int applyButton(int value, Button b) {
    if (b.instr == '0') {
        value = value * 10 + (b.a - '0');
    }
    if (b.instr == '*') {
        value *= b.a - '0';
    }
    if (b.instr == '/') {
        value /= b.a - '0';
    }
    if (b.instr == '>') {
        int newValue = 0;
        // special case to handle the implicit zero
        if (value == 0 && b.a == '0') {
            newValue = b.b - '0';
        }
        // non-standard for loop
        else for (int i = 1; value > 0; i *= 10) {
            int d = value % 10;
            value /= 10;
            if (d == b.a - '0') {
                newValue += (b.b - '0') * i;
            }
            else {
                newValue += d * i;
            }
        }
        value = newValue;
    }
    if (b.instr == 'o') {
        int newValue = 0;
        // non-standard for loop
        for (int i = 1; value > 0; i*=10) {
            int d = value % 8;
            value /= 8;
            newValue += d * i;
        }
        value = newValue;
    }
    if (b.instr == 'b') {
        value /= 10;
    }
    return value;
}

void printButton(Button b) {
    printf("[");
    if (b.instr == '0') {
        printf("%c] ", b.a);
    }
    if (b.instr == '*') {
        printf("*%c] ", b.a);
    }
    if (b.instr == '/') {
        printf("/%c] ", b.a);
    }
    if (b.instr == '>') {
        printf("%c->%c] ", b.a, b.b);
    }
    if (b.instr == 'o') {
        printf("oct] ");
    }
    if (b.instr == 'b') {
        printf("bksp] ");
    }
}

int main() {
    FILE* f = fopen(INPUT_FILE, "r");

    int sum = 0;

    Button buttons[20] = {0};
    int numButtons = 0;

    while (!feof(f)) {
        char c;
        fscanf(f, "[%c", &c);
        if ('0' <= c && c <= '9') {
            buttons[numButtons].a = c;
            buttons[numButtons].instr = '0';
            c = getc(f);
            if (c == '-') {
                fscanf(f, ">%c] ", &c);
                buttons[numButtons].b = c;
                buttons[numButtons].instr = '>';
            }
            else {
                fscanf(f, " ");
            }
        }
        else if (c == '*' || c == '/') {
            buttons[numButtons].instr = c;
            fscanf(f, "%c] ", &c);
            buttons[numButtons].a = c;
        }
        else if (c == 'o') {
            buttons[numButtons].instr = 'o';
            fscanf(f, "ct] ");
        }
        else if (c == 'b') {
            buttons[numButtons].instr = 'b';
            fscanf(f, "ksp] ");
        }
        numButtons ++;
    }

    // idk, I'm just going to try all possible 3 combinations, 9^3 is only 729
    // to avoid double counting, we will store each number we reach in a table
    // the biggest number we can reach is 9 * 9 * 9 = 729
    int table[1000] = {0};

    // doesn't check for fewer than three button presses but it works on example and input
    for (int i = 0; i < numButtons; i++) {
        for (int j = 0; j < numButtons; j++) {
            for (int k = 0; k < numButtons; k++) {
                int value = 0;
                value = applyButton(value, buttons[i]);
                value = applyButton(value, buttons[j]);
                value = applyButton(value, buttons[k]);
                assert(value < 1000);
                if (!table[value]) {
                    printf("%d: ", value);
                    printButton(buttons[i]);
                    printButton(buttons[j]);
                    printButton(buttons[k]);
                    printf("\n");
                }
                table[value] = 1;
            }
        }
    }

    for (int i = 0; i < 1000; i++) {
        if (table[i]) {
            sum += i;
        }
    }

    printf("%d\n", sum);


    return 0;
}