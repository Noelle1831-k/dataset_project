#include "common.hpp"

namespace engine {

void Registry::retally(const std::string &genre, i64 delta) {
    auto spot = genres_.find(genre);
    if (spot == genres_.end()) {
        return;
    }
    spot->second += delta;
    if (spot->second <= 0) {
        genres_.erase(spot);
    }
}

void Registry::add(const Book &book) {
    if (books_.find(book.bid) != books_.end()) {
        throw EngineError(Status::Duplicate);
    }
    books_.insert(std::make_pair(book.bid, book));
    order_.push_back(book.bid);
    genres_[book.genre] += 1;
}

const Book *Registry::find(const std::string &bid) const {
    auto spot = books_.find(bid);
    return spot == books_.end() ? nullptr : &spot->second;
}

Book Registry::requireBook(const std::string &bid) const {
    const Book *found = find(bid);
    if (found == nullptr) {
        throw EngineError(Status::NotFound);
    }
    return *found;
}

void Registry::replace(const Book &book) {
    Book old = requireBook(book.bid);
    retally(old.genre, -1);
    books_[book.bid] = book;
    genres_[book.genre] += 1;
}

Book Registry::remove(const std::string &bid) {
    Book old = requireBook(bid);
    books_.erase(bid);
    for (std::size_t i = 0; i < order_.size(); i += 1) {
        if (order_[i] == bid) {
            order_.erase(order_.begin() + static_cast<std::ptrdiff_t>(i));
            break;
        }
    }
    retally(old.genre, -1);
    return old;
}

std::vector<Book> Registry::allBooks() const {
    std::vector<Book> out;
    out.reserve(order_.size());
    for (const std::string &bid : order_) {
        out.push_back(books_.at(bid));
    }
    return out;
}

i64 Registry::size() const {
    return static_cast<i64>(books_.size());
}

std::map<std::string, i64> Registry::genreCounts() const {
    return genres_;
}

}  // namespace engine
