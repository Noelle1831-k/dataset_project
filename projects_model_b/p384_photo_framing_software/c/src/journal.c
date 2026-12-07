#include "common.h"

bool jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    journal->items = calloc(JOURNAL_CAP, sizeof(Snapshot));
    if (journal->items == NULL) {
        return false;
    }
    journal->cap = JOURNAL_CAP;
    return true;
}

void jrn_free(Journal *journal) {
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}

bool jrn_record(Journal *journal, Registry *reg, CliError *err) {
    if (journal->len >= journal->cap) {
        cli_set_error(err, ST_EMPTY, "EMPTY");
        return false;
    }
    Snapshot *snapshot = &journal->items[journal->len];
    reg_copy_frames(reg, snapshot->frames);
    snapshot->count = reg->count;
    journal->len++;
    return true;
}

Snapshot *jrn_rewind(Journal *journal, int steps) {
    if (steps < 1 || steps > journal->len) {
        return NULL;
    }
    journal->len -= steps;
    journal->replayed += steps;
    return &journal->items[journal->len];
}

i64 jrn_bump(Journal *journal) {
    journal->revision++;
    return journal->revision;
}

i64 jrn_revision(const Journal *journal) {
    return journal->revision;
}

int jrn_depth(const Journal *journal) {
    return journal->len;
}
