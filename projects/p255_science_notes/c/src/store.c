#include "app.h"

void store_init(Store *store) {
    store->book_count = 0;
    store->note_count = 0;
}

Book *find_book(Store *store, const char *id) {
    for (int i = 0; i < store->book_count; ++i) {
        if (strcmp(store->books[i].id, id) == 0) {
            return &store->books[i];
        }
    }
    return NULL;
}

Note *find_note(Store *store, const char *id) {
    for (int i = 0; i < store->note_count; ++i) {
        if (strcmp(store->notes[i].id, id) == 0) {
            return &store->notes[i];
        }
    }
    return NULL;
}

int add_book(Store *store, const char *id, const char *subject) {
    if (store->book_count >= MAX_BOOKS) {
        return 0;
    }
    Book *book = &store->books[store->book_count];
    snprintf(book->id, KEY_LEN, "%s", id);
    snprintf(book->subject, KEY_LEN, "%s", subject);
    book->count = 0;
    store->book_count += 1;
    return 1;
}

int add_note(Store *store, const char *id, const char *book, const char *tag,
             int score, const char *text) {
    if (store->note_count >= MAX_NOTES) {
        return 0;
    }
    Note *note = &store->notes[store->note_count];
    snprintf(note->id, KEY_LEN, "%s", id);
    snprintf(note->book, KEY_LEN, "%s", book);
    snprintf(note->tag, KEY_LEN, "%s", tag);
    note->score = score;
    note->marked = 0;
    snprintf(note->text, TEXT_LEN, "%s", text);
    store->note_count += 1;
    Book *owner = find_book(store, book);
    if (owner != NULL) {
        owner->count += 1;
    }
    return 1;
}

void remove_note(Store *store, const char *id) {
    for (int i = 0; i < store->note_count; ++i) {
        if (strcmp(store->notes[i].id, id) == 0) {
            char book[KEY_LEN];
            snprintf(book, KEY_LEN, "%s", store->notes[i].book);
            for (int j = i; j + 1 < store->note_count; ++j) {
                store->notes[j] = store->notes[j + 1];
            }
            store->note_count -= 1;
            Book *owner = find_book(store, book);
            if (owner != NULL) {
                owner->count -= 1;
            }
            return;
        }
    }
}

void clone_store(Store *dest, const Store *source) {
    *dest = *source;
}

void format_note(const Note *note, char *out, size_t cap) {
    snprintf(out, cap, "NOTE %s %s %d %s %d %s", note->id, note->book,
             note->score, note->tag, note->marked, note->text);
}
