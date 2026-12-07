#include "app.h"

void init_history(History *history) {
    history->start = 0;
    history->count = 0;
}

void clear_history(History *history) {
    history->start = 0;
    history->count = 0;
}

void record_action(History *history, const char *label, const State *saved) {
    int slot = 0;
    if (history->count < HISTORY_LIMIT) {
        slot = (history->start + history->count) % HISTORY_LIMIT;
        history->count += 1;
    } else {
        slot = history->start;
        history->start = (history->start + 1) % HISTORY_LIMIT;
    }
    HistoryEntry *entry = &history->entries[slot];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    copy_state(&entry->saved, saved);
}

int history_depth(const History *history) {
    return history->count;
}

void history_last(const History *history, char *out, size_t cap) {
    if (history->count == 0) {
        snprintf(out, cap, "%s", "-");
        return;
    }
    int slot = (history->start + history->count - 1) % HISTORY_LIMIT;
    snprintf(out, cap, "%s", history->entries[slot].label);
}

void undo_action(History *history, State *state, Lines *out) {
    lines_reset(out);
    if (history->count == 0) {
        lines_push(out, "ERR NO_HISTORY");
        return;
    }
    int slot = (history->start + history->count - 1) % HISTORY_LIMIT;
    copy_state(state, &history->entries[slot].saved);
    history->count -= 1;
    char label[16];
    snprintf(label, sizeof(label), "%s", history->entries[slot].label);
    snprintf(out->lines[0], LINE_LEN, "OK UNDO %s", label);
    out->count = 1;
}
