#include "app.hpp"

#include <algorithm>

static bool book_before(const Book *left, const Book *right) {
    if (left->rating != right->rating) {
        return left->rating > right->rating;
    }
    if (left->title != right->title) {
        return left->title < right->title;
    }
    return left->book_id < right->book_id;
}

void sort_books(std::vector<Book *> &books) {
    std::sort(books.begin(), books.end(), book_before);
}

Book *top_book(const std::vector<Book *> &books) {
    if (books.empty()) {
        return nullptr;
    }
    std::vector<Book *> ordered = books;
    sort_books(ordered);
    return ordered.front();
}

std::vector<int> sorted_ratings(const std::vector<Book *> &books) {
    std::vector<int> values;
    for (Book *book : books) {
        values.push_back(book->rating);
    }
    std::sort(values.begin(), values.end());
    return values;
}
