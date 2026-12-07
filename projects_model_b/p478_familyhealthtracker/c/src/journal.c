#include "common.h"

void jrn_init(Journal *journal)
{
    memset(journal, 0, sizeof(*journal));
}

bool jrn_record(Journal *journal, const char *label, const Snapshot *snapshot)
{
    if (journal->count >= MAX_JOURNAL) {
        free(journal->entries[0]);
        for (int i = 0; i + 1 < journal->count; i++) {
            journal->entries[i] = journal->entries[i + 1];
            memcpy(journal->labels[i], journal->labels[i + 1], 16);
        }
        journal->count--;
    }
    Snapshot *copy = (Snapshot *)malloc(sizeof(Snapshot));
    if (copy == NULL) {
        return false;
    }
    *copy = *snapshot;
    journal->entries[journal->count] = copy;
    snprintf(journal->labels[journal->count], 16, "%s", label);
    journal->count++;
    return true;
}

bool jrn_undo(Journal *journal, int steps, char label[16], Snapshot **snapshot)
{
    if (steps < 1 || steps > journal->count) {
        return false;
    }
    const int index = journal->count - steps;
    *snapshot = journal->entries[index];
    snprintf(label, 16, "%s", journal->labels[index]);
    for (int i = index + 1; i < journal->count; i++) {
        free(journal->entries[i]);
    }
    journal->count = index;
    return true;
}

int jrn_depth(const Journal *journal)
{
    return journal->count;
}

void jrn_free(Journal *journal)
{
    for (int i = 0; i < journal->count; i++) {
        free(journal->entries[i]);
    }
    journal->count = 0;
}
