#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INPUT_FILE "input.txt"

const char ROYGBV[] = "roygbv";

int main() {
    FILE* f = fopen(INPUT_FILE, "r");

    int dist = 0;

    char str[2000];

    fscanf(f, "%s ", str);

    int len = strlen(str);

    char cur = 0;

    // frequency table
    int freq[6] = {0};
    for (int i = 0; i < len; i++) {
        for (int j = 0; j < 6; j++) {
            if (str[i] == ROYGBV[j]) {
                freq[j] ++;
            }
        }
    }

    // red goes first
    dist = freq[0] * 6;
    int prev = 0;

    // go backwards after red
    for (int i = 5; i >= 1; i--) {
        if (freq[i] != 0) {
            // find the forward distance to the first of the next color
            int d = i - prev;
            if (d < 0) {
                d += 6;
            }
            dist += d;
            // the distance to each subsequent of the same color will always be 6
            dist += (freq[i]-1) * 6;
            prev = i;
        }
    }

    printf("%d\n", dist);

    return 0;
}