#include "common.hpp"
using namespace std;
using namespace engine;

int Registry::count() const {
    return static_cast<int>(books.size());
}

bool Registry::add(const Book& book) {
    books[book.id] = book;
    return true;
}

Book* Registry::get(const string& id) {
    auto found = books.find(id);
    return found == books.end() ? nullptr : &found->second;
}

const Book* Registry::get(const string& id) const {
    auto found = books.find(id);
    return found == books.end() ? nullptr : &found->second;
}

bool Registry::remove(const string& id) {
    return books.erase(id) > 0;
}

bool Registry::restore(const Book& book) {
    books[book.id] = copy_book(book);
    return true;
}

vector<string> Registry::ids() const {
    vector<string> result;
    for (const auto& entry : books) result.push_back(entry.first);
    sort(result.begin(), result.end());
    return result;
}
