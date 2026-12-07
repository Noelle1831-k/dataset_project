#include "common.h"

void jrn_record(Journal *journal, const Registry *registry) {
    if (journal->count >= MAX_SNAPSHOTS) {
        for (int index = 1; index < journal->count; index++) {
            journal->snapshots[index - 1] = journal->snapshots[index];
        }
        journal->count--;
    }
    journal->snapshots[journal->count] = *registry;
    journal->count++;
}

bool jrn_rollback(Journal *journal, int count, Registry *out) {
    if (count < 1 || count > journal->count) {
        return false;
    }
    int target_index = journal->count - count;
    *out = journal->snapshots[target_index];
    journal->count = target_index;
    return true;
}

int jrn_depth(const Journal *journal) {
    return journal->count;
}
