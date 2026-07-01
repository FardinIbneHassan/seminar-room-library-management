#include <windows.h>
#include <direct.h>

#include "auth.h"
#include "books.h"
#include "transactions.h"
#include "reports.h"

int main()
{
    /* Create data folder if missing */
    _mkdir("data");

    /* Enable ANSI colors on Windows */
    // HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    // DWORD dwMode = 0;

    // GetConsoleMode(hOut, &dwMode);

    // dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;

    // SetConsoleMode(hOut, dwMode);

    User loggedUser;

    initializeUsers();
    initializeBooks();
    initializeTransactions();

    while (1)
    {
        clearScreen();

        printHeader(
            "EEE SEMINAR ROOM BOOK MANAGEMENT SYSTEM");

        printf("1. Login\n");
        printf("0. Exit\n");

        printf("\nChoice: ");

        int choice = getInteger();

        switch (choice)
        {
        case 1:

            if (login(&loggedUser))
            {
                if (loggedUser.isAdmin)
                {
                    adminMenu(&loggedUser);
                }
                else
                {
                    studentMenu(&loggedUser);
                }
            }

            pauseScreen();
            break;

        case 0:

            clearScreen();

            printSuccess(
                "Thank you for using the system.");

            return 0;

        default:

            printError(
                "Invalid choice.");

            pauseScreen();
        }
    }

    return 0;
}
