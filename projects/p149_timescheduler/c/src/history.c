#include "app.h"

void record_history(State *state, const char *command) {
    if (state->history_count >= HISTORY_LIMIT) {
        free(state->history[0].tasks);
        memmove(&state->history[0], &state->history[1],
                sizeof(HistoryEntry) * (size_t)(HISTORY_LIMIT - 1));
        state->history_count -= 1;
    }
    HistoryEntry *entry = &state->history[state->history_count];
    strncpy(entry->command, command, sizeof(entry->command) - 1);
    entry->command[sizeof(entry->command) - 1] = '\0';
    entry->task_count = snapshot_tasks(state, &entry->tasks);
    entry->last_start = state->last_start;
    entry->last_end = state->last_end;
    entry->last_used = state->last_used;
    entry->has_plan = state->has_plan;
    state->history_count += 1;
}

bool undo_history(State *state, char *command, size_t capacity) {
    if (state->history_count == 0) {
        return false;
    }
    state->history_count -= 1;
    HistoryEntry entry = state->history[state->history_count];
    restore_state(state, &entry);
    if (capacity > 0) {
        strncpy(command, entry.command, capacity - 1);
        command[capacity - 1] = '\0';
    }
    free(entry.tasks);
    state->history[state->history_count].tasks = NULL;
    return true;
}
