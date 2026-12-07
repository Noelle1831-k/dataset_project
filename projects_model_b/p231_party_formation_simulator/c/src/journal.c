#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->count = 0;
    journal->capacity = MAX_JOURNAL;
    journal->entries = (Snapshot *)calloc((size_t)MAX_JOURNAL,
                                          sizeof(Snapshot));
    if (journal->entries == NULL) {
        journal->capacity = 0;
        return ST_BAD_ARG;
    }
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

StatusCode jrn_record(Journal *journal, const Registry *reg,
                      const PartyMap *parties, const char *label) {
    Snapshot *entry = NULL;
    if (journal->entries == NULL || journal->count >= journal->capacity) {
        return ST_BOUNDS;
    }
    entry = &journal->entries[journal->count];
    entry->step = journal->count == 0
                      ? 0
                      : journal->entries[journal->count - 1].step + 1;
    strncpy(entry->label, label, sizeof(entry->label) - 1);
    entry->label[sizeof(entry->label) - 1] = '\0';
    entry->registry = *reg;
    entry->parties = *parties;
    ++journal->count;
    return ST_OK;
}

bool jrn_restore(Journal *journal, int64_t step, Registry *reg,
                 PartyMap *parties) {
    int index = 0;
    for (index = 0; index < journal->count; ++index) {
        if ((int64_t)journal->entries[index].step != step) {
            continue;
        }
        *reg = journal->entries[index].registry;
        *parties = journal->entries[index].parties;
        journal->count = index + 1;
        return true;
    }
    return false;
}

int64_t jrn_current(const Journal *journal) {
    if (journal->count == 0) {
        return 0;
    }
    return (int64_t)journal->entries[journal->count - 1].step;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}
