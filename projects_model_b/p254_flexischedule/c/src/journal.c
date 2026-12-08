#include "common.h"

void jrn_init(Journal *journal, Registry *registry) {
    journal->entries = NULL;
    journal->depth = 0;
    journal->capacity = 0;
    journal->registry = registry;
}

bool jrn_record(Journal *journal, Snapshot snapshot) {
    if (journal->depth == journal->capacity) {
        int next = journal->capacity == 0 ? 64 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->entries, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) return false;
        journal->entries = grown;
        journal->capacity = next;
    }
    journal->entries[journal->depth++] = snapshot;
    return true;
}

bool jrn_rollback(Journal *journal, int steps, Reply *reply) {
    memset(reply, 0, sizeof(*reply));
    if (steps < 1 || steps > journal->depth) {
        strcpy(reply->code, "E_RANGE");
        strcpy(reply->message, "ERR E_RANGE");
        return false;
    }
    int keep = journal->depth - steps;
    reg_restore(journal->registry, &journal->entries[keep]);
    for (int i = keep; i < journal->depth; ++i) free(journal->entries[i].items);
    journal->depth = keep;
    reply->ok = true;
    snprintf(reply->message, sizeof(reply->message),
             "OK ROLLBACK steps=%d remaining=%d", steps, journal->registry->count);
    return true;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->depth; ++i) free(journal->entries[i].items);
    free(journal->entries);
    journal->entries = NULL;
    journal->depth = journal->capacity = 0;
}
