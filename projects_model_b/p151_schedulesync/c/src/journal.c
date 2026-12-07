#include "common.h"

int jrn_capture(Journal *journal, const Registry *registry) {
    Snapshot snapshot;
    snapshot.count = reg_count(registry);
    snapshot.revision = registry->revision;
    snapshot.tasks = NULL;
    if (snapshot.count > 0) {
        snapshot.tasks = malloc((size_t)snapshot.count * sizeof(Task));
        if (snapshot.tasks == NULL) {
            return 0;
        }
        reg_export_sorted(registry, snapshot.tasks, snapshot.count);
    }
    if (journal->count >= journal->capacity) {
        int next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        Snapshot *grown = realloc(journal->items, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) {
            free(snapshot.tasks);
            return 0;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    journal->items[journal->count] = snapshot;
    journal->count++;
    return 1;
}

bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    if (steps <= 0 || journal->count < steps) {
        return false;
    }
    int offset = journal->count - (int)steps;
    Snapshot state = journal->items[offset];
    reg_restore(registry, &state);
    for (int index = offset; index < journal->count; index++) {
        free(journal->items[index].tasks);
    }
    journal->count = offset;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; index++) {
        free(journal->items[index].tasks);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}
