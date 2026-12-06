#include "app.h"

static char result[64];

void record_action(App *state, const char *action, const Item *before) {
    if (state->undo_count >= MAX_UNDO) {
        int tail = state->undo_count - 1;
        if (tail > 0) {
            memmove(&state->undo[0], &state->undo[1],
                    (size_t)tail * sizeof(UndoEntry));
        }
        state->undo_count = tail;
    }
    UndoEntry *entry = &state->undo[state->undo_count];
    strncpy(entry->action, action, sizeof(entry->action) - 1);
    entry->action[sizeof(entry->action) - 1] = '\0';
    entry->before = *before;
    state->undo_count += 1;
}

int can_undo(App *state) {
    return state->undo_count > 0;
}

char *undo_command(App *state) {
    if (!can_undo(state)) {
        return "ERR UNDO";
    }
    UndoEntry entry = state->undo[state->undo_count - 1];
    state->undo_count -= 1;
    if (strcmp(entry.action, "ADD") == 0) {
        remove_item(state, entry.before.id);
    } else if (strcmp(entry.action, "UPDATE") == 0) {
        Item *item = find_item(state, entry.before.id);
        if (item != NULL) {
            *item = entry.before;
        }
    } else {
        insert_item(state, &entry.before);
    }
    snprintf(result, sizeof(result), "OK UNDO %s", entry.action);
    return result;
}
