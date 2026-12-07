#include "app.h"

void history_init(History *history) {
    history->count = 0;
}

bool history_push(History *history, const char *label, const State *snapshot) {
    if (history->count >= MAX_HISTORY) {
        memmove(&history->entries[0], &history->entries[1],
                sizeof(Snapshot) * (MAX_HISTORY - 1));
        history->count = MAX_HISTORY - 1;
    }
    Snapshot *slot = &history->entries[history->count];
    size_t length = strlen(label);
    if (length >= sizeof(slot->label)) {
        length = sizeof(slot->label) - 1;
    }
    memcpy(slot->label, label, length);
    slot->label[length] = '\0';
    slot->state = *snapshot;
    history->count += 1;
    return true;
}

bool history_pop(History *history, char *label, State *snapshot) {
    if (history->count <= 0) {
        return false;
    }
    history->count -= 1;
    Snapshot *slot = &history->entries[history->count];
    snprintf(label, 8, "%s", slot->label);
    *snapshot = slot->state;
    return true;
}

int history_depth(const History *history) {
    return history->count;
}
