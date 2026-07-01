#include "auth.h"
#include "books.h"
#include "transactions.h"
#include "reports.h"

int login(User *loggedUser)
{
    char username[50];
    char password[50];

    clearScreen();

    printHeader("EEE DU LIBRARY MANAGEMENT SYSTEM");

    printf("Username: ");
    getString(username, sizeof(username));

    printf("Password: ");
    getPassword(password);

    if (validateUser(username, password, loggedUser))
    {
        printSuccess("Login successful.");
        return 1;
    }

    printError("Invalid username or password.");
    return 0;
}

void adminMenu(User *loggedUser)
{
    int choice;

    while (1)
    {
        clearScreen();

        printHeader("ADMIN PANEL");

        printf("Logged in as: %s\n\n", loggedUser->fullName);

        printf("1. Add Book\n");
        printf("2. Remove Book\n");
        printf("3. Update Book\n");
        printf("4. Search Books\n");
        printf("5. View Available Books\n");
        printf("6. Issue Book\n");
        printf("7. Return Book\n");
        printf("8. Reports\n");
        printf("9. Export Reports (CSV)\n");
        printf("0. Logout\n");

        printf("\nChoice: ");

        choice = getInteger();

        switch (choice)
        {
        case 1:
            addBook();
            break;

        case 2:
            removeBook();
            break;

        case 3:
            updateBook();
            break;

        case 4:
            searchBooksMenu();
            break;

        case 5:
            listAvailableBooks();
            break;

        case 6:
            issueBook();
            break;

        case 7:
            returnBook();
            break;

        case 8:
            reportsMenu();
            break;

        case 9:
            exportBooksCSV();
            break;

        case 0:
            return;

        default:
            printError("Invalid choice.");
            pauseScreen();
        }
    }
}

void studentMenu(User *loggedUser)
{
    int choice;

    while (1)
    {
        clearScreen();

        printHeader("STUDENT PANEL");

        printf("Welcome %s\n\n", loggedUser->fullName);

        printf("1. Search Books\n");
        printf("2. View Available Books\n");
        printf("3. My Borrowing History\n");
        printf("4. Current Borrowed Books\n");
        printf("0. Logout\n");

        printf("\nChoice: ");

        choice = getInteger();

        switch (choice)
        {
        case 1:
            searchBooksMenu();
            break;

        case 2:
            listAvailableBooks();
            break;

        case 3:
            viewBorrowHistory(loggedUser->userID);
            break;

        case 4:
            viewCurrentBorrowedBooks(loggedUser->userID);
            break;

        case 0:
            return;

        default:
            printError("Invalid choice.");
            pauseScreen();
        }
    }
}
