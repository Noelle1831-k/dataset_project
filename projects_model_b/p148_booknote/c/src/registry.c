#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

Book *reg_find_book(Registry *registry, const char *id) {
    for (int i = 0; i < registry->book_count; i++) {
        if (strcmp(registry->books[i].id, id) == 0) return &registry->books[i];
    }
    return NULL;
}

Note *reg_find_note(Registry *registry, const char *id) {
    for (int i = 0; i < registry->note_count; i++) {
        if (strcmp(registry->notes[i].id, id) == 0) return &registry->notes[i];
    }
    return NULL;
}

int reg_notes_for(const Registry *registry, const char *book_id, const Note **out, int capacity) {
    int count = 0;
    for (int i = 0; i < registry->note_count; i++) {
        if (strcmp(registry->notes[i].book, book_id) == 0) {
            if (count < capacity) out[count] = &registry->notes[i];
            count++;
        }
    }
    return count;
}

int reg_count_notes_for(const Registry *registry, const char *book_id) {
    const Note *ignored[MAX_NOTES];
    return reg_notes_for(registry, book_id, ignored, 0);
}

void reg_add_book(Registry *registry, const Book *book) {
    if (registry->book_count < MAX_BOOKS) {
        registry->books[registry->book_count++] = *book;
    }
}

void reg_add_note(Registry *registry, const Note *note) {
    if (registry->note_count < MAX_NOTES) {
        registry->notes[registry->note_count++] = *note;
    }
}

bool reg_replace_book(Registry *registry, const Book *book) {
    Book *found = reg_find_book(registry, book->id);
    if (found == NULL) return false;
    *found = *book;
    return true;
}

bool reg_replace_note(Registry *registry, const Note *note) {
    Note *found = reg_find_note(registry, note->id);
    if (found == NULL) return false;
    *found = *note;
    return true;
}

bool reg_drop_book(Registry *registry, const char *id) {
    for (int i = 0; i < registry->book_count; i++) {
        if (strcmp(registry->books[i].id, id) == 0) {
            int tail = registry->book_count - i - 1;
            if (tail > 0) memmove(&registry->books[i], &registry->books[i + 1], (size_t)tail * sizeof(Book));
            registry->book_count--;
            return true;
        }
    }
    return false;
}

bool reg_drop_note(Registry *registry, const char *id) {
    for (int i = 0; i < registry->note_count; i++) {
        if (strcmp(registry->notes[i].id, id) == 0) {
            int tail = registry->note_count - i - 1;
            if (tail > 0) memmove(&registry->notes[i], &registry->notes[i + 1], (size_t)tail * sizeof(Note));
            registry->note_count--;
            return true;
        }
    }
    return false;
}

int64_t reg_max_chapter(const Registry *registry, const char *book_id) {
    int64_t maximum = 0;
    for (int i = 0; i < registry->note_count; i++) {
        if (strcmp(registry->notes[i].book, book_id) == 0 && registry->notes[i].chapter > maximum) {
            maximum = registry->notes[i].chapter;
        }
    }
    return maximum;
}
