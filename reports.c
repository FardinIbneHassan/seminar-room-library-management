#include "reports.h"

/* -------------------------------- */
/* Reports Menu */
/* -------------------------------- */

void reportsMenu()
{
    int choice;

    while (1)
    {
        clearScreen();

        printHeader("                   REPORTS");

        printf("1. Available Books Report\n");
        printf("2. Issued Books Report\n");
        printf("3. Overdue Books Report\n");
        printf("4. Category-wise Report\n");
        printf("5. Detailed Books Report\n");
        printf("6. Export Full Report CSV\n");
        printf("0. Back\n");

        printf("\nChoice: ");

        choice = getInteger();

        switch (choice)
        {
        case 1:
            availableBooksReport();
            break;

        case 2:
            issuedBooksReport();
            break;

        case 3:
            overdueBooksReport();
            break;

        case 4:
            categoryWiseReport();
            break;

        case 5:
            detailedBooksReport();
            break;

        case 6:
            exportFullReportCSV();
            break;

        case 0:
            return;
        }
    }
}

/* -------------------------------- */
/* Available Books */
/* -------------------------------- */

void availableBooksReport()
{
    FILE *fp;

    Book book;

    clearScreen();

    printHeader("                    AVAILABLE BOOKS");

    fp = fopen(BOOKS_FILE, "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    printf("%-6.6s %-45.45s %-40.40s %-9.9s\n", "ID", "TITLE", "AUTHOR", "AVAILABLE");
    printf("------------------------------------------------------------------------------------------------------\n");

    while (fread(&book, sizeof(Book), 1, fp))
    {
        if (book.availableCopies > 0)
        {
            printf("%-6d %-45.45s %-40.40s %-9d\n",
                   book.bookID,
                   book.title,
                   book.author,
                   book.availableCopies);
        }
    }

    fclose(fp);

    pauseScreen();
}

/* -------------------------------- */
/* Issued Books */
/* -------------------------------- */

void issuedBooksReport()
{
    FILE *fp;

    Transaction transaction;

    char issueDate[30];

    clearScreen();

    printHeader("                   ISSUED BOOKS");

    fp = fopen(TRANSACTIONS_FILE, "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    printf("%-8s %-8s %-10s %-20s %-15s\n",
           "TID",
           "BOOK",
           "USER",
           "NAME",
           "ISSUED");

    printf("-----------------------------------------------------------------\n");

    while (fread(&transaction,
                 sizeof(Transaction),
                 1,
                 fp))
    {
        if (transaction.returned == 0)
        {
            User *user =
                findUserByID(
                    transaction.borrowerID);

            formatDate(
                transaction.issueDate,
                issueDate);

            printf("%-8d %-8d %-10d %-20s %-15s\n",
                   transaction.transactionID,
                   transaction.bookID,
                   transaction.borrowerID,
                   user ? user->fullName : "Unknown",
                   issueDate);
        }
    }

    fclose(fp);

    pauseScreen();
}

/* -------------------------------- */
/* Overdue Report */
/* -------------------------------- */

void overdueBooksReport()
{
    FILE *fp;

    Transaction transaction;

    char dueDate[30];

    clearScreen();

    printHeader("                OVERDUE BOOKS");

    fp = fopen(
        TRANSACTIONS_FILE,
        "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    printf("%-8s %-8s %-10s %-15s %-10s\n",
           "TID",
           "BOOK",
           "USER",
           "DUE",
           "FINE");

    printf("-------------------------------------------------------------\n");

    while (fread(
        &transaction,
        sizeof(Transaction),
        1,
        fp))
    {
        if (transaction.returned == 0)
        {
            double fine =
                calculateFine(
                    transaction.dueDate);

            if (fine > 0)
            {
                formatDate(
                    transaction.dueDate,
                    dueDate);

                printf("%-8d %-8d %-10d %-15s %-10.2lf\n",
                       transaction.transactionID,
                       transaction.bookID,
                       transaction.borrowerID,
                       dueDate,
                       fine);
            }
        }
    }

    fclose(fp);

    pauseScreen();
}

/* -------------------------------- */
/* Category Statistics */
/* -------------------------------- */

typedef struct
{
    char category[50];
    int count;
} CategoryStat;

void categoryWiseReport()
{
    FILE *fp;

    Book book;

    CategoryStat stats[100];

    int statCount = 0;

    clearScreen();

    printHeader("                    CATEGORY REPORT");

    fp = fopen(BOOKS_FILE, "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    while (fread(
        &book,
        sizeof(Book),
        1,
        fp))
    {
        int found = 0;

        for (int i = 0; i < statCount; i++)
        {
            if (strcmp(
                    stats[i].category,
                    book.category) == 0)
            {
                stats[i].count++;
                found = 1;
                break;
            }
        }

        if (!found)
        {
            strcpy(
                stats[statCount].category,
                book.category);

            stats[statCount].count = 1;

            statCount++;
        }
    }

    fclose(fp);

    printf("%-25s %-10s\n",
           "CATEGORY",
           "BOOKS");

    printf("------------------------------------\n");

    for (int i = 0; i < statCount; i++)
    {
        printf("%-25s %-10d\n",
               stats[i].category,
               stats[i].count);
    }

    pauseScreen();
}

/* -------------------------------- */
/* Detailed Report */
/* -------------------------------- */

void detailedBooksReport()
{
    FILE *fp;

    Book book;

    clearScreen();

    printHeader("                    DETAILED BOOK REPORT");

    fp = fopen(
        BOOKS_FILE,
        "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    while (fread(
        &book,
        sizeof(Book),
        1,
        fp))
    {
        printf(
            "\n=================================================\n");

        printf("Book ID : %d\n",
               book.bookID);

        printf("Title : %s\n",
               book.title);

        printf("Author : %s\n",
               book.author);

        printf("Edition : %s\n",
               book.edition);

        printf("Publisher : %s\n",
               book.publisher);

        printf("Category : %s\n",
               book.category);

        printf("Copies : %d/%d\n",
               book.availableCopies,
               book.totalCopies);

        Transaction *active =
            findActiveTransactionByBookID(
                book.bookID);

        if (active)
        {
            User *user =
                findUserByID(
                    active->borrowerID);

            char issueDate[30];
            char dueDate[30];

            formatDate(
                active->issueDate,
                issueDate);

            formatDate(
                active->dueDate,
                dueDate);

            printf(
                "\nBorrowed By : %s\n",
                user ? user->fullName : "Unknown");

            printf(
                "Issue Date : %s\n",
                issueDate);

            printf(
                "Due Date : %s\n",
                dueDate);
        }
    }

    fclose(fp);

    pauseScreen();
}

/* -------------------------------- */
/* CSV Export */
/* -------------------------------- */

void exportFullReportCSV()
{
    FILE *booksFile;
    FILE *csv;

    Book book;

    booksFile =
        fopen(
            BOOKS_FILE,
            "rb");

    if (!booksFile)
    {
        printError(
            "Books file missing.");

        pauseScreen();

        return;
    }

    csv =
        fopen(
            "full_report.csv",
            "w");

    fprintf(
        csv,
        "BookID,Title,Author,Edition,Publisher,Category,TotalCopies,AvailableCopies\n");

    while (fread(
        &book,
        sizeof(Book),
        1,
        booksFile))
    {
        fprintf(
            csv,
            "%d,%s,%s,%s,%s,%s,%d,%d\n",
            book.bookID,
            book.title,
            book.author,
            book.edition,
            book.publisher,
            book.category,
            book.totalCopies,
            book.availableCopies);
    }

    fclose(booksFile);
    fclose(csv);

    printSuccess(
        "full_report.csv exported.");

    pauseScreen();
}
