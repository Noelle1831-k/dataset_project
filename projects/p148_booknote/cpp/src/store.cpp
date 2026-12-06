#include "app.hpp"

namespace bn {

int bookIndex(const Store &store, const std::string &bid) {
    for (std::size_t i = 0; i < store.books.size(); i += 1) {
        if (store.books[i].bid == bid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int noteIndex(const Store &store, const std::string &nid) {
    for (std::size_t i = 0; i < store.notes.size(); i += 1) {
        if (store.notes[i].nid == nid) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool hasBook(const Store &store, const std::string &bid) {
    return bookIndex(store, bid) >= 0;
}

bool hasNote(const Store &store, const std::string &nid) {
    return noteIndex(store, nid) >= 0;
}

void addBook(Store &store, const Book &book) {
    store.books.push_back(book);
}

void addNote(Store &store, const Note &note) {
    store.notes.push_back(note);
}

void dropNote(Store &store, const std::string &nid) {
    int at = noteIndex(store, nid);
    if (at < 0) {
        return;
    }
    store.notes.erase(store.notes.begin() + at);
}

void dropBook(Store &store, const std::string &bid) {
    int at = bookIndex(store, bid);
    if (at < 0) {
        return;
    }
    store.books.erase(store.books.begin() + at);
}

std::vector<Note> notesOf(const Store &store, const std::string &bid) {
    std::vector<Note> found;
    for (std::size_t i = 0; i < store.notes.size(); i += 1) {
        if (store.notes[i].bid == bid) {
            found.push_back(store.notes[i]);
        }
    }
    return found;
}

}  // namespace bn
