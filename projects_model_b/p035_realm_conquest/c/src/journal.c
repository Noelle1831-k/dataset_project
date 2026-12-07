#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

int64_t jrn_current_step(const Journal *journal) {
    if (journal->count == 0) {
        return 0;
    }
    return journal->items[journal->count - 1].step;
}

bool jrn_record(Journal *journal, int64_t step, const Registry *registry) {
    if (journal->count >= journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Revision *items = realloc(journal->items, (size_t)next * sizeof(Revision));
        if (items == NULL) {
            return false;
        }
        journal->items = items;
        journal->capacity = next;
    }
    journal->items[journal->count].step = step;
    journal->items[journal->count].state = *registry;
    ++journal->count;
    return true;
}

StatusCode jrn_restore(Journal *journal, int64_t step, Registry *out) {
    if (step == 0) {
        journal->count = 0;
        reg_clear(out);
        return ST_OK;
    }
    int index = 0;
    while (index < journal->count) {
        if (journal->items[index].step == step) {
            *out = journal->items[index].state;
            journal->count = index + 1;
            return ST_OK;
        }
        ++index;
    }
    return ST_NOT_FOUND;
}
