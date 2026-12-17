
#include <stdio.h>
#include <stdint.h>

void gpio_set(uint32_t *reg, uint8_t pin)
{
    if (pin < 32)
        *reg |= (1U << pin);
}

void gpio_clear(uint32_t *reg, uint8_t pin)
{
    if (pin < 32)
        *reg &= ~(1U << pin);
}

uint8_t gpio_read(uint32_t *reg, uint8_t pin)
{
    if (pin < 32)
        return ((*reg >> pin) & 1U);

    return 0;
}

int main()
{
    uint32_t GPIO_REGISTER = 0;

    gpio_set(&GPIO_REGISTER, 3);
    gpio_set(&GPIO_REGISTER, 5);

    printf("Register value: 0x%08X\n", GPIO_REGISTER);

    printf("Pin 3: %u\n", gpio_read(&GPIO_REGISTER, 3));
    printf("Pin 5: %u\n", gpio_read(&GPIO_REGISTER, 5));

    gpio_clear(&GPIO_REGISTER, 3);

    printf("After clearing pin 3:\n");
    printf("Pin 3: %u\n", gpio_read(&GPIO_REGISTER, 3));
    printf("Pin 5: %u\n", gpio_read(&GPIO_REGISTER, 5));

    return 0;
}
