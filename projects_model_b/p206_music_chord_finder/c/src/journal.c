#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof *journal);
}

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count >= MAX_HISTORY) {
        memmove(&journal->snapshots[0], &journal->snapshots[1],
                sizeof(Registry) * (MAX_HISTORY - 1));
        journal->count = MAX_HISTORY - 1;
    }
    reg_snapshot(registry, &journal->snapshots[journal->count]);
    journal->count += 1;
}

int jrn_available(const Journal *journal) {
    return journal->count;
}

void jrn_rollback(Registry *registry, Journal *journal, int64_t steps, Outcome *out) {
    if (steps < 1 || steps > journal->count) {
        out_error(out, ST_NO_HISTORY);
        return;
    }
    Registry target = journal->snapshots[journal->count - (int)steps];
    journal->count -= (int)steps;
    reg_restore(registry, &target);
    char line[LINE_CAP];
    snprintf(line, sizeof line, "OK ROLLBACK steps=%" PRId64 " count=%d",
             steps, reg_count(registry));
    out_ok(out);
    out_line(out, line);
}
