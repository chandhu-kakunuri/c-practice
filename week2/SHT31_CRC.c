
#include <stdio.h>
#include <stdint.h>

// Calculate SHT31 CRC-8
uint8_t calculateCRC(uint8_t data[], uint8_t length)
{
    uint8_t crc = 0xFF;

    for (uint8_t i = 0; i < length; i++)
    {
        crc ^= data[i];

        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80)
                crc = (crc << 1) ^ 0x31;
            else
                crc <<= 1;
        }
    }

    return crc;
}

int main()
{
    // Six bytes received from SHT31
    uint8_t sensorData[6] =
    {
        0x66, 0x66, 0x93,  // Temperature + CRC
        0x80, 0x00, 0xA2   // Humidity + CRC
    };

    // Separate temperature and humidity data
    uint8_t tempBytes[2] = {
        sensorData[0], sensorData[1]
    };

    uint8_t humBytes[2] = {
        sensorData[3], sensorData[4]
    };

    // Calculate CRC values
    uint8_t tempCRC = calculateCRC(tempBytes, 2);
    uint8_t humCRC = calculateCRC(humBytes, 2);

    // Validate CRC
    if (tempCRC != sensorData[2])
    {
        printf("Temperature CRC ERROR!\n");
        printf("Reading rejected.\n");
        return 1;
    }

    if (humCRC != sensorData[5])
    {
        printf("Humidity CRC ERROR!\n");
        printf("Reading rejected.\n");
        return 1;
    }

    // Combine bytes into raw values
    uint16_t rawTemp =
        ((uint16_t)sensorData[0] << 8) | sensorData[1];

    uint16_t rawHum =
        ((uint16_t)sensorData[3] << 8) | sensorData[4];

    // Convert raw values
    float temperature =
        -45.0f + (175.0f * rawTemp / 65535.0f);

    float humidity =
        100.0f * rawHum / 65535.0f;

    printf("CRC validation successful!\n");

    printf("Temperature: %.2f C\n", temperature);
    printf("Humidity: %.2f %%\n", humidity);

    return 0;
}
