#include "app.h"

void history_init(History *hist) {
    memset(hist->records, 0, sizeof(hist->records));
    hist->size = 0;
}

void history_push(History *hist, const char *kind, const char *id, int existed,
                  const Account *prior) {
    UndoRecord *slot = NULL;
    if (hist->size >= MAX_HISTORY) {
        memmove(&hist->records[0], &hist->records[1],
                sizeof(UndoRecord) * (size_t)(MAX_HISTORY - 1));
        hist->size = MAX_HISTORY - 1;
    }
    slot = &hist->records[hist->size];
    memset(slot, 0, sizeof(UndoRecord));
    snprintf(slot->kind, sizeof(slot->kind), "%s", kind);
    snprintf(slot->id, sizeof(slot->id), "%s", id);
    slot->existed = existed;
    if (prior != NULL) {
        slot->prior = *prior;
    }
    hist->size += 1;
}

int history_pop(History *hist, UndoRecord *out) {
    if (hist->size <= 0) {
        return 0;
    }
    *out = hist->records[hist->size - 1];
    hist->size -= 1;
    return 1;
}
