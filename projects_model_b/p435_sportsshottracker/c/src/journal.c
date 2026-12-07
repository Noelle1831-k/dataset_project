#include "common.h"

static void jrn_copy_label(char *dest, size_t cap, const char *label) {
    size_t len = strlen(label);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dest, label, len);
    dest[len] = '\0';
}

static void jrn_free_entry(JournalEntry *entry) {
    free(entry->athletes);
    free(entry->shots);
    entry->athletes = NULL;
    entry->shots = NULL;
    entry->athlete_count = 0;
    entry->shot_count = 0;
}

void jrn_init(Journal *journal) {
    int idx;
    journal->count = 0;
    for (idx = 0; idx < JOURNAL_LIMIT; idx++) {
        journal->entries[idx].athletes = NULL;
        journal->entries[idx].shots = NULL;
        journal->entries[idx].athlete_count = 0;
        journal->entries[idx].shot_count = 0;
        journal->entries[idx].label[0] = '\0';
    }
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

void jrn_record(Journal *journal, const char *label, const Registry *registry) {
    JournalEntry *slot;
    Athlete *athletes = NULL;
    Shot *shots = NULL;
    int free_idx;
    if (journal->count >= JOURNAL_LIMIT) {
        jrn_free_entry(&journal->entries[0]);
        for (free_idx = 0; free_idx + 1 < JOURNAL_LIMIT; free_idx++) {
            journal->entries[free_idx] = journal->entries[free_idx + 1];
        }
        journal->count = JOURNAL_LIMIT - 1;
        journal->entries[journal->count].athletes = NULL;
        journal->entries[journal->count].shots = NULL;
    }
    if (registry->athlete_count > 0) {
        athletes = (Athlete *)malloc(sizeof(Athlete) * (size_t)registry->athlete_count);
        if (athletes == NULL) {
            return;
        }
        memcpy(athletes, registry->athletes, sizeof(Athlete) * (size_t)registry->athlete_count);
    }
    if (registry->shot_count > 0) {
        shots = (Shot *)malloc(sizeof(Shot) * (size_t)registry->shot_count);
        if (shots == NULL) {
            free(athletes);
            return;
        }
        memcpy(shots, registry->shots, sizeof(Shot) * (size_t)registry->shot_count);
    }
    slot = &journal->entries[journal->count];
    jrn_copy_label(slot->label, sizeof(slot->label), label);
    slot->athletes = athletes;
    slot->shots = shots;
    slot->athlete_count = registry->athlete_count;
    slot->shot_count = registry->shot_count;
    journal->count++;
}

StatusCode jrn_rollback(Journal *journal, int steps, Registry *registry, RollbackResult *out) {
    int offset;
    int idx;
    JournalEntry *source;
    if (journal->count == 0) {
        return ST_ROLLBACK_EMPTY;
    }
    if (steps < 1 || steps > journal->count) {
        return ST_ROLLBACK_RANGE;
    }
    offset = journal->count - steps;
    source = &journal->entries[offset];
    registry->athlete_count = source->athlete_count;
    registry->shot_count = source->shot_count;
    if (source->athlete_count > 0) {
        memcpy(registry->athletes, source->athletes, sizeof(Athlete) * (size_t)source->athlete_count);
    }
    if (source->shot_count > 0) {
        memcpy(registry->shots, source->shots, sizeof(Shot) * (size_t)source->shot_count);
    }
    for (idx = offset; idx < journal->count; idx++) {
        jrn_free_entry(&journal->entries[idx]);
    }
    journal->count = offset;
    out->steps = steps;
    out->shots = reg_count_shots(registry);
    out->athletes = reg_count_athletes(registry);
    return ST_OK;
}
