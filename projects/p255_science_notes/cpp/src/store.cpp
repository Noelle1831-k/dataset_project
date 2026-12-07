#include "app.hpp"

Book *findBook(Store &store, const std::string &id) {
    for (size_t i = 0; i < store.books.size(); ++i) {
        if (store.books[i].id == id) {
            return &store.books[i];
        }
    }
    return nullptr;
}

Note *findNote(Store &store, const std::string &id) {
    for (size_t i = 0; i < store.notes.size(); ++i) {
        if (store.notes[i].id == id) {
            return &store.notes[i];
        }
    }
    return nullptr;
}

void addBook(Store &store, const std::string &id, const std::string &subject) {
    Book book;
    book.id = id;
    book.subject = subject;
    book.count = 0;
    store.books.push_back(book);
}

void addNote(Store &store, const std::string &id, const std::string &book,
             const std::string &tag, int score, const std::string &text) {
    Note note;
    note.id = id;
    note.book = book;
    note.tag = tag;
    note.score = score;
    note.marked = 0;
    note.text = text;
    store.notes.push_back(note);
    Book *owner = findBook(store, book);
    if (owner != nullptr) {
        owner->count += 1;
    }
}

void removeNote(Store &store, const std::string &id) {
    for (size_t i = 0; i < store.notes.size(); ++i) {
        if (store.notes[i].id == id) {
            std::string book = store.notes[i].book;
            store.notes.erase(store.notes.begin() + static_cast<long>(i));
            Book *owner = findBook(store, book);
            if (owner != nullptr) {
                owner->count -= 1;
            }
            return;
        }
    }
}

Store cloneStore(const Store &store) {
    Store copy;
    copy.books = store.books;
    copy.notes = store.notes;
    return copy;
}

std::string formatNote(const Note &note) {
    std::string line = "NOTE " + note.id + " " + note.book + " ";
    line += std::to_string(note.score) + " " + note.tag + " ";
    line += std::to_string(note.marked) + " " + note.text;
    return line;
}
