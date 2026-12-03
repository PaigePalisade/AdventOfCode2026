#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_FILE "input.txt"

int main() {
    FILE* f = fopen(INPUT_FILE, "r");

    int count = 0;

    char map[200][200] = {0};

    fscanf(f, "%s ", map[0]);
    int size = strlen(map[0]);
    for (int i = 1; i < size; i++) {
        fscanf(f, "%s ", map[i]);
    }

    for (int r = 0; r < size; r++) {
        for (int c = 0; c < size; c++) {
            if (map[r][c] == '#') {
                // check the three corners of every possible size of square
                for (int d = 1; r+d < size && c+d < size; d++) {
                    if (map[r+d][c] == '#' &&
                        map[r][c+d] == '#' &&
                        map[r+d][c+d] == '#') {
                            count ++;
                        }
                }
            }
        }
    }

    printf("%d\n", count);

    return 0;
}