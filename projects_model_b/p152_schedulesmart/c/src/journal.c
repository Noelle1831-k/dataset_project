#include "common.h"

static bool journal_copy(const Task *tasks, int count, Task **out)
{
    Task *copy;
    if (count <= 0) {
        *out = NULL;
        return true;
    }
    copy = (Task *)malloc(sizeof(Task) * (size_t)count);
    if (copy == NULL) {
        return false;
    }
    memcpy(copy, tasks, sizeof(Task) * (size_t)count);
    *out = copy;
    return true;
}

void jrn_init(Journal *journal)
{
    journal->items = (Snapshot *)calloc(1, sizeof(Snapshot));
    journal->count = journal->items == NULL ? 0 : 1;
    journal->capacity = journal->count;
}

void jrn_free(Journal *journal)
{
    int index;
    for (index = 0; index < journal->count; ++index) {
        free(journal->items[index].items);
    }
    free(journal->items);
    journal->items = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

bool jrn_record(Journal *journal, const Task *tasks, int count)
{
    Task *copy;
    if (journal->count == journal->capacity) {
        int next = journal->capacity == 0 ? 8 : journal->capacity * 2;
        Snapshot *grown = (Snapshot *)realloc(journal->items,
                                              sizeof(Snapshot) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        journal->items = grown;
        journal->capacity = next;
    }
    if (!journal_copy(tasks, count, &copy)) {
        return false;
    }
    journal->items[journal->count].items = copy;
    journal->items[journal->count].count = count;
    ++journal->count;
    return true;
}

bool jrn_rollback(Journal *journal, int64_t steps, Task **restored, int *count)
{
    int target;
    int index;
    if (steps < 1 || steps >= journal->count) {
        return false;
    }
    target = journal->count - 1 - (int)steps;
    if (!journal_copy(journal->items[target].items,
                      journal->items[target].count, restored)) {
        return false;
    }
    *count = journal->items[target].count;
    for (index = target + 1; index < journal->count; ++index) {
        free(journal->items[index].items);
    }
    journal->count = target + 1;
    return true;
}
