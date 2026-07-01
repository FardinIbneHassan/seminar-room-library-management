#ifndef BOOKS_H
#define BOOKS_H

#include "utils.h"

#define BOOKS_FILE "data/books.dat"

/* Bit Flags */

#define BOOK_ISSUED 0x01
#define BOOK_REFERENCE 0x02
#define BOOK_DAMAGED 0x04

typedef struct
{
    int bookID;

    char title[100];

    char author[100];

    char edition[30];

    char publisher[100];

    char category[50];

    int totalCopies;

    int availableCopies;

    unsigned char flags;

} Book;

/* Initialization */

void initializeBooks();

/* CRUD */

int generateBookID();

void addBook();

void removeBook();

void updateBook();

/* Searching */

void searchBooksMenu();

void searchByID();

void searchByTitle();

void searchByAuthor();

void searchByPublisher();

void searchByCategory();

/* Listing */

void listAvailableBooks();

void displayBook(Book book);

void displayBookRow(Book book);

/* Utilities */

Book *findBookByID(int bookID);

int saveBook(Book updatedBook);

void exportBooksCSV();

#endif
