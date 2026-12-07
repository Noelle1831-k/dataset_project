#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(JournalLog));
}

void jrn_clear(JournalLog *journal) {
    for (int i = 0; i < journal->count; ++i) {
        free(journal->entries[i].tasks);
    }
    memset(journal, 0, sizeof(JournalLog));
}

int jrn_depth(const JournalLog *journal) {
    return journal->count;
}

void jrn_record(JournalLog *journal, const Task *tasks, int count, int64_t revision) {
    if (journal->count >= JRN_LIMIT) {
        free(journal->entries[0].tasks);
        for (int i = 0; i + 1 < journal->count; ++i) {
            journal->entries[i] = journal->entries[i + 1];
        }
        journal->count -= 1;
    }
    Snapshot *slot = &journal->entries[journal->count];
    slot->count = count;
    slot->revision = revision;
    slot->tasks = NULL;
    if (count > 0) {
        slot->tasks = (Task *)malloc((size_t)count * sizeof(Task));
        if (slot->tasks != NULL) {
            memcpy(slot->tasks, tasks, (size_t)count * sizeof(Task));
        } else {
            slot->count = 0;
        }
    }
    journal->count += 1;
}

int jrn_rollback(JournalLog *journal, int steps, Task **out, int *out_count,
                 int64_t *revision) {
    if (steps < 1 || steps > journal->count) {
        return 0;
    }
    int index = journal->count - steps;
    Snapshot *target = &journal->entries[index];
    Task *copy = NULL;
    if (target->count > 0) {
        copy = (Task *)malloc((size_t)target->count * sizeof(Task));
        if (copy == NULL) {
            return 0;
        }
        memcpy(copy, target->tasks, (size_t)target->count * sizeof(Task));
    }
    if (out != NULL) {
        *out = copy;
    }
    if (out_count != NULL) {
        *out_count = target->count;
    }
    if (revision != NULL) {
        *revision = target->revision;
    }
    for (int i = index; i < journal->count; ++i) {
        free(journal->entries[i].tasks);
    }
    journal->count = index;
    return 1;
}
