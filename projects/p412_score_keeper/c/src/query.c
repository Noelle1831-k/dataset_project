#include "app.h"

void query_team_score(const State *state, const char *name) {
    int side = side_for_name(state, name);
    if (side < 0) {
        printf("ERR QUERY_TEAM\n");
        return;
    }
    printf("OK QUERY team=%s score=%d events=%d\n", team_name(state, side), team_score(state, side),
           team_events(state, side));
}

void query_last(const State *state) {
    const Event *event = last_event(state);
    if (event == NULL) {
        printf("OK QUERY none\n");
        return;
    }
    printf("OK QUERY team=%s points=%d tick=%d seq=%d\n", team_name(state, event->side),
           event->points, event->tick, event->seq);
}

void query_range(const State *state, const TokenList *args) {
    if (args->count < 3) {
        printf("ERR QUERY_ARGS\n");
        return;
    }
    int low = 0;
    int high = 0;
    bool ok_low = parse_bounded(args->items[1], 0, state->period, &low);
    bool ok_high = parse_bounded(args->items[2], 0, state->period, &high);
    if (!ok_low || !ok_high || low > high) {
        printf("ERR QUERY_RANGE\n");
        return;
    }
    int hits = 0;
    int total = 0;
    int index = 0;
    while (index < state->event_count) {
        const Event *event = &state->events[index];
        index += 1;
        if (event->tick < low || event->tick > high) {
            continue;
        }
        hits += 1;
        total += event->points;
    }
    printf("OK QUERY n=%d pts=%d\n", hits, total);
    index = 0;
    while (index < state->event_count) {
        const Event *event = &state->events[index];
        index += 1;
        if (event->tick < low || event->tick > high) {
            continue;
        }
        printf("EV %d %s %d %d\n", event->seq, team_name(state, event->side), event->points, event->tick);
    }
}

void query_total(const State *state) {
    int home = team_score(state, SIDE_HOME);
    int away = team_score(state, SIDE_AWAY);
    printf("OK QUERY home=%d away=%d diff=%d\n", home, away, home - away);
}

void handle_query(State *state, const TokenList *tokens) {
    if (!state->active) {
        printf("ERR STATE\n");
        return;
    }
    if (tokens->count < 2) {
        printf("ERR QUERY_ARGS\n");
        return;
    }
    char what[TOKEN_CAP];
    upper_copy(what, tokens->items[1], TOKEN_CAP);
    int rest = tokens->count - 2;
    if (strcmp(what, "SCORE") == 0) {
        if (rest != 1) {
            printf("ERR QUERY_ARGS\n");
            return;
        }
        query_team_score(state, tokens->items[2]);
        return;
    }
    if (strcmp(what, "LAST") == 0) {
        if (rest != 0) {
            printf("ERR QUERY_ARGS\n");
            return;
        }
        query_last(state);
        return;
    }
    if (strcmp(what, "RANGE") == 0) {
        query_range(state, tokens);
        return;
    }
    if (strcmp(what, "TOTAL") == 0) {
        if (rest != 0) {
            printf("ERR QUERY_ARGS\n");
            return;
        }
        query_total(state);
        return;
    }
    printf("ERR QUERY_ARGS\n");
}
