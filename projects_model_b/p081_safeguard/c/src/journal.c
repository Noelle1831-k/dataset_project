#include "common.h"

StatusCode jrn_record(Journal *journal, const char *dev_id, const Device *prior, bool had_prior) {
    if (journal->len == journal->cap) {
        size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
        JournalEntry *grown = (JournalEntry *)realloc(journal->items, next * sizeof(JournalEntry));
        if (grown == NULL) {
            return ST_EMPTY;
        }
        journal->items = grown;
        journal->cap = next;
    }
    {
        JournalEntry *entry = &journal->items[journal->len];
        memset(entry, 0, sizeof(JournalEntry));
        memcpy(entry->dev_id, dev_id, strlen(dev_id) + 1);
        entry->had_prior = had_prior ? 1 : 0;
        if (had_prior && prior != NULL) {
            entry->prior = *prior;
        }
        journal->len += 1;
    }
    return ST_OK;
}

StatusCode jrn_rollback(Registry *reg, Journal *journal, int64_t *seq, const Fields *fields) {
    static const char *allowed[] = {"steps"};
    int64_t steps = 0;
    int64_t replayed = 0;
    StatusCode code = lex_check_shape(fields, allowed, 1, allowed, 1);
    if (code != ST_OK) {
        out_err(code);
        return code;
    }
    code = lex_decode_int(lex_field(fields, "steps"), &steps);
    if (code != ST_OK) {
        out_err(code);
        return code;
    }
    if (steps < 1 || steps > 100) {
        out_err(ST_RANGE);
        return ST_RANGE;
    }
    if (journal->len == 0) {
        out_err(ST_EMPTY);
        return ST_EMPTY;
    }
    if ((size_t)steps > journal->len) {
        out_err(ST_RANGE);
        return ST_RANGE;
    }
    while (replayed < steps && journal->len > 0) {
        JournalEntry *entry = &journal->items[journal->len - 1];
        journal->len -= 1;
        if (entry->had_prior) {
            reg_restore(reg, &entry->prior);
        } else {
            reg_remove(reg, entry->dev_id);
        }
        replayed += 1;
    }
    journal->replays += 1;
    *seq += 1;
    printf("ROLLBACK steps=%" PRId64 " seq=%" PRId64 "\n", replayed, *seq);
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}
