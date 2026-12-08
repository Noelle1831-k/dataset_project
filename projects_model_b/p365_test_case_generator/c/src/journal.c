#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_free(Journal *journal) {
    for (size_t index = 0; index < journal->count; ++index) free(journal->snapshots[index]);
    jrn_init(journal);
}

void jrn_record(Journal *journal, const Registry *reg, const char *label) {
    if (journal->count == 64) {
        free(journal->snapshots[0]);
        for (size_t index = 1; index < 64; ++index) {
            journal->snapshots[index - 1] = journal->snapshots[index];
            journal->counts[index - 1] = journal->counts[index];
            memcpy(journal->labels[index - 1], journal->labels[index], sizeof(journal->labels[0]));
        }
        journal->count--;
    }
    size_t count = 0;
    Suite *snapshot = reg_snapshot(reg, &count);
    journal->snapshots[journal->count] = snapshot;
    journal->counts[journal->count] = count;
    snprintf(journal->labels[journal->count], sizeof(journal->labels[0]), "%s", label);
    journal->count++;
}

bool jrn_empty(const Journal *journal) { return journal->count == 0; }

size_t jrn_depth(const Journal *journal) { return journal->count; }

size_t jrn_rewind(Journal *journal, size_t steps, Suite **rows, size_t *count) {
    size_t actual = steps < journal->count ? steps : journal->count;
    *rows = NULL;
    *count = 0;
    for (size_t index = 0; index < actual; ++index) {
        Suite *popped = journal->snapshots[journal->count - 1];
        size_t popped_count = journal->counts[journal->count - 1];
        journal->count--;
        journal->snapshots[journal->count] = NULL;
        if (index + 1 == actual) {
            *rows = popped;
            *count = popped_count;
        } else {
            free(popped);
        }
    }
    return actual;
}
