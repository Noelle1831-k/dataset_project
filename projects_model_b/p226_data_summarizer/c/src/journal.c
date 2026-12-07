#include "common.h"

StatusCode jrn_capture(Registry *reg, Journal *journal) {
    if (journal->count >= MAX_HISTORY) return ST_CAPACITY;
    reg_snapshot(reg, &journal->items[journal->count]);
    journal->count += 1;
    return ST_OK;
}

static int jrn_restore_one(Registry *reg, Journal *journal) {
    if (journal->count <= 0) return 0;
    journal->count -= 1;
    reg_restore(reg, &journal->items[journal->count]);
    return 1;
}

int jrn_rollback(Registry *reg, Journal *journal, int steps) {
    int restored = 0;
    while (restored < steps) {
        if (!jrn_restore_one(reg, journal)) break;
        restored += 1;
    }
    return restored;
}
