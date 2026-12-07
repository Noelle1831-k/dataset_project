#include "common.h"

void jrn_init(Journal *journal) {
    journal->size = 0;
    for (int i = 0; i < HISTORY_LIMIT; i++) {
        journal->entries[i].bodies = NULL;
        journal->entries[i].count = 0;
        journal->entries[i].steps = 0;
        journal->entries[i].time = 0;
    }
}

void jrn_free_entry(JournalEntry *entry) {
    free(entry->bodies);
    entry->bodies = NULL;
    entry->count = 0;
}

StatusCode jrn_record(Journal *journal, const Body *bodies, int count,
                      i64 steps, i64 time) {
    Body *copy = NULL;
    if (count > 0) {
        copy = (Body *)malloc(sizeof(Body) * (size_t)count);
        if (copy == NULL) return ST_NOMEM;
        for (int i = 0; i < count; i++) copy[i] = bodies[i];
    }
    if (journal->size >= HISTORY_LIMIT) {
        jrn_free_entry(&journal->entries[0]);
        for (int i = 0; i + 1 < journal->size; i++)
            journal->entries[i] = journal->entries[i + 1];
        journal->size--;
    }
    JournalEntry *slot = &journal->entries[journal->size];
    slot->bodies = copy;
    slot->count = count;
    slot->steps = steps;
    slot->time = time;
    journal->size++;
    return ST_OK;
}

StatusCode jrn_rewind(Journal *journal, int count, JournalEntry *out) {
    if (count < 1 || count > HISTORY_LIMIT) return ST_BAD_ARG;
    if (count > journal->size) return ST_EMPTY;
    int index = journal->size - count;
    *out = journal->entries[index];
    for (int i = index + 1; i < journal->size; i++)
        jrn_free_entry(&journal->entries[i]);
    journal->size = index;
    return ST_OK;
}

int jrn_size(const Journal *journal) {
    return journal->size;
}
