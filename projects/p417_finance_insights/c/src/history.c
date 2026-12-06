#include "app.h"

void history_init(ActionHistory *history) {
    history->depth = 0;
}

bool history_record_add(ActionHistory *history, int ident) {
    ActionEntry *entry;
    if (history->depth >= MAX_HISTORY) {
        return false;
    }
    entry = &history->actions[history->depth];
    strcpy(entry->kind, "ADD");
    entry->id = ident;
    entry->has_before = 0;
    memset(&entry->before, 0, sizeof(entry->before));
    history->depth += 1;
    return true;
}

bool history_record_change(ActionHistory *history, const char *kind, const Tx *before) {
    ActionEntry *entry;
    if (history->depth >= MAX_HISTORY) {
        return false;
    }
    entry = &history->actions[history->depth];
    strncpy(entry->kind, kind, sizeof(entry->kind) - 1);
    entry->kind[sizeof(entry->kind) - 1] = '\0';
    entry->id = before->id;
    entry->has_before = 1;
    entry->before = *before;
    history->depth += 1;
    return true;
}

bool history_undo(ActionHistory *history, ActionEntry *entry) {
    if (history->depth <= 0) {
        return false;
    }
    history->depth -= 1;
    *entry = history->actions[history->depth];
    return true;
}
