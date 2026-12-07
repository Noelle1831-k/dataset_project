#include "common.h"

void jrn_init(JournalLog *journal) {
    memset(journal, 0, sizeof(*journal));
}

History *jrn_find(JournalLog *journal, const char *project_id) {
    for (int i = 0; i < journal->count; i++) {
        if (strcmp(journal->ids[i], project_id) == 0) {
            return &journal->histories[i];
        }
    }
    return NULL;
}

void jrn_ensure(JournalLog *journal, const char *project_id) {
    if (jrn_find(journal, project_id) != NULL) {
        return;
    }
    if (journal->count >= MAX_PROJECTS) {
        return;
    }
    int slot = journal->count;
    memcpy(journal->ids[slot], project_id, strlen(project_id) + 1);
    journal->histories[slot].items = NULL;
    journal->histories[slot].len = 0;
    journal->histories[slot].cap = 0;
    journal->count++;
}

int jrn_push(JournalLog *journal, const char *project_id,
             const Snapshot *snapshot) {
    jrn_ensure(journal, project_id);
    History *history = jrn_find(journal, project_id);
    if (history == NULL) {
        return 0;
    }
    if (history->len == history->cap) {
        size_t next = history->cap == 0 ? 4 : history->cap * 2;
        Snapshot *grown = realloc(history->items, next * sizeof(Snapshot));
        if (grown == NULL) {
            return 0;
        }
        history->items = grown;
        history->cap = next;
    }
    history->items[history->len] = *snapshot;
    history->len++;
    journal->pushes++;
    return (int)history->len;
}

int jrn_depth(const JournalLog *journal, const char *project_id) {
    for (int i = 0; i < journal->count; i++) {
        if (strcmp(journal->ids[i], project_id) == 0) {
            return (int)journal->histories[i].len;
        }
    }
    return 0;
}

int jrn_rewind(JournalLog *journal, const char *project_id, int64_t steps,
               Snapshot *target, int *remaining) {
    target->count = 0;
    History *history = jrn_find(journal, project_id);
    if (history == NULL || steps <= 0) {
        *remaining = history == NULL ? 0 : (int)history->len;
        return 0;
    }
    if (steps >= (int64_t)history->len) {
        history->len = 0;
        *remaining = 0;
        return 1;
    }
    for (int64_t i = 0; i < steps; i++) {
        history->len--;
        *target = history->items[history->len];
    }
    *remaining = (int)history->len;
    return 1;
}

void jrn_free(JournalLog *journal) {
    for (int i = 0; i < journal->count; i++) {
        free(journal->histories[i].items);
        journal->histories[i].items = NULL;
        journal->histories[i].len = 0;
        journal->histories[i].cap = 0;
    }
    journal->count = 0;
}
