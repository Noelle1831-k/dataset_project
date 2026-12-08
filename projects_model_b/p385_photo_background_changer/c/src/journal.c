#include "common.h"

static History *jrn_find(Journal *journal, const char *photo_id) {
    for (int index = 0; index < journal->count; ++index) {
        if (strcmp(journal->entries[index].photo_id, photo_id) == 0) {
            return &journal->entries[index];
        }
    }
    return NULL;
}

bool jrn_record(Journal *journal, const Photo *photo) {
    History *history = jrn_find(journal, photo->photo_id);
    if (history == NULL) {
        if (journal->count >= MAX_PHOTOS) {
            return false;
        }
        history = &journal->entries[journal->count++];
        history->snapshots = NULL;
        history->count = 0;
        history->capacity = 0;
        snprintf(history->photo_id, sizeof(history->photo_id), "%s",
                 photo->photo_id);
    }
    if (history->count == history->capacity) {
        size_t next = history->capacity == 0 ? 4 : history->capacity * 2;
        Photo *grown = realloc(history->snapshots, next * sizeof(Photo));
        if (grown == NULL) {
            return false;
        }
        history->snapshots = grown;
        history->capacity = next;
    }
    history->snapshots[history->count++] = *photo;
    return true;
}

bool jrn_rewind(Journal *journal, const char *photo_id, int64_t steps,
                Photo *snapshot) {
    History *history = jrn_find(journal, photo_id);
    if (history == NULL || steps < 1 ||
        steps >= (int64_t)history->count) {
        return false;
    }
    size_t target = history->count - 1 - (size_t)steps;
    *snapshot = history->snapshots[target];
    history->count = target + 1;
    return true;
}

size_t jrn_depth(const Journal *journal, const char *photo_id) {
    for (int index = 0; index < journal->count; ++index) {
        if (strcmp(journal->entries[index].photo_id, photo_id) == 0) {
            return journal->entries[index].count;
        }
    }
    return 0;
}

void jrn_free(Journal *journal) {
    for (int index = 0; index < journal->count; ++index) {
        free(journal->entries[index].snapshots);
        journal->entries[index].snapshots = NULL;
        journal->entries[index].count = 0;
        journal->entries[index].capacity = 0;
    }
    journal->count = 0;
}
