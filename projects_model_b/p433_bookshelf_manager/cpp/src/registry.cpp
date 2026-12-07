#include "common.hpp"
using namespace std;
using namespace engine;

const Book *Registry::find(const string &id) const {
    unordered_map<string, Book>::const_iterator found = books_.find(id);
    return found == books_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string &id) const {
    return books_.find(id) != books_.end();
}

void Registry::put(const Book &book) {
    unordered_map<string, Book>::iterator existing = books_.find(book.id);
    if (existing != books_.end()) {
        map<string, set<string>>::iterator shelf = shelves_.find(existing->second.shelf);
        if (shelf != shelves_.end()) {
            shelf->second.erase(book.id);
            if (shelf->second.empty()) {
                shelves_.erase(shelf);
            }
        }
    }
    books_[book.id] = book;
    shelves_[book.shelf].insert(book.id);
}

bool Registry::erase(const string &id) {
    unordered_map<string, Book>::iterator found = books_.find(id);
    if (found == books_.end()) {
        return false;
    }
    string shelf = found->second.shelf;
    books_.erase(found);
    map<string, set<string>>::iterator bucket = shelves_.find(shelf);
    if (bucket != shelves_.end()) {
        bucket->second.erase(id);
        if (bucket->second.empty()) {
            shelves_.erase(bucket);
        }
    }
    return true;
}

void Registry::restore(const string &id, bool had, const Book &previous) {
    erase(id);
    if (had) {
        put(previous);
    }
}

vector<Book> Registry::all() const {
    vector<string> ids;
    ids.reserve(books_.size());
    for (const pair<const string, Book> &entry : books_) {
        ids.push_back(entry.first);
    }
    sort(ids.begin(), ids.end());
    vector<Book> result;
    result.reserve(ids.size());
    for (const string &id : ids) {
        result.push_back(books_.at(id));
    }
    return result;
}

i64 Registry::count() const {
    return static_cast<i64>(books_.size());
}

map<string, i64> Registry::shelf_counts() const {
    map<string, i64> result;
    for (const pair<const string, set<string>> &entry : shelves_) {
        result[entry.first] = static_cast<i64>(entry.second.size());
    }
    return result;
}

void Registry::clear() {
    books_.clear();
    shelves_.clear();
}
