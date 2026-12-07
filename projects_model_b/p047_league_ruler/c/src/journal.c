#include "common.h"

#define JOURNAL_LIMIT 1024

StatusCode jrn_begin(Journal *journal, const Registry *registry) {
    Registry *grown = NULL;
    int new_cap = 0;
    if (journal->len >= JOURNAL_LIMIT) {
        return ST_POLICY;
    }
    if (journal->len == journal->cap) {
        new_cap = journal->cap == 0 ? 32 : journal->cap * 2;
        if (new_cap > JOURNAL_LIMIT) {
            new_cap = JOURNAL_LIMIT;
        }
        grown = (Registry *)realloc(journal->states,
                                   (size_t)new_cap * sizeof(Registry));
        if (grown == NULL) {
            return ST_POLICY;
        }
        journal->states = grown;
        journal->cap = new_cap;
    }
    journal->states[journal->len] = *registry;
    journal->len++;
    return ST_OK;
}

void jrn_discard(Journal *journal) {
    if (journal->len > 0) {
        journal->len--;
    }
}

int jrn_depth(const Journal *journal) {
    return journal->len;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int steps,
                        Output *output) {
    char line[MAX_OUT_COL];
    int target = 0;
    if (steps < 1 || steps > journal->len) {
        return ST_ROLLBACK;
    }
    target = journal->len - steps;
    reg_restore(registry, &journal->states[target]);
    journal->len = target;
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%d remaining=%d", steps,
             journal->len);
    met_out_add(output, line);
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->states);
    journal->states = NULL;
    journal->len = 0;
    journal->cap = 0;
}
