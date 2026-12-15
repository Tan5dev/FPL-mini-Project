
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book {
    int id;
    char title[100];
    char author[100];
    int isIssued;
    char issuedTo[100];
};

struct Book books[MAX_BOOKS];
int bookCount = 0;

// Find book using ID
int findBookById(int id) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id)
            return i;
    }
    return -1;
}

// Add a new book
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("\nLibrary is full!\n");
        return;
    }

    books[bookCount].id = bookCount + 1;

    printf("\nEnter book title: ");
    scanf(" %99[^\n]", books[bookCount].title);

    printf("Enter author name: ");
    scanf(" %99[^\n]", books[bookCount].author);

    books[bookCount].isIssued = 0;
    strcpy(books[bookCount].issuedTo, "None");

    printf("\nBook added successfully!");
    printf("\nBook ID: %d\n", books[bookCount].id);

    bookCount++;
}

// Display all books
void displayBooks() {
    printf("\n========== ALL BOOKS ==========\n");

    if (bookCount == 0) {
        printf("No books available.\n");
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        printf("\nBook ID: %d", books[i].id);
        printf("\nTitle: %s", books[i].title);
        printf("\nAuthor: %s", books[i].author);

        if (books[i].isIssued)
            printf("\nStatus: Issued\n");
        else
            printf("\nStatus: Available\n");
    }
}

// Search book using strcmp
void searchBook() {
    char searchTitle[100];
    int found = 0;

    printf("\nEnter book title to search: ");
    scanf(" %99[^\n]", searchTitle);

    for (int i = 0; i < bookCount; i++) {
        if (strcmp(books[i].title, searchTitle) == 0) {
            printf("\nBook Found!");
            printf("\nBook ID: %d", books[i].id);
            printf("\nTitle: %s", books[i].title);
            printf("\nAuthor: %s", books[i].author);
            printf("\nStatus: %s\n",
                   books[i].isIssued ? "Issued" : "Available");
            found = 1;
        }
    }

    if (!found)
        printf("\nBook not found!\n");
}

// Issue a book
void issueBook() {
    int id;
    char student[100];

    printf("\nEnter Book ID to issue: ");
    scanf("%d", &id);

    int index = findBookById(id);

    if (index == -1) {
        printf("\nInvalid Book ID!\n");
        return;
    }

    if (books[index].isIssued) {
        printf("\nBook is already issued!\n");
        return;
    }

    printf("Enter student name: ");
    scanf(" %99[^\n]", student);

    books[index].isIssued = 1;
    strcpy(books[index].issuedTo, student);

    printf("\nBook issued successfully to %s!\n", student);
}

// Return a book
void returnBook() {
    int id;

    printf("\nEnter Book ID to return: ");
    scanf("%d", &id);

    int index = findBookById(id);

    if (index == -1) {
        printf("\nInvalid Book ID!\n");
        return;
    }

    if (!books[index].isIssued) {
        printf("\nThis book is not issued!\n");
        return;
    }

    books[index].isIssued = 0;
    strcpy(books[index].issuedTo, "None");

    printf("\nBook returned successfully!\n");
}

// Display issued books
void displayIssuedBooks() {
    int found = 0;

    printf("\n========== ISSUED BOOKS ==========\n");

    for (int i = 0; i < bookCount; i++) {
        if (books[i].isIssued) {
            printf("\nBook ID: %d", books[i].id);
            printf("\nTitle: %s", books[i].title);
            printf("\nIssued To: %s\n", books[i].issuedTo);
            found = 1;
        }
    }

    if (!found)
        printf("No books are currently issued.\n");
}

// Main function
int main() {
    int choice;

    do {
        printf("\n\n================================");
        printf("\n     LIBRARY BOOK ISSUE SYSTEM");
        printf("\n================================");
        printf("\n1. Add Book");
        printf("\n2. Display All Books");
        printf("\n3. Search Book");
        printf("\n4. Issue Book");
        printf("\n5. Return Book");
        printf("\n6. Display Issued Books");
        printf("\n7. Exit");
        printf("\n================================");

        printf("\nEnter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("\nInvalid input! Please restart.\n");
            return 1;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                displayBooks();
                break;

            case 3:
                searchBook();
                break;

            case 4:
                issueBook();
                break;

            case 5:
                returnBook();
                break;

            case 6:
                displayIssuedBooks();
                break;

            case 7:
                printf("\nThank you for using Library System!\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 7);

    return 0;
}
