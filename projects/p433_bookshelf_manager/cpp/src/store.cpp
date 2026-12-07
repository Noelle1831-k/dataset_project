#include "app.hpp"

Store Store::clone() const {
    Store saved;
    for (const Shelf &shelf : shelves) {
        saved.shelves.push_back(shelf);
    }
    for (const Book &book : books) {
        saved.books.push_back(book);
    }
    return saved;
}

void Store::restore(const Store &snapshot) {
    shelves = snapshot.shelves;
    books = snapshot.books;
}

int Store::active_book_count() const {
    int total = 0;
    for (const Book &book : books) {
        if (book.active) {
            total += 1;
        }
    }
    return total;
}

int Store::shelf_count(const std::string &name) const {
    int total = 0;
    for (const Book &book : books) {
        if (book.active && book.shelf == name) {
            total += 1;
        }
    }
    return total;
}

Shelf *Store::find_shelf(const std::string &name) {
    for (Shelf &shelf : shelves) {
        if (shelf.active && shelf.name == name) {
            return &shelf;
        }
    }
    return nullptr;
}

Book *Store::find_book(const std::string &book_id) {
    for (Book &book : books) {
        if (book.active && book.book_id == book_id) {
            return &book;
        }
    }
    return nullptr;
}
