#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    journal->capacity = MAX_JOURNAL;
}

bool jrn_full(const Journal *journal) {
    return journal->depth >= journal->capacity;
}

void jrn_record(Journal *journal, const char *kind, const Book *book, const Note *note) {
    if (journal->depth >= journal->capacity) return;
    JournalEntry *entry = &journal->entries[journal->depth++];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->kind, JOURNAL_KIND_CAP, "%s", kind);
    if (book != NULL) {
        entry->book = *book;
        entry->has_book = true;
    }
    if (note != NULL) {
        entry->note = *note;
        entry->has_note = true;
    }
}

void jrn_replay(Journal *journal, Registry *registry, int64_t steps) {
    for (int64_t i = 0; i < steps; i++) {
        if (journal->depth <= 0) return;
        JournalEntry *entry = &journal->entries[journal->depth - 1];
        journal->depth--;
        if (strcmp(entry->kind, "book_add") == 0) reg_drop_book(registry, entry->book.id);
        else if (strcmp(entry->kind, "note_add") == 0) reg_drop_note(registry, entry->note.id);
        else if (strcmp(entry->kind, "book_update") == 0) reg_replace_book(registry, &entry->book);
        else if (strcmp(entry->kind, "note_update") == 0) reg_replace_note(registry, &entry->note);
        else if (strcmp(entry->kind, "book_remove") == 0) reg_add_book(registry, &entry->book);
        else if (strcmp(entry->kind, "note_remove") == 0) reg_add_note(registry, &entry->note);
    }
}
