#include <stdio.h>
#include <stdlib.h>

#define INPUT_FILE "input.txt"

int main() {
    FILE* f = fopen(INPUT_FILE, "r");

    int product = 1;

    int freq[1000] = {0};

    while (!feof(f)) {
        int id;
        fscanf(f, "%d ", &id);
        freq[id] ++;
    }

    // find 3 largest in freq
    for (int i = 0; i < 3; i++) {
        int largest = 0;
        int largest_id = 0;
        for (int j = 0; j < 1000; j++) {
            if (freq[j] > largest) {
                largest = freq[j];
                largest_id = j;
            }
        }
        product *= largest_id;
        freq[largest_id] = 0;
    }

    printf("%d\n", product);

    return 0;
}