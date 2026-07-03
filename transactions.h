#ifndef TRANSACTIONS_H
#define TRANSACTIONS_H

#include "books.h"
#include "users.h"

#define TRANSACTIONS_FILE "data/transactions.dat"

#define BORROW_DAYS 14
#define DAILY_FINE 5.0

typedef struct
{
    int transactionID;

    int bookID;

    int borrowerID;

    time_t issueDate;

    time_t dueDate;

    time_t returnDate;

    double fine;

    int returned;

} Transaction;

/* Initialization */

void initializeTransactions();

/* ID Generation */

int generateTransactionID();

/* Book Circulation */

void issueBook();

void returnBook();

/* Fine Calculation */

double calculateFine(time_t dueDate);

/* Student Functions */

void viewBorrowHistory(int userID);

void viewCurrentBorrowedBooks(int userID);

/* Lookup Helpers */

Transaction *findTransactionByID(int transactionID);

Transaction *findActiveTransactionByBookID(int bookID);

void viewIssueHistory();

#endif
