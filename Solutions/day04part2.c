#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_FILE "input.txt"

// because our part one function is effecient, the only thing we need to change is the buffer size for substr
int checkInstructions(int n, char* str, int str_len) {
    // copies the first n elements of the string to a substring that will be they hypothetical instruction list
    // this instruction may contain ?'s
    char substr[30000];
    memcpy(substr, str, n);
    substr[n] = '\0';
    // for each character in the string, we check the character in the substring mod the substring length
    // this gives us the looping behavior while allowing the string to end on a partial substring
    for (int i = 0; i < str_len; i++) {
        // the way the problem is worded is designed to tempt you into replacing every ? with every possible combination of colors
        // however, each ? must be the first non ? in the string it matches to
        if (substr[i % n] == '?') {
            substr[i % n] = str[i];
        }
        if (str[i] != '?' && str[i] != substr[i % n]) {
            return 0;
        }
    }
    return 1;
}


int main() {
    FILE* f = fopen(INPUT_FILE, "r");

    int count = 0;

    char str[30000] = {0};
    int str_len = 0;

    while (!feof(f)) {
        fscanf(f, "%c ", &str[str_len]);
        str_len ++;
    }

    for (int i = 1; i <= str_len; i++) {
        if (checkInstructions(i, str, str_len)) {
            count = i;
            break;
        }
    }

    printf("%d\n", count);

    return 0;
}