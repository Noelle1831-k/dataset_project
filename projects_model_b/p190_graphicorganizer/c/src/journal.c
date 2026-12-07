#include "common.h"

StatusCode jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->cap = 0;
    return ST_OK;
}

void jrn_destroy(Journal *journal) {
    for (size_t i = 0; i < journal->count; ++i) free(journal->items[i].items);
    free(journal->items);
    journal->items = NULL;
    journal->count = journal->cap = 0;
}

StatusCode jrn_record(Journal *journal, const Registry *reg) {
    if (journal->count == journal->cap) {
        size_t next = journal->cap ? journal->cap * 2 : 8;
        Snapshot *grown = (Snapshot *)realloc(journal->items, next * sizeof(Snapshot));
        if (!grown) return ST_BAD_ARG;
        journal->items = grown;
        journal->cap = next;
    }
    Snapshot snapshot;
    StatusCode status = reg_snapshot(reg, &snapshot);
    if (status != ST_OK) return status;
    journal->items[journal->count] = snapshot;
    journal->count += 1;
    return ST_OK;
}

StatusCode jrn_parse_steps(const FieldMap *fields, int64_t *steps) {
    if (fields->count == 0) { *steps = 1; return ST_OK; }
    if (fields->count != 1 || !lex_fields_has(fields, "steps")) return ST_BAD_ARG;
    return lex_decode_int(lex_fields_get(fields, "steps"), 1, 64, steps);
}

StatusCode jrn_rollback(Journal *journal, Registry *reg, int64_t steps,
                        int64_t *applied, int64_t *depth) {
    if (steps < 1 || (size_t)steps > journal->count) return ST_EMPTY;
    for (int64_t i = 0; i < steps; ++i) {
        Snapshot snapshot = journal->items[journal->count - 1];
        journal->count -= 1;
        reg_restore(reg, &snapshot);
        free(snapshot.items);
    }
    *applied = steps;
    *depth = (int64_t)journal->count;
    return ST_OK;
}
