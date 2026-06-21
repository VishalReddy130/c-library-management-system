# Library Management System (C)

A console-based library management system using struct-based records, with binary file persistence so data survives between runs.

## Requirements

- GCC or any C99-compatible compiler

## Build & Run

```bash
gcc -Wall -o library_system main.c library.c
./library_system
```

## Features

- **Add book** — title, author, year (auto-assigned ID)
- **View all books** — formatted table with availability status
- **Search by title** — case-insensitive substring match
- **Issue / Return book** — by ID, with validation
- **Delete book** — by ID
- Data persists to `library.dat` between sessions

## Example

```
=== Library Management System ===
1) Add book
2) View all books
3) Search by title
4) Issue book
5) Return book
6) Delete book
7) Exit
Choose an option: 1
Title: Clean Code
Author: Robert Martin
Year: 2008
Book added with ID 1.
```

## Project structure

```
library.h    - Book/Library structs and function declarations
library.c    - Core logic: add/delete/issue/return/search, file I/O
main.c       - Console menu loop
```

## Design notes

- Records are stored in a fixed-size in-memory array (`MAX_BOOKS = 100`) and written to `library.dat` as raw binary structs on every change.
- IDs are auto-incremented based on the highest existing ID, so they stay unique even after deletions.
