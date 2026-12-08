#include "common.h"

static bool jrn_ensure(Journal *journal) {
    if (journal->count < journal->capacity) {
        return true;
    }
    size_t next = journal->capacity == 0 ? 16 : journal->capacity * 2;
    JournalEntry *grown = realloc(journal->entries, next * sizeof(JournalEntry));
    if (grown == NULL) {
        return false;
    }
    journal->entries = grown;
    journal->capacity = next;
    return true;
}

void jrn_init(Journal *journal) {
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_record(Journal *journal, const char *job_id, const Snapshot *before, const char *action) {
    if (!jrn_ensure(journal)) {
        return;
    }
    JournalEntry *entry = &journal->entries[journal->count++];
    memset(entry, 0, sizeof(*entry));
    snprintf(entry->job_id, sizeof(entry->job_id), "%s", job_id);
    entry->before = *before;
    snprintf(entry->action, sizeof(entry->action), "%s", action);
}

int64_t jrn_count_for(const Journal *journal, const char *job_id) {
    int64_t total = 0;
    for (size_t index = 0; index < journal->count; index++) {
        if (strcmp(journal->entries[index].job_id, job_id) == 0) {
            total++;
        }
    }
    return total;
}

bool jrn_take(Journal *journal, const char *job_id, int64_t steps, Snapshot *before) {
    size_t *indexes = NULL;
    size_t matches = 0;
    for (size_t index = 0; index < journal->count; index++) {
        if (strcmp(journal->entries[index].job_id, job_id) == 0) {
            size_t *grown = realloc(indexes, (matches + 1) * sizeof(size_t));
            if (grown == NULL) {
                free(indexes);
                return false;
            }
            indexes = grown;
            indexes[matches++] = index;
        }
    }
    if (matches < (size_t)steps) {
        free(indexes);
        return false;
    }
    size_t start = matches - (size_t)steps;
    *before = journal->entries[indexes[start]].before;
    for (size_t cursor = matches; cursor-- > start;) {
        size_t position = indexes[cursor];
        if (position + 1 < journal->count) {
            memmove(&journal->entries[position], &journal->entries[position + 1],
                    (journal->count - position - 1) * sizeof(JournalEntry));
        }
        journal->count--;
    }
    free(indexes);
    return true;
}
