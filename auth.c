#include "auth.h"
#include "books.h"
#include "transactions.h"
#include "reports.h"
#include "users.h"

int adminLogin(User *loggedUser)
{
    char username[50];
    char password[50];

    clearScreen();

    printHeader("                       ADMIN LOGIN");

    printf("Username: ");
    getString(username, sizeof(username));

    printf("Password: ");
    getPassword(password);

    if (validateUser(username, password, loggedUser) && loggedUser->isAdmin)
    {
        printSuccess("Admin login successful.");
        return 1;
    }

    printError("Invalid admin credentials.");

    return 0;
}

int studentLogin(User *loggedUser)
{
    char username[50];
    char password[50];

    clearScreen();

    printHeader("                         STUDENT LOGIN");

    printf("Username: ");
    getString(username, sizeof(username));

    printf("Password: ");
    getPassword(password);

    if (validateUser(username, password, loggedUser) && !loggedUser->isAdmin)
    {
        printSuccess("Student login successful.");
        return 1;
    }

    printError("Invalid student credentials.");

    return 0;
}

int login(User *loggedUser)
{
    char username[50];
    char password[50];

    clearScreen();

    printHeader("               EEE DU LIBRARY MANAGEMENT SYSTEM");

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

        printHeader("                      ADMIN PANEL");

        printf("Logged in as: %s\n\n", loggedUser->fullName);

        printf("1. Add Book\n");
        printf("2. Remove Book\n");
        printf("3. Update Book\n");
        printf("4. Search Books\n");
        printf("5. View Available Books\n\n");
        printf("6. Register New Student\n");
        printf("7. Remove Student\n");
        printf("8. Students List\n");
        printf("9. Search Student\n\n");
        printf("10. Issue Book\n");
        printf("11. Return Book\n");
        printf("12. Issued Books\n");
        printf("13. Overdue Books\n");
        printf("14. View Issue History\n\n");
        printf("15. Reports\n");
        printf("16. Export Reports (CSV)\n\n");
        printf("17. Logout\n");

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
            registerStudent();
            break;

        case 7:
            removeStudent();
            break;

        case 8:
            listStudents();
            break;

        case 9:
            searchStudent();
            break;

        case 10:
            issueBook();
            break;

        case 11:
            returnBook();
            break;

        case 12:
            issuedBooksReport();
            break;

        case 13:
            overdueBooksReport();
            break;

        case 14:
            viewIssueHistory();
            break;

        case 15:
            reportsMenu();
            break;

        case 16:
            exportBooksCSV();
            break;

        case 17:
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

        printHeader("                       STUDENT PANEL");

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
