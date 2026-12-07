#include "app.hpp"

Action::Action() : bookId(0), wasRead(false), hasBook(false) {}

Book makeBook(int id, int year, int score, const std::string &title,
              const std::string &author, const std::string &summary) {
    Book book;
    book.id = id;
    book.year = year;
    book.score = score;
    book.title = title;
    book.author = author;
    book.summary = summary;
    return book;
}

int findIndex(const Store &state, int bookId) {
    for (int i = 0; i < static_cast<int>(state.books.size()); ++i) {
        if (state.books[static_cast<std::size_t>(i)].id == bookId) {
            return i;
        }
    }
    return -1;
}

Book *findBook(Store &state, int bookId) {
    int index = findIndex(state, bookId);
    if (index < 0) {
        return NULL;
    }
    return &state.books[static_cast<std::size_t>(index)];
}

bool addBook(Store &state, const Book &book) {
    if (state.books.size() >= 512) {
        return false;
    }
    state.books.push_back(book);
    return true;
}

Book removeIndex(Store &state, int index) {
    Book book = state.books[static_cast<std::size_t>(index)];
    state.books.erase(state.books.begin() + index);
    return book;
}

bool isReading(const Store &state, int bookId) {
    for (std::size_t i = 0; i < state.reading.size(); ++i) {
        if (state.reading[i] == bookId) {
            return true;
        }
    }
    return false;
}

bool addReading(Store &state, int bookId) {
    if (isReading(state, bookId)) {
        return false;
    }
    state.reading.push_back(bookId);
    return true;
}

bool removeReading(Store &state, int bookId) {
    for (std::size_t i = 0; i < state.reading.size(); ++i) {
        if (state.reading[i] == bookId) {
            state.reading.erase(state.reading.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}
