#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

bool jrn_capture(Journal *journal, const Registry *reg) {
    if (journal->len == journal->cap) {
        size_t next = journal->cap == 0 ? 16 : journal->cap * 2;
        Registry *grown = realloc(journal->items, next * sizeof(Registry));
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->cap = next;
    }
    reg_snapshot(reg, &journal->items[journal->len]);
    journal->len += 1;
    return true;
}

size_t jrn_size(const Journal *journal) {
    return journal->len;
}

bool jrn_rollback(Journal *journal, Registry *reg, int64_t count) {
    if (count < 0 || count > (int64_t)journal->len) {
        return false;
    }
    size_t target = journal->len - (size_t)count;
    if (count > 0) {
        reg_restore(reg, &journal->items[target]);
        journal->len = target;
    }
    return true;
}
