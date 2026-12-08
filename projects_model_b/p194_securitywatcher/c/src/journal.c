#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->count = 0;
}

bool jrn_record_register(JournalLog *journal, const char *id) {
    JournalRecord *record;
    if (journal->count >= SW_MAX_JOURNAL) {
        return false;
    }
    record = &journal->records[journal->count];
    strcpy(record->id, id);
    record->had_before = false;
    journal->count += 1;
    return true;
}

bool jrn_record_mutation(JournalLog *journal, const Entity *entity) {
    JournalRecord *record;
    if (journal->count >= SW_MAX_JOURNAL) {
        return false;
    }
    record = &journal->records[journal->count];
    strcpy(record->id, entity->id);
    record->had_before = true;
    dom_clone_entity(&record->before, entity);
    journal->count += 1;
    return true;
}

int jrn_size(const JournalLog *journal) {
    return journal->count;
}

StatusCode jrn_replay(JournalLog *journal, Registry *registry, int count,
                      int *restored, const char **error) {
    int step;
    if (count > journal->count) {
        *error = "NO_HISTORY";
        return ST_BAD_ARG;
    }
    *restored = 0;
    for (step = 0; step < count; ++step) {
        JournalRecord *record = &journal->records[journal->count - 1];
        if (record->had_before) {
            reg_put(registry, &record->before);
        } else {
            reg_remove(registry, record->id);
        }
        journal->count -= 1;
        *restored += 1;
    }
    return ST_OK;
}
