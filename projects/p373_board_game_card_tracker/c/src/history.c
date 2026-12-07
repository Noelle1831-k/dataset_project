#include "app.h"

void push_history(State *state, const char *kind, const Card *card, int had_before) {
    if (state->history_count >= MAX_HISTORY) {
        for (int index = 0; index + 1 < state->history_count; index += 1) {
            state->history[index] = state->history[index + 1];
        }
        state->history_count -= 1;
    }
    HistoryEntry *entry = &state->history[state->history_count];
    copy_string(entry->kind, KIND_LEN, kind);
    entry->id = card->id;
    entry->had_before = had_before;
    entry->card = *card;
    state->history_count += 1;
}

int undo_last(State *state, char *kind, int *id) {
    if (state->history_count == 0) {
        return 0;
    }
    HistoryEntry entry = state->history[state->history_count - 1];
    state->history_count -= 1;
    copy_string(kind, KIND_LEN, entry.kind);
    *id = entry.id;
    if (strcmp(entry.kind, "ADD") == 0) {
        delete_card(state, entry.id);
    } else {
        if (!put_card(state, &entry.card)) {
            return 0;
        }
    }
    return 1;
}
