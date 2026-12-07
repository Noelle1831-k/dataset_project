#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Note *a = (const Note *)left;
    const Note *b = (const Note *)right;
    return strcmp(a->id, b->id);
}

void find_notes(const Store *store, const char *tag, NoteList *result) {
    result->count = 0;
    for (int i = 0; i < store->note_count; ++i) {
        if (strcmp(store->notes[i].tag, tag) == 0) {
            result->items[result->count] = store->notes[i];
            result->count += 1;
        }
    }
    qsort(result->items, (size_t)result->count, sizeof(Note), compare_id);
}

void notes_in_book(const Store *store, const char *book, NoteList *result) {
    result->count = 0;
    for (int i = 0; i < store->note_count; ++i) {
        if (strcmp(store->notes[i].book, book) == 0) {
            result->items[result->count] = store->notes[i];
            result->count += 1;
        }
    }
}

void render_notes(const NoteList *notes, int limit, char *out, size_t cap) {
    int count = 0;
    out[0] = '\0';
    char line[TEXT_LEN + 128];
    for (int i = 0; i < notes->count; ++i) {
        if (limit >= 0 && count >= limit) {
            break;
        }
        format_note(&notes->items[i], line, sizeof(line));
        if (strlen(out) + strlen(line) + 8 >= cap) {
            break;
        }
        if (count > 0) {
            strncat(out, "\n", cap - strlen(out) - 1);
        }
        strncat(out, line, cap - strlen(out) - 1);
        count += 1;
    }
    if (count > 0) {
        strncat(out, "\n", cap - strlen(out) - 1);
    }
    char tail[32];
    snprintf(tail, sizeof(tail), "END %d", count);
    strncat(out, tail, cap - strlen(out) - 1);
}
