#include "app.hpp"

using namespace std;

void store_init(Store& lib) {
    lib.books.clear();
    lib.capacity = MAX_BOOKS;
}

int store_count(const Store& lib) {
    return static_cast<int>(lib.books.size());
}

bool store_full(const Store& lib) {
    return static_cast<int>(lib.books.size()) >= lib.capacity;
}

bool store_has(const Store& lib, const string& id) {
    return lib.books.find(id) != lib.books.end();
}

Book* store_get(Store& lib, const string& id) {
    map<string, Book>::iterator found = lib.books.find(id);
    if (found == lib.books.end()) {
        return NULL;
    }
    return &found->second;
}

bool store_insert(Store& lib, const Book& book) {
    if (store_has(lib, book.id) || store_full(lib)) {
        return false;
    }
    lib.books[book.id] = book;
    return true;
}

bool store_drop(Store& lib, const string& id) {
    map<string, Book>::iterator found = lib.books.find(id);
    if (found == lib.books.end()) {
        return false;
    }
    lib.books.erase(found);
    return true;
}

void store_reinsert(Store& lib, const Book& book) {
    lib.books[book.id] = book;
}

vector<Book> store_all(const Store& lib) {
    vector<Book> result;
    map<string, Book>::const_iterator walk = lib.books.begin();
    while (walk != lib.books.end()) {
        result.push_back(walk->second);
        ++walk;
    }
    return result;
}

string tag_str(const Book& book) {
    if (book.tags.empty()) {
        return "-";
    }
    string joined = "";
    for (size_t index = 0; index < book.tags.size(); index += 1) {
        if (index > 0) {
            joined += ",";
        }
        joined += book.tags[index];
    }
    return joined;
}
