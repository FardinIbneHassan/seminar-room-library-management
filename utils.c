#include "utils.h"

/* -------------------------------- */
/* Screen Utilities */
/* -------------------------------- */

void clearScreen()
{
    system("cls");
}

void pauseScreen()
{
    printf("\n");
    system("pause");
}

void printHeader(const char *title)
{
    printf(BLUE);
    printf("============================================================\n");
    printf("%s\n", title);
    printf("============================================================\n");
    printf(RESET);
}

/* -------------------------------- */
/* Input Handling */
/* -------------------------------- */

void getString(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) != NULL)
    {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int getInteger()
{
    char buffer[100];

    while (1)
    {
        getString(buffer, sizeof(buffer));

        char *endptr;

        long value = strtol(buffer, &endptr, 10);

        if (*endptr == '\0')
            return (int)value;

        printError("Invalid integer. Try again:");
    }
}

double getDouble()
{
    char buffer[100];

    while (1)
    {
        getString(buffer, sizeof(buffer));

        char *endptr;

        double value = strtod(buffer, &endptr);

        if (*endptr == '\0')
            return value;

        printError("Invalid number. Try again:");
    }
}

/* -------------------------------- */
/* Password Masking */
/* -------------------------------- */

void getPassword(char *password)
{
    char ch;

    int i = 0;

    while ((ch = _getch()) != 13)
    {
        if (ch == 8)
        {
            if (i > 0)
            {
                i--;
                printf("\b \b");
            }
        }
        else
        {
            password[i++] = ch;
            printf("*");
        }
    }

    password[i] = '\0';

    printf("\n");
}

/* -------------------------------- */
/* Date Formatting */
/* -------------------------------- */

void formatDate(time_t date, char *buffer)
{
    struct tm *timeInfo;

    timeInfo = localtime(&date);

    strftime(
        buffer,
        30,
        "%d-%m-%Y",
        timeInfo);
}

/* -------------------------------- */
/* Colored Messages */
/* -------------------------------- */

void printSuccess(const char *msg)
{
    printf(GREEN "[SUCCESS] %s\n" RESET, msg);
}

void printError(const char *msg)
{
    printf(RED "[ERROR] %s\n" RESET, msg);
}

void printWarning(const char *msg)
{
    printf(YELLOW "[WARNING] %s\n" RESET, msg);
}

/* -------------------------------- */
/* File Utilities */
/* -------------------------------- */

int fileExists(const char *filename)
{
    FILE *fp = fopen(filename, "rb");

    if (fp)
    {
        fclose(fp);
        return 1;
    }

    return 0;
}
