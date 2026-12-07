#include "common.hpp"

using namespace std;

namespace engine {

void Registry::add(const Book &book) {
    books_[book.id] = book;
}

bool Registry::contains(i64 book_id) const {
    return books_.find(book_id) != books_.end();
}

const Book *Registry::get(i64 book_id) const {
    auto found = books_.find(book_id);
    if (found == books_.end()) {
        return nullptr;
    }
    return &found->second;
}

void Registry::replace(const Book &book) {
    books_[book.id] = book;
}

bool Registry::remove(i64 book_id) {
    return books_.erase(book_id) > 0;
}

vector<Book> Registry::all_books() const {
    vector<Book> result;
    result.reserve(books_.size());
    for (const auto &entry : books_) {
        result.push_back(entry.second);
    }
    return result;
}

size_t Registry::size() const {
    return books_.size();
}

vector<Book> Registry::snapshot() const {
    return all_books();
}

void Registry::restore(const vector<Book> &snapshot) {
    books_.clear();
    for (const Book &book : snapshot) {
        books_[book.id] = book;
    }
}
}  // namespace engine
