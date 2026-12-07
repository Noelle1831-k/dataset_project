#include "app.h"

int compare_rank(const void *left, const void *right) {
    const Note *a = (const Note *)left;
    const Note *b = (const Note *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return strcmp(a->id, b->id);
}

void rank_notes(const Store *store, NoteList *result) {
    result->count = 0;
    for (int i = 0; i < store->note_count; ++i) {
        result->items[result->count] = store->notes[i];
        result->count += 1;
    }
    qsort(result->items, (size_t)result->count, sizeof(Note), compare_rank);
}

void top_notes(const Store *store, int count, NoteList *result) {
    rank_notes(store, result);
    if (count < result->count) {
        result->count = count;
    }
}
