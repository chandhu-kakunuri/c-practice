
#include <stdio.h>
#include <string.h>

// Function 1
void led_on()
{
    printf("LED is ON\n");
}

// Function 2
void led_off()
{
    printf("LED is OFF\n");
}

// Function 3
void led_status()
{
    printf("LED Status: Working properly\n");
}

// Structure containing command name and function pointer
struct Command
{
    char *name;
    void (*function)(void);
};

// Command table
struct Command commands[] =
{
    {"ON", led_on},
    {"OFF", led_off},
    {"STATUS", led_status}
};

// Command handler
void handleCommand(char *input)
{
    int count = sizeof(commands) / sizeof(commands[0]);

    for (int i = 0; i < count; i++)
    {
        if (strcmp(input, commands[i].name) == 0)
        {
            commands[i].function();
            return;
        }
    }

    printf("Invalid command!\n");
}

int main()
{
    char command[20];

    while (1)
    {
        printf("\nEnter command (ON/OFF/STATUS/EXIT): ");
        scanf("%19s", command);

        if (strcmp(command, "EXIT") == 0)
        {
            printf("Program terminated.\n");
            break;
        }

        handleCommand(command);
    }

    return 0;
}
