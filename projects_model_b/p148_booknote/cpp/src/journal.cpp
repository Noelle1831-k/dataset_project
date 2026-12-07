#include "common.hpp"

namespace engine {
using namespace std;

Journal::Journal(size_t capacity) : capacity_(capacity) {}

i64 Journal::depth() const {
    return static_cast<i64>(entries_.size());
}

bool Journal::full() const {
    return entries_.size() >= capacity_;
}

void Journal::record(const string& kind, const Book* book, const Note* note) {
    Entry entry;
    entry.kind = kind;
    if (book != nullptr) {
        entry.has_book = true;
        entry.book = *book;
    }
    if (note != nullptr) {
        entry.has_note = true;
        entry.note = *note;
    }
    entries_.push_back(entry);
}

void Journal::replay(Registry& registry, i64 steps) {
    for (i64 i = 0; i < steps; ++i) {
        Entry entry = entries_.back();
        entries_.pop_back();
        if (entry.kind == "book_add") registry.drop_book(entry.book.id);
        else if (entry.kind == "note_add") registry.drop_note(entry.note.id);
        else if (entry.kind == "book_update") registry.replace_book(entry.book);
        else if (entry.kind == "note_update") registry.replace_note(entry.note);
        else if (entry.kind == "book_remove") registry.add_book(entry.book);
        else if (entry.kind == "note_remove") registry.add_note(entry.note);
    }
}
}
