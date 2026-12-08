#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_clear(Journal *journal) {
    journal->count = 0;
    journal->rollbacks = 0;
}

bool jrn_record(Journal *journal, const RunState *state, const Registry *registry) {
    Snapshot *grown = NULL;
    size_t capacity = 0;
    if (journal->count >= journal->capacity) {
        capacity = journal->capacity == 0 ? 8 : journal->capacity * 2;
        grown = (Snapshot *)realloc(journal->items, capacity * sizeof(Snapshot));
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->capacity = capacity;
    }
    journal->items[journal->count].state = *state;
    memcpy(journal->items[journal->count].enemies, registry->items, sizeof(registry->items));
    journal->items[journal->count].enemy_count = registry->count;
    journal->count++;
    return true;
}

bool jrn_undo(Journal *journal, RunState *state, Enemy *enemies, int *enemy_count) {
    Snapshot *snapshot = NULL;
    if (journal->count == 0) {
        return false;
    }
    journal->rollbacks++;
    journal->count--;
    snapshot = &journal->items[journal->count];
    *state = snapshot->state;
    memcpy(enemies, snapshot->enemies, sizeof(snapshot->enemies));
    *enemy_count = snapshot->enemy_count;
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
