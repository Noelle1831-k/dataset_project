#include "app.h"

static int cmp_list(const void *left, const void *right) {
    const Note *a = (const Note *)left;
    const Note *b = (const Note *)right;
    if (a->chapter != b->chapter) {
        return a->chapter - b->chapter;
    }
    return strcmp(a->nid, b->nid);
}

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

void list_notes(const Store *store, const char *bid) {
    if (book_index(store, bid) < 0) {
        printf("ERR NO_BOOK\n");
        return;
    }
    Note *notes = (Note *)malloc(sizeof(Note) * (size_t)MAX_NOTES);
    if (notes == NULL) {
        return;
    }
    int count = notes_of(store, bid, notes, MAX_NOTES);
    qsort(notes, (size_t)count, sizeof(Note), cmp_list);
    for (int i = 0; i < count; i += 1) {
        printf("NOTE %s %d %s %d %s\n", notes[i].nid, notes[i].chapter, notes[i].kind,
               notes[i].words, notes[i].tag);
    }
    printf("END %d\n", count);
    free(notes);
}

int match_prefix(const char *tag, const char *prefix) {
    size_t tag_len = strlen(tag);
    size_t prefix_len = strlen(prefix);
    if (prefix_len > tag_len) {
        return 0;
    }
    size_t index = 0;
    while (index < prefix_len) {
        if (tag[index] != prefix[index]) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

void search_notes(const Store *store, const char *bid, const char *prefix) {
    if (book_index(store, bid) < 0) {
        printf("ERR NO_BOOK\n");
        return;
    }
    Note *notes = (Note *)malloc(sizeof(Note) * (size_t)MAX_NOTES);
    if (notes == NULL) {
        return;
    }
    int total = notes_of(store, bid, notes, MAX_NOTES);
    int hits = 0;
    for (int i = 0; i < total; i += 1) {
        if (match_prefix(notes[i].tag, prefix)) {
            notes[hits] = notes[i];
            hits += 1;
        }
    }
    qsort(notes, (size_t)hits, sizeof(Note), cmp_score);
    for (int i = 0; i < hits; i += 1) {
        int score = note_score(notes[i].chapter, notes[i].kind, notes[i].words);
        printf("MATCH %s %d\n", notes[i].nid, score);
    }
    printf("END %d\n", hits);
    free(notes);
}

int distinct_tags(const Note *notes, int count) {
    int unique = 0;
    for (int i = 0; i < count; i += 1) {
        int seen = 0;
        for (int j = 0; j < i; j += 1) {
            if (strcmp(notes[i].tag, notes[j].tag) == 0) {
                seen = 1;
                break;
            }
        }
        if (!seen) {
            unique += 1;
        }
    }
    return unique;
}

int chapter_span(const Note *notes, int count) {
    int top = 0;
    for (int i = 0; i < count; i += 1) {
        if (notes[i].chapter > top) {
            top = notes[i].chapter;
        }
    }
    return top;
}
