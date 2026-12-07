#include "app.h"

void history_clear(History *history) {
    history->depth = 0;
}

void history_push(History *history, const char *label, const Snapshot *snapshot) {
    if (history->depth >= HISTORY_LIMIT) {
        for (int index = 1; index < HISTORY_LIMIT; index += 1) {
            history->entries[index - 1] = history->entries[index];
        }
        history->depth = HISTORY_LIMIT - 1;
    }
    HistoryEntry *entry = &history->entries[history->depth];
    snprintf(entry->label, sizeof(entry->label), "%s", label);
    entry->snapshot = *snapshot;
    history->depth += 1;
}

bool history_undo(GameState *state, History *history, char *label, size_t cap) {
    if (history->depth == 0) {
        return false;
    }
    history->depth -= 1;
    HistoryEntry *entry = &history->entries[history->depth];
    state_restore(state, &entry->snapshot);
    snprintf(label, cap, "%s", entry->label);
    return true;
}

void cmd_undo(GameState *state, History *history, const ParsedCommand *command, char *out, size_t cap) {
    if (command->argc != 0) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    char label[16];
    if (!history_undo(state, history, label, sizeof(label))) {
        snprintf(out, cap, "ERR NO_UNDO");
        return;
    }
    snprintf(out, cap, "OK UNDO %s", label);
}
