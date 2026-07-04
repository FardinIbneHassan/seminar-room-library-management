#include "transactions.h"

/* -------------------------------- */
/* Initialization */
/* -------------------------------- */

void initializeTransactions()
{
    FILE *fp;

    fp = fopen(TRANSACTIONS_FILE, "ab");

    if (fp)
        fclose(fp);
}

/* -------------------------------- */
/* Transaction ID */
/* -------------------------------- */

int generateTransactionID()
{
    FILE *fp;

    Transaction transaction;

    int maxID = 5000;

    fp = fopen(TRANSACTIONS_FILE, "rb");

    if (!fp)
        return 5001;

    while (fread(&transaction,
                 sizeof(Transaction),
                 1,
                 fp))
    {
        if (transaction.transactionID > maxID)
            maxID = transaction.transactionID;
    }

    fclose(fp);

    return maxID + 1;
}

/* -------------------------------- */
/* Fine Calculation */
/* -------------------------------- */

double calculateFine(time_t dueDate)
{
    time_t currentDate;

    currentDate = time(NULL);

    if (currentDate <= dueDate)
        return 0.0;

    double daysLate;

    daysLate =
        difftime(currentDate,
                 dueDate) /
        (60 * 60 * 24);

    return daysLate * DAILY_FINE;
}

/* -------------------------------- */
/* Issue Book */
/* -------------------------------- */

void issueBook()
{
    int bookID;
    int borrowerID;

    Book *book;

    Transaction transaction;

    FILE *fp;

    clearScreen();

    printHeader("                     ISSUE BOOK");

    printf("Book ID: ");
    bookID = getInteger();

    book = findBookByID(bookID);

    if (!book)
    {
        printError("Book not found.");
        pauseScreen();
        return;
    }

    if (book->availableCopies <= 0)
    {
        printError("No copies available.");
        pauseScreen();
        return;
    }

    printf("Borrower ID: ");
    borrowerID = getInteger();

    if (!findUserByID(borrowerID))
    {
        printError("User not found.");
        pauseScreen();
        return;
    }

    transaction.transactionID =
        generateTransactionID();

    transaction.bookID =
        bookID;

    transaction.borrowerID =
        borrowerID;

    transaction.issueDate =
        time(NULL);

    transaction.dueDate =
        transaction.issueDate +
        (BORROW_DAYS * 24 * 60 * 60);

    transaction.returnDate = 0;

    transaction.fine = 0;

    transaction.returned = 0;

    fp = fopen(
        TRANSACTIONS_FILE,
        "ab");

    if (!fp)
    {
        printError("Transaction file error.");
        pauseScreen();
        return;
    }

    fwrite(
        &transaction,
        sizeof(Transaction),
        1,
        fp);

    fclose(fp);

    book->availableCopies--;

    if (book->availableCopies < book->totalCopies)
        book->flags |= BOOK_ISSUED;

    saveBook(*book);

    printSuccess("Book issued successfully.");

    printf("Transaction ID : %d\n",
           transaction.transactionID);

    pauseScreen();
}

/* -------------------------------- */
/* Return Book */
/* -------------------------------- */

void returnBook()
{
    int transactionID;

    Transaction transaction;

    FILE *fp;

    Book *book;

    clearScreen();

    printHeader("                    RETURN BOOK");

    printf("Transaction ID: ");

    transactionID = getInteger();

    fp = fopen(
        TRANSACTIONS_FILE,
        "rb+");

    if (!fp)
    {
        printError("Unable to open file.");
        pauseScreen();
        return;
    }

    while (fread(&transaction,
                 sizeof(Transaction),
                 1,
                 fp))
    {
        if (transaction.transactionID ==
            transactionID)
        {
            if (transaction.returned)
            {
                printWarning(
                    "Book already returned.");

                fclose(fp);
                pauseScreen();
                return;
            }

            transaction.returnDate =
                time(NULL);

            transaction.fine =
                calculateFine(
                    transaction.dueDate);

            transaction.returned = 1;

            fseek(fp,
                  -(long)sizeof(Transaction),
                  SEEK_CUR);

            fwrite(&transaction,
                   sizeof(Transaction),
                   1,
                   fp);

            fclose(fp);

            book =
                findBookByID(
                    transaction.bookID);

            if (book)
            {
                book->availableCopies++;

                if (book->availableCopies ==
                    book->totalCopies)
                {
                    book->flags &=
                        ~BOOK_ISSUED;
                }

                saveBook(*book);
            }

            printSuccess(
                "Book returned.");

            printf(
                "Late Fee: %.2lf Taka\n",
                transaction.fine);

            pauseScreen();

            return;
        }
    }

    fclose(fp);

    printError(
        "Transaction not found.");

    pauseScreen();
}

/* -------------------------------- */
/* Student History */
/* -------------------------------- */

void viewBorrowHistory(int userID)
{
    FILE *fp;

    Transaction transaction;

    char issueDate[30];
    char dueDate[30];

    clearScreen();

    printHeader(
        "                BORROW HISTORY");

    fp = fopen(
        TRANSACTIONS_FILE,
        "rb");

    if (!fp)
    {
        printError(
            "                   Transaction file missing.");

        pauseScreen();

        return;
    }

    printf(
        "%-8s %-8s %-15s %-15s %-10s\n",
        "TID",
        "BOOK",
        "ISSUED",
        "DUE",
        "FINE");

    printf(
        "---------------------------------------------------------\n");

    while (fread(
        &transaction,
        sizeof(Transaction),
        1,
        fp))
    {
        if (transaction.borrowerID == userID)
        {
            formatDate(
                transaction.issueDate,
                issueDate);

            formatDate(
                transaction.dueDate,
                dueDate);

            printf(
                "%-8d %-8d %-15s %-15s %-10.2lf\n",
                transaction.transactionID,
                transaction.bookID,
                issueDate,
                dueDate,
                transaction.fine);
        }
    }

    fclose(fp);

    pauseScreen();
}

/* -------------------------------- */
/* Current Borrowed Books */
/* -------------------------------- */

void viewCurrentBorrowedBooks(
    int userID)
{
    FILE *fp;

    Transaction transaction;

    char dueDate[30];

    clearScreen();

    printHeader(
        "               CURRENT BORROWED BOOKS");

    fp = fopen(
        TRANSACTIONS_FILE,
        "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    printf(
        "%-8s %-8s %-15s %-10s\n",
        "TID",
        "BOOK",
        "DUE DATE",
        "FINE");

    printf(
        "-------------------------------------------------\n");

    while (fread(
        &transaction,
        sizeof(Transaction),
        1,
        fp))
    {
        if (transaction.borrowerID ==
                userID &&
            transaction.returned == 0)
        {
            formatDate(
                transaction.dueDate,
                dueDate);

            printf(
                "%-8d %-8d %-15s %-10.2lf\n",
                transaction.transactionID,
                transaction.bookID,
                dueDate,
                calculateFine(
                    transaction.dueDate));
        }
    }

    fclose(fp);

    pauseScreen();
}

/* -------------------------------- */
/* Lookup Helpers */
/* -------------------------------- */

Transaction *
findTransactionByID(
    int transactionID)
{
    static Transaction transaction;

    FILE *fp;

    fp = fopen(
        TRANSACTIONS_FILE,
        "rb");

    if (!fp)
        return NULL;

    while (fread(
        &transaction,
        sizeof(Transaction),
        1,
        fp))
    {
        if (transaction.transactionID ==
            transactionID)
        {
            fclose(fp);
            return &transaction;
        }
    }

    fclose(fp);

    return NULL;
}

void viewIssueHistory()
{
    FILE *fp;

    Transaction transaction;

    clearScreen();

    printHeader("                     ISSUE HISTORY");

    fp = fopen(
        TRANSACTIONS_FILE,
        "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    printf("%-8s %-8s %-8s %-10s\n",
           "TID",
           "BOOK",
           "USER",
           "STATUS");

    printf("----------------------------------\n");

    while (fread(
        &transaction,
        sizeof(Transaction),
        1,
        fp))
    {
        printf("%-8d %-8d %-8d %-10s\n",
               transaction.transactionID,
               transaction.bookID,
               transaction.borrowerID,
               transaction.returned
                   ? "Returned"
                   : "Issued");
    }

    fclose(fp);

    pauseScreen();
}

Transaction *
findActiveTransactionByBookID(
    int bookID)
{
    static Transaction transaction;

    FILE *fp;

    fp = fopen(
        TRANSACTIONS_FILE,
        "rb");

    if (!fp)
        return NULL;

    while (fread(
        &transaction,
        sizeof(Transaction),
        1,
        fp))
    {
        if (transaction.bookID ==
                bookID &&
            transaction.returned == 0)
        {
            fclose(fp);
            return &transaction;
        }
    }

    fclose(fp);

    return NULL;
}