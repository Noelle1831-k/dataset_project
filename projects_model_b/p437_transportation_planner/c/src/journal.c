#include "common.h"

#define JOURNAL_KEEP 512

static int journal_grow(Journal *journal, int needed) {
    JournalEntry *grown = NULL;
    int capacity = journal->capacity == 0 ? 8 : journal->capacity;
    if (needed <= journal->capacity) {
        return 1;
    }
    while (capacity < needed) {
        capacity *= 2;
    }
    grown = (JournalEntry *)realloc(journal->entries, sizeof(JournalEntry) * (size_t)capacity);
    if (grown == NULL) {
        return 0;
    }
    journal->entries = grown;
    journal->capacity = capacity;
    return 1;
}

static int snapshot_copy(Snapshot *dst, const Snapshot *src) {
    dst->routes = NULL;
    dst->count = 0;
    dst->capacity = 0;
    if (src->count == 0) {
        return 1;
    }
    dst->routes = (Route *)malloc(sizeof(Route) * (size_t)src->count);
    if (dst->routes == NULL) {
        return 0;
    }
    memcpy(dst->routes, src->routes, sizeof(Route) * (size_t)src->count);
    dst->count = src->count;
    dst->capacity = src->count;
    return 1;
}

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    int index = 0;
    for (index = 0; index < journal->count; index += 1) {
        snap_free(&journal->entries[index].snap);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_record(Journal *journal, const char *label, const Snapshot *state) {
    JournalEntry *entry = NULL;
    if (!journal_grow(journal, journal->count + 1)) {
        return 0;
    }
    entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(JournalEntry));
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    if (!snapshot_copy(&entry->snap, state)) {
        return 0;
    }
    journal->count += 1;
    while (journal->count > JOURNAL_KEEP) {
        snap_free(&journal->entries[0].snap);
        memmove(&journal->entries[0], &journal->entries[1],
                sizeof(JournalEntry) * (size_t)(journal->count - 1));
        journal->count -= 1;
    }
    return 1;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

int jrn_undo(Journal *journal, int64_t n, Snapshot *out, const char **err, int64_t *actual) {
    int index = 0;
    int probe = 0;
    int depth = journal->count;
    out->routes = NULL;
    out->count = 0;
    out->capacity = 0;
    if (depth == 0) {
        *err = "EMPTY";
        return 0;
    }
    if (n < 1 || n > MAX_ROLLBACK) {
        *err = "BAD_VALUE";
        return 0;
    }
    if (n > (int64_t)depth) {
        *err = "BAD_ARG";
        return 0;
    }
    index = depth - (int)n;
    if (!snapshot_copy(out, &journal->entries[index].snap)) {
        *err = "EMPTY";
        return 0;
    }
    for (probe = index; probe < depth; probe += 1) {
        snap_free(&journal->entries[probe].snap);
    }
    journal->count = index;
    *actual = n;
    return 1;
}
