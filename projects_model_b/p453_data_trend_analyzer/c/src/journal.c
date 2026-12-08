#include "common.h"

bool jrn_record(JournalLog *journal, const char *kind, const char *ident,
                int64_t period, int64_t value, const char *label) {
    if (journal->count >= MAX_JOURNAL) { return false; }
    JournalEntry *entry = &journal->entries[journal->count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    snprintf(entry->id, sizeof(entry->id), "%s", ident);
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    entry->period = period;
    entry->value = value;
    journal->count += 1;
    return true;
}

int64_t jrn_trim(JournalLog *journal, int64_t steps) {
    int64_t actual = steps;
    if (actual > (int64_t)journal->count) { actual = (int64_t)journal->count; }
    if (actual > 0) { journal->count -= (int)actual; }
    return actual;
}

int jrn_depth(const JournalLog *journal) {
    return journal->count;
}

void jrn_replay(JournalLog *journal, Registry *registry) {
    for (int index = 0; index < journal->count; index += 1) {
        jrn_apply(registry, &journal->entries[index]);
    }
}

void jrn_apply(Registry *registry, const JournalEntry *entry) {
    if (strcmp(entry->kind, "REGISTER") == 0) {
        reg_create(registry, entry->id, entry->label);
        return;
    }
    Series *series = reg_find(registry, entry->id);
    if (series == NULL) { return; }
    if (strcmp(entry->kind, "APPEND") == 0) {
        dom_append(series, entry->period, entry->value);
    } else if (strcmp(entry->kind, "REMOVE_POINT") == 0) {
        dom_remove_point(series, entry->period);
    } else if (strcmp(entry->kind, "REMOVE_SERIES") == 0) {
        reg_remove(registry, entry->id);
    }
}
