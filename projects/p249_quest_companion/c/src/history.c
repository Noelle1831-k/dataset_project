#include "app.h"

void record_action(State *state, const char *kind, int quest_id, int index) {
    if (state->history_count >= MAX_HISTORY) {
        for (int i = 0; i + 1 < state->history_count; i += 1) {
            state->history[i] = state->history[i + 1];
        }
        state->history_count -= 1;
    }
    Action *entry = &state->history[state->history_count];
    snprintf(entry->kind, sizeof(entry->kind), "%s", kind);
    entry->id = quest_id;
    entry->index = index;
    state->history_count += 1;
}

int undo_action(State *state, Action *entry) {
    if (state->history_count <= 0) {
        return 0;
    }
    state->history_count -= 1;
    *entry = state->history[state->history_count];
    Quest *quest = find_quest(state, entry->id);
    if (strcmp(entry->kind, "QUEST") == 0) {
        remove_quest(state, entry->id);
    } else if (strcmp(entry->kind, "OBJ") == 0) {
        if (quest != NULL) {
            remove_objective(quest);
        }
    } else if (strcmp(entry->kind, "DO") == 0) {
        if (quest != NULL) {
            Objective *objective = find_objective(quest, entry->index);
            if (objective != NULL) {
                objective->done = 0;
            }
        }
    }
    return 1;
}
