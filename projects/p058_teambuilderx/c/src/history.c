#include "app.h"

void init_history(History *history) {
    history->count = 0;
}

void record_action(History *history, const Action *action) {
    if (history->count >= MAX_HISTORY) {
        int remaining = history->count - 1;
        memmove(&history->actions[0], &history->actions[1],
                (size_t)remaining * sizeof(Action));
        history->count = remaining;
    }
    history->actions[history->count] = *action;
    history->count += 1;
}

void restore_team(State *state, const Team *snapshot) {
    Team *team = find_team(state, snapshot->id);
    if (team == NULL) {
        if (state->team_count < MAX_TEAMS) {
            state->teams[state->team_count] = *snapshot;
            state->team_count += 1;
        }
        return;
    }
    *team = *snapshot;
}

void restore_player(State *state, const Player *snapshot, bool active) {
    Player *player = find_player_any(state, snapshot->id);
    if (player == NULL) {
        if (state->player_count < MAX_PLAYERS) {
            state->players[state->player_count] = *snapshot;
            state->players[state->player_count].active = active;
            state->player_count += 1;
        }
        return;
    }
    *player = *snapshot;
    player->active = active;
}

bool undo_one(State *state, History *history) {
    if (history->count == 0) {
        return false;
    }
    history->count -= 1;
    Action action = history->actions[history->count];
    if (action.kind == 1) {
        remove_team(state, action.team_a_id);
    } else if (action.kind == 2) {
        Player *player = find_player(state, action.player_id);
        if (player != NULL) {
            player->active = false;
        }
        restore_team(state, &action.team_a);
    } else if (action.kind == 3) {
        restore_team(state, &action.team_a);
        restore_player(state, &action.player, true);
    } else if (action.kind == 4) {
        restore_team(state, &action.team_a);
        restore_player(state, &action.player, true);
    } else if (action.kind == 5) {
        restore_team(state, &action.team_a);
        restore_team(state, &action.team_b);
    }
    return true;
}

void cmd_undo(State *state, History *history, const char *raw_steps) {
    long long steps = 0;
    if (!parse_long(raw_steps, &steps)) {
        print_error("SYNTAX");
        return;
    }
    if (steps < 1 || steps > MAX_HISTORY) {
        print_error("VALUE");
        return;
    }
    int reverted = 0;
    while (reverted < steps && history->count > 0) {
        undo_one(state, history);
        reverted += 1;
    }
    printf("OK UNDO %d %d\n", reverted, history->count);
}
