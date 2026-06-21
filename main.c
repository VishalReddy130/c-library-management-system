#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "library.h"

static void print_menu(void) {
    printf("\n=== Library Management System ===\n");
    printf("1) Add book\n");
    printf("2) View all books\n");
    printf("3) Search by title\n");
    printf("4) Issue book\n");
    printf("5) Return book\n");
    printf("6) Delete book\n");
    printf("7) Exit\n");
    printf("Choose an option: ");
}

static void read_line(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    } else {
        buffer[0] = '\0';
    }
}

int main(void) {
    Library lib;
    library_load(&lib);

    char input[16];
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    char query[TITLE_LEN];

    int running = 1;
    while (running) {
        print_menu();
        read_line(input, sizeof(input));
        int choice = atoi(input);

        switch (choice) {
            case 1: {
                printf("Title: ");
                read_line(title, sizeof(title));
                printf("Author: ");
                read_line(author, sizeof(author));
                printf("Year: ");
                read_line(input, sizeof(input));
                int year = atoi(input);

                int id = library_add_book(&lib, title, author, year);
                if (id == -1) {
                    printf("Library is full (max %d books).\n", MAX_BOOKS);
                } else {
                    printf("Book added with ID %d.\n", id);
                    library_save(&lib);
                }
                break;
            }
            case 2:
                library_print_all(&lib);
                break;
            case 3:
                printf("Search query: ");
                read_line(query, sizeof(query));
                library_search_by_title(&lib, query);
                break;
            case 4: {
                printf("Book ID to issue: ");
                read_line(input, sizeof(input));
                int id = atoi(input);
                int result = library_issue_book(&lib, id);
                if (result == -1) printf("No book found with ID %d.\n", id);
                else if (result == 0) printf("Book is already issued.\n");
                else {
                    printf("Book issued successfully.\n");
                    library_save(&lib);
                }
                break;
            }
            case 5: {
                printf("Book ID to return: ");
                read_line(input, sizeof(input));
                int id = atoi(input);
                int result = library_return_book(&lib, id);
                if (result == -1) printf("No book found with ID %d.\n", id);
                else if (result == 0) printf("Book wasn't issued.\n");
                else {
                    printf("Book returned successfully.\n");
                    library_save(&lib);
                }
                break;
            }
            case 6: {
                printf("Book ID to delete: ");
                read_line(input, sizeof(input));
                int id = atoi(input);
                if (library_delete_book(&lib, id)) {
                    printf("Book deleted.\n");
                    library_save(&lib);
                } else {
                    printf("No book found with ID %d.\n", id);
                }
                break;
            }
            case 7:
                printf("Goodbye!\n");
                running = 0;
                break;
            default:
                printf("Invalid option. Please choose 1-7.\n");
        }
    }

    return 0;
}
