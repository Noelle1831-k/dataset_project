#include "common.hpp"

namespace engine {
using namespace std;

Book* Registry::find_book(const string& id) {
    for (Book& book : books) {
        if (book.id == id) return &book;
    }
    return nullptr;
}

Note* Registry::find_note(const string& id) {
    for (Note& note : notes) {
        if (note.id == id) return &note;
    }
    return nullptr;
}

vector<Note> Registry::notes_for(const string& book_id) const {
    vector<Note> result;
    for (const Note& note : notes) {
        if (note.book == book_id) result.push_back(note);
    }
    return result;
}

void Registry::add_book(const Book& book) {
    books.push_back(book);
    ++mutations;
}

void Registry::add_note(const Note& note) {
    notes.push_back(note);
    ++mutations;
}

bool Registry::replace_book(const Book& book) {
    for (Book& current : books) {
        if (current.id == book.id) {
            current = book;
            ++mutations;
            return true;
        }
    }
    return false;
}

bool Registry::replace_note(const Note& note) {
    for (Note& current : notes) {
        if (current.id == note.id) {
            current = note;
            ++mutations;
            return true;
        }
    }
    return false;
}

bool Registry::drop_book(const string& id) {
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].id == id) {
            books.erase(books.begin() + static_cast<long>(i));
            ++mutations;
            return true;
        }
    }
    return false;
}

bool Registry::drop_note(const string& id) {
    for (size_t i = 0; i < notes.size(); ++i) {
        if (notes[i].id == id) {
            notes.erase(notes.begin() + static_cast<long>(i));
            ++mutations;
            return true;
        }
    }
    return false;
}

i64 Registry::max_chapter(const string& book_id) const {
    i64 maximum = 0;
    for (const Note& note : notes) {
        if (note.book == book_id && note.chapter > maximum) maximum = note.chapter;
    }
    return maximum;
}

Counts Registry::counts() const {
    return Counts{static_cast<i64>(books.size()), static_cast<i64>(notes.size())};
}
}
