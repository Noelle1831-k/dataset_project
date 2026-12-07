#include "common.h"

void jrn_init(JournalLog *jrn) {
    memset(jrn, 0, sizeof(JournalLog));
}

StatusCode jrn_record(JournalLog *jrn, const char *op, Job *rows, int count) {
    if (jrn->depth >= MAX_HISTORY) {
        free(jrn->entries[0].rows);
        memmove(&jrn->entries[0], &jrn->entries[1],
                (size_t)(jrn->depth - 1) * sizeof(JournalEntry));
        jrn->depth -= 1;
    }
    JournalEntry *entry = &jrn->entries[jrn->depth];
    memset(entry, 0, sizeof(JournalEntry));
    snprintf(entry->op, sizeof(entry->op), "%s", op);
    entry->rows = rows;
    entry->count = count;
    jrn->depth += 1;
    return ST_OK;
}

StatusCode jrn_replay(JournalLog *jrn, int steps, Job **rows, int *count) {
    if (jrn->depth == 0) {
        err_set("NO_HISTORY");
        return ST_BAD_ARG;
    }
    if (steps < 1 || steps > jrn->depth) {
        err_set("BAD_STEPS");
        return ST_BAD_ARG;
    }
    int from = jrn->depth - steps;
    *rows = jrn->entries[from].rows;
    *count = jrn->entries[from].count;
    for (int index = from + 1; index < jrn->depth; index++) {
        free(jrn->entries[index].rows);
        jrn->entries[index].rows = NULL;
    }
    jrn->depth = from;
    return ST_OK;
}

const char *jrn_last(const JournalLog *jrn) {
    if (jrn->depth == 0) {
        return "none";
    }
    return jrn->entries[jrn->depth - 1].op;
}

void jrn_free(JournalLog *jrn) {
    for (int index = 0; index < jrn->depth; index++) {
        free(jrn->entries[index].rows);
        jrn->entries[index].rows = NULL;
    }
    jrn->depth = 0;
}
