#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void compress() {
    int seen_char = getchar();
    if (seen_char == EOF) {
        return; // Handle empty file gracefully
    }

    int next_char;
    int repeat_counter = 1;

    while ((next_char = getchar()) != EOF) {
        if (next_char == seen_char) {
            repeat_counter++;
            // If counter hits maximum safe byte value, flush it
            if (repeat_counter == 255) {
                putchar((char)seen_char);
                putchar((char)repeat_counter);
                
                // Read the next character fresh to reset the stream context
                seen_char = getchar();
                if (seen_char == EOF) {
                    return; 
                }
                repeat_counter = 1;
            }
        } else {
            putchar((char)seen_char);
            putchar((char)repeat_counter);
            repeat_counter = 1;
            seen_char = next_char;
        }
    }
    // Flush remaining characters
    putchar((char)seen_char);
    putchar((char)repeat_counter);
}

void decompress() {
    while (1) {
        int c = getchar();
        if (c == EOF) break;
        
        int count = getchar();
        if (count == EOF) break;
        
        for (int i = 0; i < count; i++) {
            putchar((char)c);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("usage : %s [compress|decompress]\n", argv[0]);
        exit(-1);
    }
    
    // Fixed: changed argv[2] to argv[1]
    if (!strcmp(argv[1], "compress")) {
        compress();
    } else if (!strcmp(argv[1], "decompress")) {
        decompress();
    } else {
        printf("usage : %s [compress|decompress]\n", argv[0]);
        exit(-1);
    }
    
    return 0;
}
