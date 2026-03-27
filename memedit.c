#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 16

uint8_t memory[SIZE];

// Initialize random memory
void init_memory() {
    for (int i = 0; i < SIZE; i++) {
        memory[i] = rand() % 256;
    }
}

// Print memory
void print_memory() {
    printf("\nIdx   Hex    Binary\n");
    printf("---------------------------\n");

    for (int i = 0; i < SIZE; i++) {
        printf("%2d   0x%02X   ", i, memory[i]);

        for (int bit = 7; bit >= 0; bit--) {
            printf("%d", (memory[i] >> bit) & 1);
        }
        printf("\n");
    }
}

// Bit operations
void flip_bit(int byteIndex, int bitIndex) {
    memory[byteIndex] ^= (1 << bitIndex);
}

void set_bit(int byteIndex, int bitIndex) {
    memory[byteIndex] |= (1 << bitIndex);
}

void clear_bit(int byteIndex, int bitIndex) {
    memory[byteIndex] &= ~(1 << bitIndex);
}

int main() {
    int choice, byteIndex, bitIndex;

    srand(time(NULL));
    init_memory();

    while (1) {
        print_memory();

        printf("\n===== MINI MEMORY EDITOR =====\n");
        printf("1. Flip the bit\n");
        printf("2. Set a bit\n");
        printf("3. Clear a bit\n");
        printf("4. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 4) {
            printf("Exiting...\n");
            break;
        }

        switch (choice) {
            case 1:
                printf("\nYou selected: Flip the bit\n");
                break;
            case 2:
                printf("\nYou selected: Set a bit\n");
                break;
            case 3:
                printf("\nYou selected: Clear a bit\n");
                break;
            default:
                printf("Invalid choice!\n");
                continue;
        }

        // Updated prompts 👇
        printf("Enter BYTE INDEX (0-15): ");
        scanf("%d", &byteIndex);

        printf("Enter BIT INDEX (0-7): ");
        scanf("%d", &bitIndex);

        if (byteIndex < 0 || byteIndex >= SIZE || bitIndex < 0 || bitIndex > 7) {
            printf("Invalid input!\n");
            continue;
        }

        switch (choice) {
            case 1:
                flip_bit(byteIndex, bitIndex);
                printf("Bit flipped successfully!\n");
                break;
            case 2:
                set_bit(byteIndex, bitIndex);
                printf("Bit set successfully!\n");
                break;
            case 3:
                clear_bit(byteIndex, bitIndex);
                printf("Bit cleared successfully!\n");
                break;
        }
    }

    return 0;
}