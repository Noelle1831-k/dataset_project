#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof *journal);
}

void jrn_free(Journal *journal) {
    size_t i;
    for (i = 0; i < journal->count; ++i) {
        free(journal->frames[i].snap);
    }
    free(journal->frames);
    memset(journal, 0, sizeof *journal);
}

size_t jrn_depth(const Journal *journal) {
    return journal->count;
}

static bool jrn_grow(Journal *journal, CliError *err) {
    size_t next_cap;
    JournalFrame *next;
    if (journal->count < journal->cap) {
        return true;
    }
    next_cap = journal->cap == 0 ? 16 : journal->cap * 2;
    next = (JournalFrame *)realloc(journal->frames, next_cap * sizeof(JournalFrame));
    if (next == NULL) {
        err_set(err, ST_LIMIT, "journal allocation failed");
        return false;
    }
    journal->frames = next;
    journal->cap = next_cap;
    return true;
}

bool jrn_push(Journal *journal, const char *label, const Registry *reg, CliError *err) {
    size_t n = 0;
    Entity *snap;
    if (journal->count >= JOURNAL_DEPTH_MAX) {
        err_set(err, ST_LIMIT, "journal is full");
        return false;
    }
    snap = reg_snapshot(reg, &n);
    if (n > 0 && snap == NULL) {
        err_set(err, ST_LIMIT, "snapshot allocation failed");
        return false;
    }
    if (!jrn_grow(journal, err)) {
        free(snap);
        return false;
    }
    memset(&journal->frames[journal->count], 0, sizeof(JournalFrame));
    snprintf(journal->frames[journal->count].label,
             sizeof journal->frames[journal->count].label, "%s", label);
    journal->frames[journal->count].snap = snap;
    journal->frames[journal->count].n = n;
    journal->count += 1;
    return true;
}

bool jrn_rollback(Journal *journal, Registry *reg, int64_t steps,
                  char *label_out, size_t cap, CliError *err) {
    size_t index;
    size_t i;
    if (journal->count == 0) {
        err_set(err, ST_EMPTY, "no journal history");
        return false;
    }
    if (steps < 1 || (size_t)steps > journal->count) {
        err_set(err, ST_RANGE, "rollback depth");
        return false;
    }
    index = journal->count - (size_t)steps;
    snprintf(label_out, cap, "%s", journal->frames[index].label);
    reg_restore(reg, journal->frames[index].snap, journal->frames[index].n);
    for (i = index; i < journal->count; ++i) {
        free(journal->frames[i].snap);
        journal->frames[i].snap = NULL;
    }
    journal->count = index;
    return true;
}
