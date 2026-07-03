#include <windows.h>
#include <direct.h>

#include "auth.h"
#include "books.h"
#include "transactions.h"
#include "reports.h"
#include "users.h"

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

        printf("\n");

        switch (choice)
        {

        case 1:
        {
            int loginType;

            printf("1. Admin Login\n");
            printf("2. Student Login\n");

            printf("\nChoice: ");

            loginType = getInteger();

            if (loginType == 1)
            {
                if (adminLogin(&loggedUser))
                {
                    adminMenu(&loggedUser);
                }
            }
            else if (loginType == 2)
            {
                if (studentLogin(&loggedUser))
                {
                    studentMenu(&loggedUser);
                }
            }
            else
            {
                printError("Invalid choice.");
            }

            pauseScreen();
            break;
        }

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
