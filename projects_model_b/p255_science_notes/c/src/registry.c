#include "common.h"

Book *reg_find_book(Registry *reg, const char *book) {
    for (int i = 0; i < reg->book_count; ++i) if (strcmp(reg->books[i].book, book) == 0) return &reg->books[i];
    return NULL;
}

Note *reg_find_note(Registry *reg, const char *nid) {
    for (int i = 0; i < reg->note_count; ++i) if (strcmp(reg->notes[i].nid, nid) == 0) return &reg->notes[i];
    return NULL;
}

StatusCode reg_add_book(Registry *reg, const Book *book) {
    if (reg->book_count >= MAX_BOOKS) return ST_RANGE;
    reg->books[reg->book_count++] = *book;
    return ST_OK;
}

StatusCode reg_add_note(Registry *reg, const Note *note) {
    Note *existing = reg_find_note(reg, note->nid);
    if (existing != NULL) { *existing = *note; return ST_OK; }
    if (reg->note_count >= MAX_NOTES) return ST_RANGE;
    reg->notes[reg->note_count++] = *note;
    return ST_OK;
}

StatusCode reg_remove_note(Registry *reg, const char *nid) {
    for (int i = 0; i < reg->note_count; ++i) {
        if (strcmp(reg->notes[i].nid, nid) == 0) {
            for (int j = i; j + 1 < reg->note_count; ++j) reg->notes[j] = reg->notes[j + 1];
            reg->note_count--;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}
