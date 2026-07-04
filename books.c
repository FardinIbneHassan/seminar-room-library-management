#include "books.h"

/* -------------------------------- */
/* Initialization */
/* -------------------------------- */

void initializeBooks()
{
    FILE *fp;

    fp = fopen(BOOKS_FILE, "ab");

    if (fp)
        fclose(fp);
}

/* -------------------------------- */
/* ID Generator */
/* -------------------------------- */

int generateBookID()
{
    FILE *fp;

    Book book;

    int maxID = 1000;

    fp = fopen(BOOKS_FILE, "rb");

    if (!fp)
        return 1001;

    while (fread(&book, sizeof(Book), 1, fp))
    {
        if (book.bookID > maxID)
            maxID = book.bookID;
    }

    fclose(fp);

    return maxID + 1;
}

/* -------------------------------- */
/* Add Book */
/* -------------------------------- */

void addBook()
{
    Book book;

    FILE *fp;

    clearScreen();

    printHeader("                        ADD NEW BOOK");

    book.bookID = generateBookID();

    printf("Title: ");
    getString(book.title, sizeof(book.title));

    printf("Author: ");
    getString(book.author, sizeof(book.author));

    printf("Edition: ");
    getString(book.edition, sizeof(book.edition));

    printf("Publisher: ");
    getString(book.publisher, sizeof(book.publisher));

    printf("Category: ");
    getString(book.category, sizeof(book.category));

    printf("Total Copies: ");
    book.totalCopies = getInteger();

    book.availableCopies = book.totalCopies;

    book.flags = 0;

    fp = fopen(BOOKS_FILE, "ab");

    if (!fp)
    {
        printError("Failed to open books file.");
        pauseScreen();
        return;
    }

    fwrite(&book, sizeof(Book), 1, fp);

    fclose(fp);

    printSuccess("Book added successfully.");

    printf("Generated Book ID: %d\n", book.bookID);

    pauseScreen();
}

/* -------------------------------- */
/* Remove Book */
/* -------------------------------- */

void removeBook()
{
    FILE *fp;
    FILE *temp;

    Book book;

    int id;
    int found = 0;

    clearScreen();

    printHeader("                        REMOVE BOOK");

    printf("Book ID: ");
    id = getInteger();

    fp = fopen(BOOKS_FILE, "rb");
    temp = fopen("temp.dat", "wb");

    if (!fp || !temp)
    {
        printError("File error.");
        pauseScreen();
        return;
    }

    while (fread(&book, sizeof(Book), 1, fp))
    {
        if (book.bookID == id)
        {
            found = 1;
            continue;
        }

        fwrite(&book, sizeof(Book), 1, temp);
    }

    fclose(fp);
    fclose(temp);

    remove(BOOKS_FILE);
    rename("temp.dat", BOOKS_FILE);

    if (found)
        printSuccess("Book removed.");
    else
        printError("Book not found.");

    pauseScreen();
}

/* -------------------------------- */
/* Update Book */
/* -------------------------------- */

void updateBook()
{
    int id;

    Book *book;

    clearScreen();

    printHeader("                     UPDATE BOOK");

    printf("Book ID: ");

    id = getInteger();

    book = findBookByID(id);

    if (!book)
    {
        printError("Book not found.");
        pauseScreen();
        return;
    }

    printf("New Title: ");
    getString(book->title, sizeof(book->title));

    printf("New Author: ");
    getString(book->author, sizeof(book->author));

    printf("New Edition: ");
    getString(book->edition, sizeof(book->edition));

    printf("New Publisher: ");
    getString(book->publisher, sizeof(book->publisher));

    printf("New Category: ");
    getString(book->category, sizeof(book->category));

    saveBook(*book);

    printSuccess("Book updated.");

    pauseScreen();
}

/* -------------------------------- */
/* Search Menu */
/* -------------------------------- */

void searchBooksMenu()
{
    int choice;

    while (1)
    {
        clearScreen();

        printHeader("                    SEARCH BOOKS");

        printf("1. By ID\n");
        printf("2. By Title\n");
        printf("3. By Author\n");
        printf("4. By Publisher\n");
        printf("5. By Category\n");
        printf("0. Back\n");

        printf("\nChoice: ");

        choice = getInteger();

        switch (choice)
        {
        case 1:
            searchByID();
            break;

        case 2:
            searchByTitle();
            break;

        case 3:
            searchByAuthor();
            break;

        case 4:
            searchByPublisher();
            break;

        case 5:
            searchByCategory();
            break;

        case 0:
            return;
        }
    }
}

/* -------------------------------- */
/* Search By ID */
/* -------------------------------- */

void searchByID()
{
    int id;

    Book *book;

    clearScreen();

    printf("Book ID: ");

    id = getInteger();

    book = findBookByID(id);

    if (!book)
    {
        printError("Book not found.");
    }
    else
    {
        displayBook(*book);
    }

    pauseScreen();
}

/* -------------------------------- */
/* Generic Search Helper */
/* -------------------------------- */

static void searchField(int mode)
{
    FILE *fp;

    Book book;

    char keyword[100];

    printf("Keyword: ");

    getString(keyword, sizeof(keyword));

    fp = fopen(BOOKS_FILE, "rb");

    if (!fp)
        return;

    while (fread(&book, sizeof(Book), 1, fp))
    {
        char *field = NULL;

        switch (mode)
        {
        case 1:
            field = book.title;
            break;

        case 2:
            field = book.author;
            break;

        case 3:
            field = book.publisher;
            break;

        case 4:
            field = book.category;
            break;
        }

        if (strstr(field, keyword))
            displayBookRow(book);
    }

    fclose(fp);

    pauseScreen();
}

void searchByTitle()
{
    clearScreen();
    printHeader("                   SEARCH BY TITLE");
    searchField(1);
}

void searchByAuthor()
{
    clearScreen();
    printHeader("                   SEARCH BY AUTHOR");
    searchField(2);
}

void searchByPublisher()
{
    clearScreen();
    printHeader("                SEARCH BY PUBLISHER");
    searchField(3);
}

void searchByCategory()
{
    clearScreen();
    printHeader("                    SEARCH BY CATEGORY");
    searchField(4);
}

/* -------------------------------- */
/* Listing */
/* -------------------------------- */

void listAvailableBooks()
{
    FILE *fp;

    Book book;

    clearScreen();

    printHeader("                      AVAILABLE BOOKS");

    printf("%-6.6s %-45.45s %-40.40s %-9.9s\n", "ID", "TITLE", "AUTHOR", "AVAILABLE");
    printf("------------------------------------------------------------------------------------------------------\n");

    fp = fopen(BOOKS_FILE, "rb");

    if (!fp)
    {
        pauseScreen();
        return;
    }

    while (fread(&book, sizeof(Book), 1, fp))
    {
        if (book.availableCopies > 0)
            displayBookRow(book);
    }

    fclose(fp);

    pauseScreen();
}

void displayBook(Book book)
{
    printf("\n");

    printf("Book ID          : %d\n", book.bookID);
    printf("Title            : %s\n", book.title);
    printf("Author           : %s\n", book.author);
    printf("Edition          : %s\n", book.edition);
    printf("Publisher        : %s\n", book.publisher);
    printf("Category         : %s\n", book.category);
    printf("Total Copies     : %d\n", book.totalCopies);
    printf("Available Copies : %d\n", book.availableCopies);
}

void displayBookRow(Book book)
{
    printf("%-6d %-45.45s %-40.40s %-9d\n",
           book.bookID,
           book.title,
           book.author,
           book.availableCopies);
}

/* -------------------------------- */
/* Utilities */
/* -------------------------------- */

Book *findBookByID(int bookID)
{
    static Book book;

    FILE *fp;

    fp = fopen(BOOKS_FILE, "rb");

    if (!fp)
        return NULL;

    while (fread(&book, sizeof(Book), 1, fp))
    {
        if (book.bookID == bookID)
        {
            fclose(fp);
            return &book;
        }
    }

    fclose(fp);

    return NULL;
}

int saveBook(Book updatedBook)
{
    FILE *fp;

    Book book;

    fp = fopen(BOOKS_FILE, "rb+");

    if (!fp)
        return 0;

    while (fread(&book, sizeof(Book), 1, fp))
    {
        if (book.bookID == updatedBook.bookID)
        {
            fseek(fp, -(long)sizeof(Book), SEEK_CUR);

            fwrite(&updatedBook,
                   sizeof(Book),
                   1,
                   fp);

            fclose(fp);

            return 1;
        }
    }

    fclose(fp);

    return 0;
}

/* -------------------------------- */
/* CSV Export */
/* -------------------------------- */

void exportBooksCSV()
{
    FILE *fp;
    FILE *csv;

    Book book;

    fp = fopen(BOOKS_FILE, "rb");

    if (!fp)
    {
        printError("Books file missing.");
        pauseScreen();
        return;
    }

    csv = fopen("books_report.csv", "w");

    fprintf(csv,
            "BookID,Title,Author,Edition,Publisher,Category,TotalCopies,AvailableCopies\n");

    while (fread(&book, sizeof(Book), 1, fp))
    {
        fprintf(csv,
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

    fclose(fp);
    fclose(csv);

    printSuccess("books_report.csv exported successfully.");

    pauseScreen();
}
