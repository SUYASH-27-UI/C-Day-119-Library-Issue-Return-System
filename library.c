#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 50

struct Book {
    int id;
    char title[100];
    char author[50];
    int issued;
    char borrower[50];
};

struct Book books[MAX_BOOKS];
int bookCount = 0;

void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("\nLibrary storage is full!\n");
        return;
    }

    struct Book book;

    printf("\nEnter book ID: ");
    scanf("%d", &book.id);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == book.id) {
            printf("Book ID already exists!\n");
            return;
        }
    }

    printf("Enter book title: ");
    scanf(" %99[^\n]", book.title);

    printf("Enter author name: ");
    scanf(" %49[^\n]", book.author);

    book.issued = 0;
    strcpy(book.borrower, "None");

    books[bookCount] = book;
    bookCount++;

    printf("\nBook added successfully!\n");
}

void displayBooks() {
    if (bookCount == 0) {
        printf("\nNo books available in library.\n");
        return;
    }

    printf("\n===== LIBRARY BOOKS =====\n");

    for (int i = 0; i < bookCount; i++) {
        printf("\nBook ID: %d\n", books[i].id);
        printf("Title: %s\n", books[i].title);
        printf("Author: %s\n", books[i].author);
        printf("Status: %s\n",
               books[i].issued ? "Issued" : "Available");

        if (books[i].issued) {
            printf("Borrower: %s\n", books[i].borrower);
        }
    }
}

void issueBook() {
    int id;

    printf("\nEnter book ID to issue: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {

            if (books[i].issued) {
                printf("Book is already issued!\n");
                return;
            }

            printf("Enter borrower name: ");
            scanf(" %49[^\n]", books[i].borrower);

            books[i].issued = 1;

            printf("\nBook issued successfully!\n");
            return;
        }
    }

    printf("Book not found!\n");
}

void returnBook() {
    int id;

    printf("\nEnter book ID to return: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {

            if (!books[i].issued) {
                printf("This book is not currently issued!\n");
                return;
            }

            books[i].issued = 0;
            strcpy(books[i].borrower, "None");

            printf("\nBook returned successfully!\n");
            return;
        }
    }

    printf("Book not found!\n");
}

void searchBook() {
    int id;

    printf("\nEnter book ID: ");
    scanf("%d", &id);

    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id) {
            printf("\nBook Found!\n");
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Status: %s\n",
                   books[i].issued ? "Issued" : "Available");
            return;
        }
    }

    printf("Book not found!\n");
}

int main() {
    int choice;

    do {
        printf("\n===== LIBRARY MANAGEMENT =====\n");
        printf("1. Add Book\n");
        printf("2. Display Books\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Search Book\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                issueBook();
                break;

            case 4:
                returnBook();
                break;

            case 5:
                searchBook();
                break;

            case 6:
                printf("\nLibrary system closed.\n");
                break;

            default:
                printf("\nInvalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}
