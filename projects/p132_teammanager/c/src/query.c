#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Player *a = (const Player *)left;
    const Player *b = (const Player *)right;
    return strcmp(a->id, b->id);
}

void render_player(const Player *player, char *buffer, size_t size) {
    snprintf(buffer, size, "PLAYER %s %s %d %d %d %d", player->id, player->role,
             player->skill, player->fatigue, player->salary, player_power(player));
}

static void emit_sorted(Player *arr, int count, Out *out) {
    char line[OUT_LEN];
    int i;
    qsort(arr, (size_t)count, sizeof(Player), compare_id);
    for (i = 0; i < count; i += 1) {
        render_player(&arr[i], line, sizeof(line));
        out_push(out, line);
    }
    out_pushf(out, "END %d", count);
}

void listing(const TeamState *state, Out *out) {
    Player arr[MAX_PLAYERS];
    int i;
    for (i = 0; i < state->player_count; i += 1) {
        arr[i] = state->players[i];
    }
    emit_sorted(arr, state->player_count, out);
}

void cmd_query(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    Player picked[MAX_PLAYERS];
    char role[4] = {0};
    int floor = 0;
    int limit = 0;
    int i;
    int used = 0;
    if (count == 2 && strcmp(tokens[1], "all") == 0) {
        listing(state, out);
        return;
    }
    if (count == 3 && strcmp(tokens[1], "role") == 0) {
        if (!parse_role(tokens[2], role)) {
            out_push(out, "ERR ARG");
            return;
        }
        for (i = 0; i < state->player_count; i += 1) {
            if (strcmp(state->players[i].role, role) == 0) {
                picked[used] = state->players[i];
                used += 1;
            }
        }
        emit_sorted(picked, used, out);
        return;
    }
    if (count == 3 && strcmp(tokens[1], "min") == 0) {
        if (!parse_int_arg(tokens[2], 0, 99, &floor)) {
            out_push(out, "ERR ARG");
            return;
        }
        for (i = 0; i < state->player_count; i += 1) {
            if (state->players[i].skill >= floor) {
                picked[used] = state->players[i];
                used += 1;
            }
        }
        emit_sorted(picked, used, out);
        return;
    }
    if (count == 3 && strcmp(tokens[1], "top") == 0) {
        if (!parse_int_arg(tokens[2], 1, 30, &limit)) {
            out_push(out, "ERR ARG");
            return;
        }
        ranking_view(state, limit, out);
        return;
    }
    out_push(out, "ERR ARG");
}

void cmd_state(TeamState *state, char tokens[][TOKEN_LEN], int count, Out *out) {
    (void)tokens;
    if (!arity(count, 1)) {
        out_push(out, "ERR ARG");
        return;
    }
    out_pushf(out, "STATE tick=%d budget=%d roster=%d/%d points=%d", state->tick,
              state->budget, state->player_count, state->roster_limit,
              state->points);
    out_pushf(out, "STATE record w=%d d=%d l=%d matches=%d", state->wins,
              state->draws, state->losses, state->matches);
    listing(state, out);
}
