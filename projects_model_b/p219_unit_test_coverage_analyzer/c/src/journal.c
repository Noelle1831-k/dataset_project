#include "common.h"

void jrn_init(Journal *journal) {
    journal->slots = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->len; ++index) {
        free(journal->slots[index].items);
    }
    free(journal->slots);
    journal->slots = NULL;
    journal->len = 0;
    journal->cap = 0;
}

static void drop_oldest(Journal *journal) {
    if (journal->len == 0) {
        return;
    }
    free(journal->slots[0].items);
    if (journal->len > 1) {
        memmove(&journal->slots[0], &journal->slots[1],
                (journal->len - 1) * sizeof(Snapshot));
    }
    journal->len -= 1;
}

bool jrn_record(Journal *journal, const Registry *registry, ErrorCode *err) {
    UnitVec state;
    Snapshot snapshot;
    if (!reg_list(registry, &state, err)) {
        return false;
    }
    if (journal->len >= JRN_MAX_HISTORY) {
        drop_oldest(journal);
    }
    if (journal->len == journal->cap) {
        size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->slots, next * sizeof(Snapshot));
        if (grown == NULL) {
            reg_vec_free(&state);
            return err_fail(err, "INTERNAL");
        }
        journal->slots = grown;
        journal->cap = next;
    }
    snapshot.items = state.items;
    snapshot.count = state.len;
    journal->slots[journal->len] = snapshot;
    journal->len += 1;
    return true;
}

size_t jrn_depth(const Journal *journal) {
    return journal->len;
}

bool jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                  size_t *remaining, ErrorCode *err) {
    size_t index;
    size_t target;
    if (steps <= 0) {
        return err_fail(err, "RANGE");
    }
    if ((size_t)steps > journal->len) {
        return err_fail(err, "NO_HISTORY");
    }
    target = journal->len - (size_t)steps;
    if (!reg_load(registry, journal->slots[target].items, journal->slots[target].count, err)) {
        return false;
    }
    index = target;
    while (index < journal->len) {
        free(journal->slots[index].items);
        journal->slots[index].items = NULL;
        journal->slots[index].count = 0;
        ++index;
    }
    journal->len = target;
    *remaining = target;
    return true;
}
