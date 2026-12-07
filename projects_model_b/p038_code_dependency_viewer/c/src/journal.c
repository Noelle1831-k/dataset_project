#include "common.h"

void jrn_init(Journal *journal) {
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_destroy(Journal *journal) {
    for (int index = 0; index < journal->count; index++) {
        free(journal->items[index].nodes);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

static int jrn_grow(Journal *journal, CliError *err) {
    if (journal->count < journal->capacity) {
        return 1;
    }
    int next = journal->capacity > 0 ? journal->capacity * 2 : 4;
    Snapshot *grown = (Snapshot *)realloc(
        journal->items, (size_t)next * sizeof(Snapshot));
    if (grown == NULL) {
        lex_fail(err, "ARGS", "memory");
        return 0;
    }
    journal->items = grown;
    journal->capacity = next;
    return 1;
}

int jrn_record(Journal *journal, const Registry *reg, CliError *err) {
    if (!jrn_grow(journal, err)) {
        return 0;
    }
    Snapshot captured;
    if (!reg_snapshot(reg, &captured, err)) {
        return 0;
    }
    journal->items[journal->count++] = captured;
    return 1;
}

int jrn_size(const Journal *journal) {
    return journal->count;
}

int jrn_rollback(Journal *journal, Registry *reg, int steps, CliError *err) {
    if (steps < 1 || steps > 100) {
        char detail[LEX_DETAIL_CAP];
        snprintf(detail, sizeof(detail), "steps=%d", steps);
        lex_fail(err, "RANGE", detail);
        return 0;
    }
    if (steps > journal->count) {
        char detail[LEX_DETAIL_CAP];
        snprintf(detail, sizeof(detail), "history=%d requested=%d",
                 journal->count, steps);
        lex_fail(err, "NOT_ENOUGH", detail);
        return 0;
    }
    int first = journal->count - steps;
    if (!reg_restore(reg, &journal->items[first], err)) {
        return 0;
    }
    for (int index = first; index < journal->count; index++) {
        free(journal->items[index].nodes);
    }
    journal->count = first;
    return 1;
}
