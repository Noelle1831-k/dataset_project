#include "app.h"

void history_init(State *state) {
    memset(&state->history, 0, sizeof(History));
}

void history_clear(State *state) {
    History *history = &state->history;
    for (int index = 0; index < history->len; index++) {
        free(history->entries[index].nbrs);
        history->entries[index].nbrs = NULL;
    }
    history->len = 0;
}

void history_record(State *state, const HistEntry *entry) {
    History *history = &state->history;
    if (history->len == HISTORY_LIMIT) {
        free(history->entries[0].nbrs);
        for (int index = 1; index < history->len; index++) {
            history->entries[index - 1] = history->entries[index];
        }
        history->len -= 1;
    }
    history->entries[history->len] = *entry;
    history->len += 1;
}

const char *undo_last(State *state) {
    History *history = &state->history;
    if (history->len == 0) {
        return NULL;
    }
    history->len -= 1;
    HistEntry *entry = &history->entries[history->len];
    const char *action = "UNKNOWN";
    if (entry->act == ACT_ADD) {
        remove_note_raw(state, entry->id);
        action = "ADD";
    } else if (entry->act == ACT_EDIT) {
        Note *note = note_by_id(state, entry->id);
        if (note != NULL) {
            *note = entry->note;
            note->alive = true;
        }
        action = "EDIT";
    } else if (entry->act == ACT_REMOVE) {
        Note *restored = add_note_raw(state, &entry->note);
        (void)restored;
        for (int index = 0; index < entry->nbr_count; index++) {
            if (has_note(state, entry->nbrs[index])) {
                set_link_raw(state, entry->id, entry->nbrs[index], 1);
            }
        }
        action = "REMOVE";
    } else if (entry->act == ACT_LINK) {
        set_link_raw(state, entry->id, entry->other, entry->prev);
        action = "LINK";
    }
    free(entry->nbrs);
    entry->nbrs = NULL;
    return action;
}
