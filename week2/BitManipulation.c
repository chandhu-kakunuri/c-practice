
#include <stdio.h>
#include <stdint.h>

// 1. Set a bit
#define SET_BIT(reg, n) \
    ((reg) |= (1U << (n)))

// 2. Clear a bit
#define CLEAR_BIT(reg, n) \
    ((reg) &= ~(1U << (n)))

// 3. Toggle a bit
#define TOGGLE_BIT(reg, n) \
    ((reg) ^= (1U << (n)))

// 4. Read a bit
#define READ_BIT(reg, n) \
    (((reg) >> (n)) & 1U)

// 5. Write value into bits 4-6
#define WRITE_FIELD(reg, value) \
    ((reg) = ((reg) & ~(7U << 4)) | (((value) & 7U) << 4))

// Print 32-bit binary representation
void printBinary(uint32_t num)
{
    for (int i = 31; i >= 0; i--)
    {
        printf("%u", (unsigned)((num >> i) & 1U));

        if (i % 8 == 0)
            printf(" ");
    }

    printf("\n");
}

int main()
{
    uint32_t reg = 0;

    printf("Initial register:\n");
    printBinary(reg);

    // SET BIT 2
    SET_BIT(reg, 2);
    printf("\nAfter SET_BIT(reg, 2):\n");
    printBinary(reg);

    // CLEAR BIT 2
    CLEAR_BIT(reg, 2);
    printf("\nAfter CLEAR_BIT(reg, 2):\n");
    printBinary(reg);

    // TOGGLE BIT 3
    TOGGLE_BIT(reg, 3);
    printf("\nAfter TOGGLE_BIT(reg, 3):\n");
    printBinary(reg);

    // READ BIT 3
    printf("\nREAD_BIT(reg, 3) = %u\n",
           (unsigned)READ_BIT(reg, 3));

    // WRITE VALUE 5 INTO BITS 4-6
    WRITE_FIELD(reg, 5);
    printf("\nAfter WRITE_FIELD(reg, 5):\n");
    printBinary(reg);

    return 0;
}
