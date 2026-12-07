#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(Journal));
}

static JrnHistory *find_history(Journal *journal, const char *sid) {
    for (int i = 0; i < journal->count; i++) {
        if (strcmp(journal->items[i].sid, sid) == 0) {
            return &journal->items[i];
        }
    }
    return NULL;
}

int jrn_record(Journal *journal, const char *sid, const DomSnapshot *snapshot) {
    JrnHistory *history = find_history(journal, sid);
    if (history == NULL) {
        if (journal->count >= JRN_MAX_HISTORIES) {
            return 0;
        }
        history = &journal->items[journal->count];
        memset(history, 0, sizeof(JrnHistory));
        strcpy(history->sid, sid);
        journal->count++;
    }
    if (history->depth >= history->capacity) {
        int next = history->capacity == 0 ? 4 : history->capacity * 2;
        DomSnapshot *frames = (DomSnapshot *)realloc(history->frames,
                                                      (size_t)next * sizeof(DomSnapshot));
        if (frames == NULL) {
            return 0;
        }
        history->frames = frames;
        history->capacity = next;
    }
    history->frames[history->depth] = *snapshot;
    history->depth++;
    journal->records++;
    return 1;
}

int jrn_rollback(Journal *journal, DomScale *scale) {
    JrnHistory *history = find_history(journal, scale->id);
    if (history == NULL || history->depth == 0) {
        return -1;
    }
    history->depth--;
    dom_restore(scale, &history->frames[history->depth]);
    journal->replays++;
    return scale->count;
}

int jrn_depth(const Journal *journal, const char *sid) {
    for (int i = 0; i < journal->count; i++) {
        if (strcmp(journal->items[i].sid, sid) == 0) {
            return journal->items[i].depth;
        }
    }
    return 0;
}

void jrn_free(Journal *journal) {
    for (int i = 0; i < journal->count; i++) {
        free(journal->items[i].frames);
        journal->items[i].frames = NULL;
    }
}
