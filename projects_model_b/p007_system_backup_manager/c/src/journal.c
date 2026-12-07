#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (size_t i = 0; i < journal->count; i++) {
        reg_snapshot_free(&journal->entries[i].state);
    }
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static int jrn_reserve(Journal *journal, size_t needed) {
    if (needed <= journal->capacity) {
        return 0;
    }
    size_t capacity = journal->capacity == 0 ? 8 : journal->capacity;
    while (capacity < needed) {
        capacity *= 2;
    }
    JournalEntry *entries = realloc(journal->entries, capacity * sizeof(JournalEntry));
    if (entries == NULL) {
        return -1;
    }
    journal->entries = entries;
    journal->capacity = capacity;
    return 0;
}

void jrn_push(Journal *journal, const char *op, Snapshot *snapshot) {
    if (jrn_reserve(journal, journal->count + 1) != 0) {
        reg_snapshot_free(snapshot);
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    memset(entry, 0, sizeof(JournalEntry));
    size_t length = strlen(op);
    if (length >= sizeof(entry->op)) {
        length = sizeof(entry->op) - 1;
    }
    memcpy(entry->op, op, length);
    entry->op[length] = '\0';
    entry->state = *snapshot;
    snapshot->items = NULL;
    snapshot->count = 0;
    journal->count += 1;
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                        int64_t *depth_out, char err[LEX_ERR_MAX]) {
    if (steps < 1 || (size_t)steps > journal->count) {
        snprintf(err, LEX_ERR_MAX, "NO_HISTORY");
        return ST_BAD_ARG;
    }
    size_t index = journal->count - (size_t)steps;
    reg_load(registry, &journal->entries[index].state);
    for (size_t i = index; i < journal->count; i++) {
        reg_snapshot_free(&journal->entries[i].state);
    }
    journal->count = index;
    *depth_out = (int64_t)journal->count;
    return ST_OK;
}
