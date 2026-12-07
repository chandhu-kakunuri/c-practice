
#include <stdio.h>
#include <stdint.h>

// Union to check endianness
union Endian
{
    uint32_t num;
    uint8_t byte[4];
};

int main()
{
    // 1. Combine MSB and LSB
    uint8_t msb = 0x12;
    uint8_t lsb = 0x34;

    uint16_t result = ((uint16_t)msb << 8) | lsb;

    printf("1. COMBINE MSB AND LSB\n");
    printf("MSB = 0x%02X\n", msb);
    printf("LSB = 0x%02X\n", lsb);
    printf("Combined value = 0x%04X\n\n", result);


    // 2. Split uint32_t into 4 bytes
    uint32_t num = 0x12345678;

    uint8_t byte0 = num & 0xFF;
    uint8_t byte1 = (num >> 8) & 0xFF;
    uint8_t byte2 = (num >> 16) & 0xFF;
    uint8_t byte3 = (num >> 24) & 0xFF;

    printf("2. SPLIT 32-BIT NUMBER\n");
    printf("Original number = 0x%08X\n", num);
    printf("Byte 3 = 0x%02X\n", byte3);
    printf("Byte 2 = 0x%02X\n", byte2);
    printf("Byte 1 = 0x%02X\n", byte1);
    printf("Byte 0 = 0x%02X\n\n", byte0);


    // 3. Check Endianness using union
    union Endian data;

    data.num = 0x12345678;

    printf("3. CHECK ENDIANNESS\n");
    printf("Memory Byte 0 = 0x%02X\n", data.byte[0]);

    if (data.byte[0] == 0x78)
    {
        printf("System is Little Endian\n");
    }
    else if (data.byte[0] == 0x12)
    {
        printf("System is Big Endian\n");
    }
    else
    {
        printf("System has an unusual byte order\n");
    }

    return 0;
}
