#include "app.h"

int parse_side(const char *text) {
    char folded[NAME_CAP];
    upper_copy(folded, text, NAME_CAP);
    if (strcmp(folded, "HOME") == 0) {
        return SIDE_HOME;
    }
    if (strcmp(folded, "AWAY") == 0) {
        return SIDE_AWAY;
    }
    return -1;
}

void handle_init(State *state, const TokenList *args) {
    if (args->count != 3) {
        printf("ERR INIT_ARGS\n");
        return;
    }
    if (state->active) {
        printf("ERR STATE\n");
        return;
    }
    int period = 0;
    bool ok_period = parse_bounded(args->items[2], 1, 100000, &period);
    if (!valid_name(args->items[0]) || !valid_name(args->items[1]) || !ok_period) {
        printf("ERR INIT_RANGE\n");
        return;
    }
    if (same_name(args->items[0], args->items[1])) {
        printf("ERR INIT_RANGE\n");
        return;
    }
    state_activate(state, args->items[0], args->items[1], period);
    printf("OK MATCH home=%s away=%s period=%d\n", args->items[0], args->items[1], period);
}

void handle_team(State *state, const TokenList *args) {
    if (args->count < 2) {
        printf("ERR TEAM_ARGS\n");
        return;
    }
    if (!state->active) {
        printf("ERR STATE\n");
        return;
    }
    int side = parse_side(args->items[0]);
    if (side < 0) {
        printf("ERR TEAM_ARGS\n");
        return;
    }
    if (!valid_name(args->items[1])) {
        printf("ERR TEAM_RANGE\n");
        return;
    }
    const char *other = team_name(state, 1 - side);
    if (same_name(args->items[1], other)) {
        printf("ERR TEAM_DUP\n");
        return;
    }
    rename_team(state, side, args->items[1]);
    printf("OK TEAM side=%s name=%s\n", side == SIDE_HOME ? "HOME" : "AWAY", args->items[1]);
}

void handle_score(State *state, const TokenList *args) {
    if (args->count < 3) {
        printf("ERR SCORE_ARGS\n");
        return;
    }
    if (!state->active) {
        printf("ERR STATE\n");
        return;
    }
    int side = side_for_name(state, args->items[0]);
    if (side < 0) {
        printf("ERR SCORE_TEAM\n");
        return;
    }
    int points = 0;
    if (!parse_bounded(args->items[1], 0, 1000, &points)) {
        printf("ERR SCORE_POINTS\n");
        return;
    }
    int tick = 0;
    if (!parse_bounded(args->items[2], 0, state->period, &tick) || tick <= state->tick) {
        printf("ERR SCORE_TICK\n");
        return;
    }
    Event event = append_event(state, side, points, tick);
    printf("OK SCORE seq=%d team=%s total=%d tick=%d\n", event.seq, team_name(state, side),
           team_score(state, side), tick);
}
