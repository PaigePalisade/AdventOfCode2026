#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define INPUT_FILE "input.txt"

typedef struct {
    char a;
    char b;
    char instr;
} Button;

int applyButton(int value, Button b) {
    int old_value = value;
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
    // implement the four digit limit
    if (value > 9999) {
        return old_value;
    }
    return value;
}

int table[10000] = {0};

// dfs through every possible button combination
// in order to not search infinitely, we skip searching any paths starting at a value we've seen before
void searchButtons(int value, Button* buttons, int numButtons) {
    table[value] = 1;
    for (int i = 0; i < numButtons; i++) {
        int newValue = applyButton(value, buttons[i]);
        if (!table[newValue]) {
            searchButtons(newValue, buttons, numButtons);
        }
    }
}

int main() {
    FILE* f = fopen(INPUT_FILE, "r");

    long sum = 0;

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

    searchButtons(0, buttons, numButtons);

    for (int i = 0; i < 10000; i++) {
        if (table[i]) {
            sum += i;
        }
    }

    printf("%ld\n", sum);

    return 0;
}