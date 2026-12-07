#include "common.h"

StatusCode jrn_init(Journal *journal, int limit) {
    journal->frames = (Registry **)calloc((size_t)limit, sizeof(Registry *));
    journal->len = 0;
    journal->limit = limit;
    return journal->frames == NULL ? ST_EMPTY : ST_OK;
}

bool jrn_record(Journal *journal, const Registry *registry) {
    Registry *saved;
    if (journal->len >= journal->limit) {
        free(journal->frames[0]);
        memmove(&journal->frames[0], &journal->frames[1],
                (size_t)(journal->limit - 1) * sizeof(Registry *));
        journal->len -= 1;
    }
    saved = (Registry *)malloc(sizeof(Registry));
    if (saved == NULL) return false;
    *saved = *registry;
    journal->frames[journal->len] = saved;
    journal->len += 1;
    return true;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, OutBuf *out) {
    int index;
    int64_t employees;
    int64_t tasks;
    int64_t open_tasks;
    if (steps < 1 || steps > journal->len) return ST_RANGE;
    index = journal->len - (int)steps;
    *registry = *journal->frames[index];
    for (int cursor = index; cursor < journal->len; ++cursor) free(journal->frames[cursor]);
    journal->len = index;
    reg_counts(registry, &employees, &tasks, &open_tasks);
    out_add(out, "OK ROLLBACK steps=%" PRId64 " employees=%" PRId64 " tasks=%" PRId64 " depth=%d",
            steps, employees, tasks, journal->len);
    return ST_OK;
}

void jrn_free(Journal *journal) {
    int index;
    for (index = 0; index < journal->len; ++index) free(journal->frames[index]);
    free(journal->frames);
    journal->frames = NULL;
    journal->len = 0;
}
