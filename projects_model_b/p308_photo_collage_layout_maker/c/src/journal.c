#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    journal->items = (Registry *)calloc(MAX_SNAPSHOTS, sizeof(Registry));
    if (journal->items != NULL) {
        journal->capacity = MAX_SNAPSHOTS;
    }
}

void jrn_free(Journal *journal) {
    size_t index = 0;
    for (; index < journal->count; ++index) {
        reg_free(&journal->items[index]);
    }
    free(journal->items);
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(Journal *journal, const Registry *registry) {
    if (journal->capacity == 0) {
        return false;
    }
    if (journal->count >= journal->capacity) {
        reg_free(&journal->items[0]);
        memmove(journal->items, journal->items + 1,
                (journal->count - 1) * sizeof(Registry));
        journal->count -= 1;
    }
    if (!reg_clone(registry, &journal->items[journal->count])) {
        return false;
    }
    journal->count += 1;
    return true;
}

int64_t jrn_remaining(const Journal *journal) {
    return (int64_t)journal->count;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry,
                        int64_t steps, int64_t *actual) {
    size_t target = 0;
    Registry restored;
    size_t index = 0;
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps > (int64_t)journal->count) {
        *actual = (int64_t)journal->count;
    } else {
        *actual = steps;
    }
    target = journal->count - (size_t)*actual;
    restored = journal->items[target];
    for (index = target + 1; index < journal->count; ++index) {
        reg_free(&journal->items[index]);
    }
    journal->count = target;
    reg_free(registry);
    *registry = restored;
    return ST_OK;
}
