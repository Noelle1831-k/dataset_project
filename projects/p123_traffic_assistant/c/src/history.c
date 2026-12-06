#include "app.h"

void history_record(State *state, const char *kind, const char *id, const Road *before) {
    HistoryEntry *entry;
    if (state->history_count >= MAX_HISTORY) {
        memmove(&state->history[0], &state->history[1],
                (size_t)(MAX_HISTORY - 1) * sizeof(HistoryEntry));
        state->history_count = MAX_HISTORY - 1;
    }
    entry = &state->history[state->history_count];
    memset(entry, 0, sizeof(HistoryEntry));
    strncpy(entry->kind, kind, sizeof(entry->kind) - 1);
    strncpy(entry->id, id, MAX_ID);
    if (before != NULL) {
        entry->has_before = 1;
        entry->before = *before;
    }
    state->history_count += 1;
}

void command_undo(State *state, int argc, char **args, Output *out) {
    HistoryEntry entry;
    (void)args;
    if (argc != 0) {
        output_add(out, "ERR ARGS");
        return;
    }
    if (state->history_count == 0) {
        output_add(out, "ERR NO_UNDO");
        return;
    }
    state->history_count -= 1;
    entry = state->history[state->history_count];
    if (strcmp(entry.kind, "ROAD") == 0) {
        road_remove(state, entry.id);
    } else if (entry.has_before) {
        road_store(state, &entry.before);
    }
    output_format(out, "OK UNDO %s %s", entry.kind, entry.id);
}
