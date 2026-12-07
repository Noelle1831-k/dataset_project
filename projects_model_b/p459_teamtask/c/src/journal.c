#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    for (int64_t index = 0; index < journal->count; index++) snap_free(&journal->items[index]);
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int jrn_record(Journal *journal, const Snapshot *snapshot) {
    if (journal->count == journal->capacity) {
        int64_t next = journal->capacity == 0 ? 16 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->items, (size_t)next * sizeof(Snapshot));
        if (grown == NULL) return 0;
        journal->items = grown;
        journal->capacity = next;
    }
    Snapshot copy;
    copy.count = snapshot->count;
    copy.items = NULL;
    if (snapshot->count > 0) {
        copy.items = (Task *)malloc((size_t)snapshot->count * sizeof(Task));
        if (copy.items == NULL) return 0;
        memcpy(copy.items, snapshot->items, (size_t)snapshot->count * sizeof(Task));
    }
    journal->items[journal->count++] = copy;
    return 1;
}

int jrn_empty(const Journal *journal) {
    return journal->count == 0;
}

int jrn_rewind(Journal *journal, int64_t count, int64_t *actual, Snapshot *target) {
    if (count <= 0 || journal->count == 0) {
        *actual = 0;
        target->items = NULL;
        target->count = 0;
        return 0;
    }
    *actual = count < journal->count ? count : journal->count;
    int64_t offset = journal->count - *actual;
    *target = journal->items[offset];
    for (int64_t index = offset + 1; index < journal->count; index++) snap_free(&journal->items[index]);
    journal->count = offset;
    return 1;
}
