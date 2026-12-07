#include "app.hpp"

std::vector<Book *> collect(Store &store, const std::string &scope,
                            int min_rating, int max_pages) {
    std::vector<Book *> selected;
    for (Book &book : store.books) {
        if (!book.active) {
            continue;
        }
        if (scope != "*" && book.shelf != scope) {
            continue;
        }
        if (book.rating < min_rating || book.pages > max_pages) {
            continue;
        }
        selected.push_back(&book);
    }
    sort_books(selected);
    return selected;
}

std::vector<std::string> render(const std::vector<Book *> &books) {
    std::vector<std::string> lines;
    lines.push_back("RESULT " + std::to_string(books.size()));
    for (Book *book : books) {
        std::string line = "BOOK " + book->book_id + " " + book->shelf + " ";
        line += std::to_string(book->rating) + " " + std::to_string(book->pages);
        line += " " + book->title;
        lines.push_back(line);
    }
    return lines;
}
