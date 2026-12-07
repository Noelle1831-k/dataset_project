#include "app.h"

void record_action(State *state, const char *action, const Player *player,
                   long long previous_budget, long long previous_skill) {
    Action *entry;
    if (state->history_count >= MAX_HISTORY) {
        return;
    }
    entry = &state->history[state->history_count];
    copy_token(entry->action, action);
    entry->player = *player;
    entry->budget = previous_budget;
    entry->skill = previous_skill;
    state->history_count += 1;
}

void handle_undo(State *state, int argc, char **argv) {
    Action entry;
    Player *current;
    Player restored;
    int index;
    (void)argv;
    if (!state->initialized) {
        print_error("NO_INIT");
        return;
    }
    if (!has_arity(argc, 1)) {
        print_error("BAD_ARGS");
        return;
    }
    if (state->history_count == 0) {
        print_error("NO_HISTORY");
        return;
    }
    state->history_count -= 1;
    entry = state->history[state->history_count];
    if (strcmp(entry.action, "ADD") == 0) {
        index = find_player_index(state, entry.player.id);
        if (index < 0) {
            print_error("STATE_ERROR");
            return;
        }
        remove_at(state, index);
        state->budget = entry.budget;
    } else if (strcmp(entry.action, "SIGN") == 0) {
        current = find_player(state, entry.player.id);
        if (current == NULL) {
            print_error("STATE_ERROR");
            return;
        }
        current->signed_flag = 0;
        state->budget = entry.budget;
    } else if (strcmp(entry.action, "RELEASE") == 0) {
        if (find_player(state, entry.player.id) != NULL) {
            print_error("STATE_ERROR");
            return;
        }
        restored = clone_player(&entry.player);
        restored.signed_flag = 1;
        if (!add_player(state, &restored)) {
            print_error("STATE_ERROR");
            return;
        }
        state->budget = entry.budget;
    } else if (strcmp(entry.action, "TRAIN") == 0) {
        current = find_player(state, entry.player.id);
        if (current == NULL) {
            print_error("STATE_ERROR");
            return;
        }
        current->skill = entry.skill;
        state->budget = entry.budget;
    } else {
        print_error("STATE_ERROR");
        return;
    }
    printf("OK %s\n", entry.action);
}
