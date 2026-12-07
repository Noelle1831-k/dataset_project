#include "common.h"

void jrn_init(JournalLog *journal) {
    journal->count = 0;
    journal->seq = 0;
}

void jrn_record(JournalLog *journal, const char *kind, const char *target,
                const Registry *snapshot) {
    journal->seq += 1;
    if (journal->count >= JOURNAL_CAP) {
        memmove(&journal->entries[0], &journal->entries[1],
                (size_t)(JOURNAL_CAP - 1) * sizeof(JournalEntry));
        journal->count = JOURNAL_CAP - 1;
    }
    JournalEntry *entry = &journal->entries[journal->count];
    entry->seq = journal->seq;
    strncpy(entry->kind, kind, sizeof(entry->kind) - 1);
    entry->kind[sizeof(entry->kind) - 1] = '\0';
    strncpy(entry->target, target, MAX_NAME);
    entry->target[MAX_NAME] = '\0';
    reg_snapshot(snapshot, &entry->state);
    journal->count += 1;
}

int jrn_depth(const JournalLog *journal) {
    return journal->count;
}

int jrn_seq(const JournalLog *journal) {
    if (journal->count == 0) {
        return 0;
    }
    return journal->entries[journal->count - 1].seq;
}

StatusCode jrn_parse_depth(const Fields *fields, int *out) {
    int64_t value = 0;
    if (fields->count != 1 || lex_value(fields, "n") == NULL) {
        return ST_BAD_ARG;
    }
    StatusCode status = lex_int(lex_value(fields, "n"), 1, 50, &value);
    if (status != ST_OK) {
        return status;
    }
    *out = (int)value;
    return ST_OK;
}

StatusCode jrn_rollback(JournalLog *journal, int steps, Registry *out, int *undone,
                        int *seq) {
    int cut = 0;
    if (journal->count == 0) {
        return ST_EMPTY;
    }
    if (steps > journal->count) {
        return ST_BAD_ARG;
    }
    cut = journal->count - steps;
    reg_snapshot(&journal->entries[cut].state, out);
    journal->count = cut;
    journal->seq = cut == 0 ? 0 : journal->entries[cut - 1].seq;
    *undone = steps;
    *seq = journal->seq;
    return ST_OK;
}
