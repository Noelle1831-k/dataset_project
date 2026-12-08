#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    size_t index;
    for (index = 0; index < journal->len; ++index) {
        snap_free(&journal->items[index]);
    }
    free(journal->items);
    jrn_init(journal);
}

static bool jrn_ensure(Journal *journal) {
    Snapshot *items;
    size_t capacity;
    if (journal->len < journal->cap) {
        return true;
    }
    capacity = journal->cap == 0 ? 8 : journal->cap * 2;
    items = (Snapshot *)realloc(journal->items, capacity * sizeof(Snapshot));
    if (items == NULL) {
        return false;
    }
    journal->items = items;
    journal->cap = capacity;
    return true;
}

void jrn_push(Journal *journal, const Registry *registry) {
    Snapshot snapshot = {NULL, 0};
    reg_snapshot(registry, &snapshot);
    if (!jrn_ensure(journal)) {
        snap_free(&snapshot);
        return;
    }
    journal->items[journal->len] = snapshot;
    journal->len++;
}

size_t jrn_size(const Journal *journal) {
    return journal->len;
}

bool jrn_rollback(Journal *journal, int64_t amount, Snapshot *state) {
    size_t index;
    size_t cursor;
    if (amount < 1 || (size_t)amount > journal->len) {
        return false;
    }
    index = journal->len - (size_t)amount;
    *state = journal->items[index];
    journal->items[index].items = NULL;
    journal->items[index].len = 0;
    for (cursor = index + 1; cursor < journal->len; ++cursor) {
        snap_free(&journal->items[cursor]);
    }
    journal->len = index;
    return true;
}
