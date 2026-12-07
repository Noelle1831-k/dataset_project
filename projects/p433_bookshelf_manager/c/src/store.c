#include "app.h"

void store_init(Store *store) {
    store->book_count = 0;
    store->shelf_count = 0;
    for (int index = 0; index < MAX_BOOKS; index += 1) {
        store->books[index].active = 0;
    }
    for (int index = 0; index < MAX_SHELVES; index += 1) {
        store->shelves[index].active = 0;
    }
}

Shelf *find_shelf(Store *store, const char *name) {
    for (int index = 0; index < store->shelf_count; index += 1) {
        Shelf *shelf = &store->shelves[index];
        if (shelf->active && strcmp(shelf->name, name) == 0) {
            return shelf;
        }
    }
    return NULL;
}

Book *find_book(Store *store, const char *book_id) {
    for (int index = 0; index < store->book_count; index += 1) {
        Book *book = &store->books[index];
        if (book->active && strcmp(book->id, book_id) == 0) {
            return book;
        }
    }
    return NULL;
}

int shelf_book_count(Store *store, const char *name) {
    int total = 0;
    for (int index = 0; index < store->book_count; index += 1) {
        Book *book = &store->books[index];
        if (book->active && strcmp(book->shelf, name) == 0) {
            total += 1;
        }
    }
    return total;
}

int active_book_count(Store *store) {
    int total = 0;
    for (int index = 0; index < store->book_count; index += 1) {
        if (store->books[index].active) {
            total += 1;
        }
    }
    return total;
}
