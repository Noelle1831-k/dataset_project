#include "app.h"

const char *create_shelf(Store *store, History *history, char **tokens, int count) {
    if (count != 3) {
        return "ARG";
    }
    const char *name = tokens[1];
    if (!valid_name(name)) {
        return "ARG";
    }
    int capacity = 0;
    if (!parse_uint(tokens[2], 1, 500, &capacity)) {
        return "NUM";
    }
    if (find_shelf(store, name) != NULL) {
        return "DUP";
    }
    if (store->shelf_count >= MAX_SHELVES) {
        return "LIMIT";
    }
    history_record(history, store);
    Shelf *shelf = &store->shelves[store->shelf_count];
    strcpy(shelf->name, name);
    shelf->capacity = capacity;
    shelf->active = 1;
    store->shelf_count += 1;
    return "OK";
}

const char *add_book(Store *store, History *history, char **tokens, int count) {
    if (count < 6) {
        return "ARG";
    }
    const char *book_id = tokens[1];
    const char *shelf_name = tokens[2];
    if (!valid_name(book_id) || !valid_name(shelf_name)) {
        return "ARG";
    }
    int rating = 0;
    if (!parse_uint(tokens[3], 0, 100, &rating)) {
        return "RATING";
    }
    int pages = 0;
    if (!parse_uint(tokens[4], 1, 10000, &pages)) {
        return "PAGES";
    }
    if (find_book(store, book_id) != NULL) {
        return "DUP";
    }
    Shelf *shelf = find_shelf(store, shelf_name);
    if (shelf == NULL) {
        return "SHELF";
    }
    char title[TITLE_LEN];
    if (!join_from(tokens, 5, count, title, TITLE_LEN)) {
        return "TITLE";
    }
    if (active_book_count(store) >= MAX_BOOKS) {
        return "LIMIT";
    }
    if (shelf_book_count(store, shelf_name) >= shelf->capacity) {
        return "CAPACITY";
    }
    history_record(history, store);
    Book *book = &store->books[store->book_count];
    strcpy(book->id, book_id);
    strcpy(book->shelf, shelf_name);
    book->rating = rating;
    book->pages = pages;
    strcpy(book->title, title);
    book->active = 1;
    store->book_count += 1;
    return "OK";
}

const char *update_book(Store *store, History *history, char **tokens, int count) {
    if (count != 5) {
        return "ARG";
    }
    const char *book_id = tokens[1];
    const char *shelf_name = tokens[2];
    if (!valid_name(book_id) || !valid_name(shelf_name)) {
        return "ARG";
    }
    int rating = 0;
    if (!parse_uint(tokens[3], 0, 100, &rating)) {
        return "RATING";
    }
    int pages = 0;
    if (!parse_uint(tokens[4], 1, 10000, &pages)) {
        return "PAGES";
    }
    Book *book = find_book(store, book_id);
    if (book == NULL) {
        return "ID";
    }
    Shelf *shelf = find_shelf(store, shelf_name);
    if (shelf == NULL) {
        return "SHELF";
    }
    if (strcmp(book->shelf, shelf_name) != 0 &&
        shelf_book_count(store, shelf_name) >= shelf->capacity) {
        return "CAPACITY";
    }
    history_record(history, store);
    strcpy(book->shelf, shelf_name);
    book->rating = rating;
    book->pages = pages;
    return "OK";
}

const char *remove_book(Store *store, History *history, char **tokens, int count) {
    if (count != 2) {
        return "ARG";
    }
    const char *book_id = tokens[1];
    if (!valid_name(book_id)) {
        return "ARG";
    }
    Book *book = find_book(store, book_id);
    if (book == NULL) {
        return "ID";
    }
    history_record(history, store);
    book->active = 0;
    return "OK";
}
