
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

int main()
{
    // Simulated SHT31 raw data bytes
    uint8_t temp_msb = 0x75;
    uint8_t temp_lsb = 0x30;

    uint8_t rh_msb = 0x9C;
    uint8_t rh_lsb = 0x40;

    // Combine bytes into 16-bit raw values
    uint16_t raw_temp =
        ((uint16_t)temp_msb << 8) | temp_lsb;

    uint16_t raw_rh =
        ((uint16_t)rh_msb << 8) | rh_lsb;

    printf("SHT31 SENSOR CONVERSION\n");
    printf("-----------------------\n");

    printf("Raw Temperature: %u\n", raw_temp);
    printf("Raw Humidity: %u\n\n", raw_rh);

    // METHOD 1: FLOAT CALCULATION

    float temperature =
        -45.0f + (175.0f * raw_temp / 65535.0f);

    float humidity =
        (100.0f * raw_rh / 65535.0f);

    printf("FLOAT METHOD\n");
    printf("Temperature: %.2f C\n", temperature);
    printf("Humidity: %.2f %%RH\n\n", humidity);

    // METHOD 2: INTEGER-ONLY CALCULATION
    // Results are stored in hundredths.

    int32_t temp_centi =
        -4500 + (int32_t)
        ((17500UL * raw_temp + 32767UL) / 65535UL);

    uint32_t rh_centi =
        (10000UL * raw_rh + 32767UL) / 65535UL;

    printf("INTEGER METHOD\n");

    printf("Temperature: %d.%02d C\n",
           temp_centi / 100,
           abs(temp_centi % 100));

    printf("Humidity: %u.%02u %%RH\n",
           (unsigned int)(rh_centi / 100),
           (unsigned int)(rh_centi % 100));

    return 0;
}
