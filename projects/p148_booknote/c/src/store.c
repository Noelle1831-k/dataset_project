#include "app.h"

static void copy_str(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

int book_index(const Store *store, const char *bid) {
    for (int i = 0; i < store->book_count; i += 1) {
        if (strcmp(store->books[i].bid, bid) == 0) {
            return i;
        }
    }
    return -1;
}

int note_index(const Store *store, const char *nid) {
    for (int i = 0; i < store->note_count; i += 1) {
        if (strcmp(store->notes[i].nid, nid) == 0) {
            return i;
        }
    }
    return -1;
}

void add_book(Store *store, const Book *book) {
    if (store->book_count >= MAX_BOOKS) {
        return;
    }
    store->books[store->book_count] = *book;
    store->book_count += 1;
}

void add_note(Store *store, const Note *note) {
    if (store->note_count >= MAX_NOTES) {
        return;
    }
    store->notes[store->note_count] = *note;
    store->note_count += 1;
}

void drop_note(Store *store, const char *nid) {
    int at = note_index(store, nid);
    if (at < 0) {
        return;
    }
    for (int i = at; i + 1 < store->note_count; i += 1) {
        store->notes[i] = store->notes[i + 1];
    }
    store->note_count -= 1;
}

void drop_book(Store *store, const char *bid) {
    int at = book_index(store, bid);
    if (at < 0) {
        return;
    }
    for (int i = at; i + 1 < store->book_count; i += 1) {
        store->books[i] = store->books[i + 1];
    }
    store->book_count -= 1;
}

int notes_of(const Store *store, const char *bid, Note *out, int cap) {
    int found = 0;
    for (int i = 0; i < store->note_count; i += 1) {
        if (strcmp(store->notes[i].bid, bid) == 0) {
            if (found < cap) {
                out[found] = store->notes[i];
                found += 1;
            }
        }
    }
    return found;
}

void build_book(Book *book, const char *bid, const char *title, const char *author, int pages,
                const char *category) {
    copy_str(book->bid, sizeof(book->bid), bid);
    copy_str(book->title, sizeof(book->title), title);
    copy_str(book->author, sizeof(book->author), author);
    copy_str(book->category, sizeof(book->category), category);
    book->pages = pages;
}

void build_note(Note *note, const char *nid, const char *bid, int chapter, const char *kind,
                int words, const char *tag) {
    copy_str(note->nid, sizeof(note->nid), nid);
    copy_str(note->bid, sizeof(note->bid), bid);
    copy_str(note->kind, sizeof(note->kind), kind);
    copy_str(note->tag, sizeof(note->tag), tag);
    note->chapter = chapter;
    note->words = words;
}
