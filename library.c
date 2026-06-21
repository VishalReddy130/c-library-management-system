#define _GNU_SOURCE
#include <stdio.h>
#include <string.h>
#include <strings.h>
#include "library.h"

void library_init(Library *lib) {
    lib->count = 0;
}

void library_load(Library *lib) {
    FILE *fp = fopen(DATA_FILE, "rb");
    if (fp == NULL) {
        library_init(lib);
        return;
    }
    fread(&lib->count, sizeof(int), 1, fp);
    if (lib->count < 0 || lib->count > MAX_BOOKS) {
        lib->count = 0;
    } else {
        fread(lib->books, sizeof(Book), lib->count, fp);
    }
    fclose(fp);
}

void library_save(const Library *lib) {
    FILE *fp = fopen(DATA_FILE, "wb");
    if (fp == NULL) {
        printf("Warning: could not save library data to disk.\n");
        return;
    }
    fwrite(&lib->count, sizeof(int), 1, fp);
    fwrite(lib->books, sizeof(Book), lib->count, fp);
    fclose(fp);
}

static int next_id(const Library *lib) {
    int max_id = 0;
    for (int i = 0; i < lib->count; i++) {
        if (lib->books[i].id > max_id) {
            max_id = lib->books[i].id;
        }
    }
    return max_id + 1;
}

int library_add_book(Library *lib, const char *title, const char *author, int year) {
    if (lib->count >= MAX_BOOKS) {
        return -1; /* library full */
    }
    Book *b = &lib->books[lib->count];
    b->id = next_id(lib);
    strncpy(b->title, title, TITLE_LEN - 1);
    b->title[TITLE_LEN - 1] = '\0';
    strncpy(b->author, author, AUTHOR_LEN - 1);
    b->author[AUTHOR_LEN - 1] = '\0';
    b->year = year;
    b->is_issued = 0;
    lib->count++;
    return b->id;
}

Book *library_find_by_id(Library *lib, int id) {
    for (int i = 0; i < lib->count; i++) {
        if (lib->books[i].id == id) {
            return &lib->books[i];
        }
    }
    return NULL;
}

int library_delete_book(Library *lib, int id) {
    for (int i = 0; i < lib->count; i++) {
        if (lib->books[i].id == id) {
            for (int j = i; j < lib->count - 1; j++) {
                lib->books[j] = lib->books[j + 1];
            }
            lib->count--;
            return 1;
        }
    }
    return 0;
}

int library_issue_book(Library *lib, int id) {
    Book *b = library_find_by_id(lib, id);
    if (b == NULL) return -1;      /* not found */
    if (b->is_issued) return 0;    /* already issued */
    b->is_issued = 1;
    return 1;
}

int library_return_book(Library *lib, int id) {
    Book *b = library_find_by_id(lib, id);
    if (b == NULL) return -1;      /* not found */
    if (!b->is_issued) return 0;   /* wasn't issued */
    b->is_issued = 0;
    return 1;
}

void library_print_all(const Library *lib) {
    if (lib->count == 0) {
        printf("No books in the library yet.\n");
        return;
    }
    printf("\n%-4s %-30s %-20s %-6s %-10s\n", "ID", "Title", "Author", "Year", "Status");
    printf("--------------------------------------------------------------------\n");
    for (int i = 0; i < lib->count; i++) {
        const Book *b = &lib->books[i];
        printf("%-4d %-30s %-20s %-6d %-10s\n",
               b->id, b->title, b->author, b->year,
               b->is_issued ? "Issued" : "Available");
    }
}

void library_search_by_title(const Library *lib, const char *query) {
    int found = 0;
    printf("\nSearch results for \"%s\":\n", query);
    for (int i = 0; i < lib->count; i++) {
        if (strcasestr(lib->books[i].title, query) != NULL) {
            const Book *b = &lib->books[i];
            printf("  [%d] %s by %s (%d) - %s\n",
                   b->id, b->title, b->author, b->year,
                   b->is_issued ? "Issued" : "Available");
            found = 1;
        }
    }
    if (!found) {
        printf("  No matching books found.\n");
    }
}
