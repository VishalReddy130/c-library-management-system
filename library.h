#ifndef LIBRARY_H
#define LIBRARY_H

#define MAX_BOOKS 100
#define TITLE_LEN 100
#define AUTHOR_LEN 100
#define DATA_FILE "library.dat"

typedef struct {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int year;
    int is_issued; /* 0 = available, 1 = issued */
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void library_init(Library *lib);
void library_load(Library *lib);
void library_save(const Library *lib);

int library_add_book(Library *lib, const char *title, const char *author, int year);
int library_delete_book(Library *lib, int id);
int library_issue_book(Library *lib, int id);
int library_return_book(Library *lib, int id);

void library_print_all(const Library *lib);
void library_search_by_title(const Library *lib, const char *query);
Book *library_find_by_id(Library *lib, int id);

#endif
