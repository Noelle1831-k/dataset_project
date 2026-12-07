#include "common.h"

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    for (size_t i = 0; i < journal->len; i++) {
        free(journal->entries[i].samples);
    }
    free(journal->entries);
    jrn_init(journal);
}

static bool journal_reserve(Journal *journal, size_t wanted) {
    if (wanted <= journal->cap) {
        return true;
    }
    size_t capacity = journal->cap == 0 ? 8 : journal->cap;
    while (capacity < wanted) {
        capacity *= 2;
    }
    Snapshot *entries = realloc(journal->entries, capacity * sizeof(Snapshot));
    if (entries == NULL) {
        return false;
    }
    journal->entries = entries;
    journal->cap = capacity;
    return true;
}

void jrn_record(Journal *journal, const Snapshot *snapshot) {
    if (!journal_reserve(journal, journal->len + 1)) {
        return;
    }
    Snapshot saved = *snapshot;
    saved.samples = NULL;
    if (snapshot->sample_count > 0 && snapshot->samples != NULL) {
        saved.samples = malloc(snapshot->sample_count * sizeof(Sample));
        if (saved.samples == NULL) {
            return;
        }
        memcpy(saved.samples, snapshot->samples,
               snapshot->sample_count * sizeof(Sample));
    }
    journal->entries[journal->len] = saved;
    journal->len++;
}

size_t jrn_depth(const Journal *journal) {
    return journal->len;
}

size_t jrn_restore(Journal *journal, size_t steps, Snapshot *out) {
    size_t take = steps < journal->len ? steps : journal->len;
    if (take == 0) {
        return 0;
    }
    size_t index = journal->len - take;
    *out = journal->entries[index];
    for (size_t i = index + 1; i < journal->len; i++) {
        free(journal->entries[i].samples);
    }
    journal->len = index;
    return take;
}
