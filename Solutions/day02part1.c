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

    // start at red (0)
    char cur = 0;

    for (int i = 0; i < len; i++) {
        // find the next position to go to and convert it to int 0-5
        int next;
        for (int j = 0; j < 6; j++) {
            if (str[i] == ROYGBV[j]) {
                next = j;
            }
        }
        // get the forward distance to next position
        int d = next - cur;
        if (d <= 0) {
            d += 6;
        }
        
        cur = next;
        dist += d;
    }

    printf("%d\n", dist);

    return 0;
}