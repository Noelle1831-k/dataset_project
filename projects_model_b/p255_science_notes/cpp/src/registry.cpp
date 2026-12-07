#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add_book(Book book) {
    books[book.book] = std::move(book);
}

void Registry::add_note(Note note) {
    notes[note.nid] = std::move(note);
}

void Registry::remove_note(const string& nid) {
    notes.erase(nid);
}

Book* Registry::find_book(const string& key) {
    auto it = books.find(key);
    return it == books.end() ? nullptr : &it->second;
}

const Book* Registry::find_book(const string& key) const {
    auto it = books.find(key);
    return it == books.end() ? nullptr : &it->second;
}

Note* Registry::find_note(const string& nid) {
    auto it = notes.find(nid);
    return it == notes.end() ? nullptr : &it->second;
}

size_t Registry::book_count() const {
    return books.size();
}

size_t Registry::note_count() const {
    return notes.size();
}
