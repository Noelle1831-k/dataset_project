#include "common.h"

static bool ensure_capacity(JournalLog *journal) {
    JournalRecord *grown;
    int new_capacity;
    if (journal->count < journal->capacity) {
        return true;
    }
    new_capacity = journal->capacity * 2;
    grown = (JournalRecord *)realloc(journal->records,
        sizeof(JournalRecord) * (size_t)new_capacity);
    if (grown == NULL) {
        return false;
    }
    journal->records = grown;
    journal->capacity = new_capacity;
    return true;
}

bool jrn_init(JournalLog *journal, const Registry *initial) {
    journal->capacity = 4;
    journal->count = 0;
    journal->records = (JournalRecord *)calloc((size_t)journal->capacity,
        sizeof(JournalRecord));
    if (journal->records == NULL) {
        journal->capacity = 0;
        return false;
    }
    snprintf(journal->records[0].label, sizeof(journal->records[0].label), "INIT");
    reg_snapshot(initial, &journal->records[0].snapshot);
    journal->count = 1;
    return true;
}

void jrn_free(JournalLog *journal) {
    free(journal->records);
    journal->records = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_history(const JournalLog *journal) {
    return journal->count - 1;
}

bool jrn_record(JournalLog *journal, const char *label, const Registry *registry) {
    if (!ensure_capacity(journal)) {
        return false;
    }
    snprintf(journal->records[journal->count].label,
        sizeof(journal->records[journal->count].label), "%s", label);
    reg_snapshot(registry, &journal->records[journal->count].snapshot);
    journal->count++;
    return true;
}

StatusCode jrn_rollback(JournalLog *journal, Registry *registry, int steps,
                        int *remaining) {
    int available = jrn_history(journal);
    if (available <= 0) {
        return ST_EMPTY;
    }
    if (steps < 1 || steps > available) {
        return ST_BAD_ARG;
    }
    journal->count -= steps;
    reg_restore(registry, &journal->records[journal->count - 1].snapshot);
    *remaining = jrn_history(journal);
    return ST_OK;
}
