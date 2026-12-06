#include "app.h"

static int cmp_score(const void *left, const void *right) {
    const Note *a = (const Note *)left;
    const Note *b = (const Note *)right;
    int sa = note_score(a->chapter, a->kind, a->words);
    int sb = note_score(b->chapter, b->kind, b->words);
    if (sa != sb) {
        return sb - sa;
    }
    return strcmp(a->nid, b->nid);
}

typedef struct {
    char bid[MAX_ID_LEN + 1];
    int total;
} Tally;

static int cmp_tally(const void *left, const void *right) {
    const Tally *a = (const Tally *)left;
    const Tally *b = (const Tally *)right;
    if (a->total != b->total) {
        return b->total - a->total;
    }
    return strcmp(a->bid, b->bid);
}

void rank_notes(const Store *store, const char *bid, int k) {
    if (book_index(store, bid) < 0) {
        printf("ERR NO_BOOK\n");
        return;
    }
    Note *notes = (Note *)malloc(sizeof(Note) * (size_t)MAX_NOTES);
    if (notes == NULL) {
        return;
    }
    int count = notes_of(store, bid, notes, MAX_NOTES);
    qsort(notes, (size_t)count, sizeof(Note), cmp_score);
    int emitted = 0;
    for (int i = 0; i < count; i += 1) {
        if (emitted >= k) {
            break;
        }
        emitted += 1;
        int score = note_score(notes[i].chapter, notes[i].kind, notes[i].words);
        printf("RANK %d %s %d\n", emitted, notes[i].nid, score);
    }
    printf("END %d\n", emitted);
    free(notes);
}

void top_books(const Store *store, int k) {
    Tally tallies[MAX_BOOKS];
    int count = store->book_count;
    for (int i = 0; i < count; i += 1) {
        size_t len = strlen(store->books[i].bid);
        memcpy(tallies[i].bid, store->books[i].bid, len + 1);
        tallies[i].total = 0;
    }
    for (int i = 0; i < store->note_count; i += 1) {
        for (int j = 0; j < count; j += 1) {
            if (strcmp(store->notes[i].bid, tallies[j].bid) == 0) {
                tallies[j].total += store->notes[i].words;
                break;
            }
        }
    }
    qsort(tallies, (size_t)count, sizeof(Tally), cmp_tally);
    int emitted = 0;
    for (int i = 0; i < count; i += 1) {
        if (emitted >= k) {
            break;
        }
        emitted += 1;
        printf("TOPS %d %s %d\n", emitted, tallies[i].bid, tallies[i].total);
    }
    printf("END %d\n", emitted);
}
