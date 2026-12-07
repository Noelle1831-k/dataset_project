#include "app.hpp"

std::string create_shelf(Store &store, History &history,
                         const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ARG";
    }
    const std::string &name = tokens[1];
    if (!valid_name(name)) {
        return "ARG";
    }
    bool ok = false;
    int capacity = parse_uint(tokens[2], 1, 500, ok);
    if (!ok) {
        return "NUM";
    }
    if (store.find_shelf(name) != nullptr) {
        return "DUP";
    }
    if (static_cast<int>(store.shelves.size()) >= MAX_SHELVES) {
        return "LIMIT";
    }
    history.record(store);
    Shelf shelf;
    shelf.name = name;
    shelf.capacity = capacity;
    shelf.active = true;
    store.shelves.push_back(shelf);
    return "OK";
}

std::string add_book(Store &store, History &history,
                     const std::vector<std::string> &tokens) {
    if (tokens.size() < 6) {
        return "ARG";
    }
    const std::string &book_id = tokens[1];
    const std::string &shelf_name = tokens[2];
    if (!valid_name(book_id) || !valid_name(shelf_name)) {
        return "ARG";
    }
    bool ok = false;
    int rating = parse_uint(tokens[3], 0, 100, ok);
    if (!ok) {
        return "RATING";
    }
    int pages = parse_uint(tokens[4], 1, 10000, ok);
    if (!ok) {
        return "PAGES";
    }
    if (store.find_book(book_id) != nullptr) {
        return "DUP";
    }
    Shelf *shelf = store.find_shelf(shelf_name);
    if (shelf == nullptr) {
        return "SHELF";
    }
    std::string title = join_from(tokens, 5);
    if (title.size() > 80) {
        return "TITLE";
    }
    if (store.active_book_count() >= MAX_BOOKS) {
        return "LIMIT";
    }
    if (store.shelf_count(shelf_name) >= shelf->capacity) {
        return "CAPACITY";
    }
    history.record(store);
    Book book;
    book.book_id = book_id;
    book.shelf = shelf_name;
    book.rating = rating;
    book.pages = pages;
    book.title = title;
    book.active = true;
    store.books.push_back(book);
    return "OK";
}

std::string update_book(Store &store, History &history,
                        const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return "ARG";
    }
    const std::string &book_id = tokens[1];
    const std::string &shelf_name = tokens[2];
    if (!valid_name(book_id) || !valid_name(shelf_name)) {
        return "ARG";
    }
    bool ok = false;
    int rating = parse_uint(tokens[3], 0, 100, ok);
    if (!ok) {
        return "RATING";
    }
    int pages = parse_uint(tokens[4], 1, 10000, ok);
    if (!ok) {
        return "PAGES";
    }
    Book *book = store.find_book(book_id);
    if (book == nullptr) {
        return "ID";
    }
    Shelf *shelf = store.find_shelf(shelf_name);
    if (shelf == nullptr) {
        return "SHELF";
    }
    if (book->shelf != shelf_name && store.shelf_count(shelf_name) >= shelf->capacity) {
        return "CAPACITY";
    }
    history.record(store);
    book->shelf = shelf_name;
    book->rating = rating;
    book->pages = pages;
    return "OK";
}

std::string remove_book(Store &store, History &history,
                        const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ARG";
    }
    const std::string &book_id = tokens[1];
    if (!valid_name(book_id)) {
        return "ARG";
    }
    Book *book = store.find_book(book_id);
    if (book == nullptr) {
        return "ID";
    }
    history.record(store);
    book->active = false;
    return "OK";
}
