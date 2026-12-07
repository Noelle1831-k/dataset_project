#include "app.h"

void handle_state(State *state, const TokenList *args) {
    if (!state->active) {
        printf("ERR STATE\n");
        return;
    }
    if (args->count != 0) {
        printf("ERR STATE_ARGS\n");
        return;
    }
    printf("OK STATE home=%d away=%d tick=%d events=%d undone=%d period=%d\n",
           team_score(state, SIDE_HOME), team_score(state, SIDE_AWAY), state->tick, state->event_count,
           state->undone, state->period);
}

void dispatch(State *state, const TokenList *tokens) {
    char verb[TOKEN_CAP];
    TokenList rest;
    upper_copy(verb, tokens->items[0], TOKEN_CAP);
    int index = 1;
    rest.count = 0;
    while (index < tokens->count && rest.count < MAX_TOKENS) {
        strcpy(rest.items[rest.count], tokens->items[index]);
        rest.count += 1;
        index += 1;
    }
    if (strcmp(verb, "INIT") == 0) {
        handle_init(state, &rest);
        return;
    }
    if (strcmp(verb, "TEAM") == 0) {
        handle_team(state, &rest);
        return;
    }
    if (strcmp(verb, "SCORE") == 0) {
        handle_score(state, &rest);
        return;
    }
    if (strcmp(verb, "UNDO") == 0) {
        handle_undo(state, &rest);
        return;
    }
    if (strcmp(verb, "QUERY") == 0) {
        handle_query(state, tokens);
        return;
    }
    if (strcmp(verb, "RANK") == 0) {
        handle_rank(state, &rest);
        return;
    }
    if (strcmp(verb, "STATS") == 0) {
        handle_stats(state, &rest);
        return;
    }
    if (strcmp(verb, "STATE") == 0) {
        handle_state(state, &rest);
        return;
    }
    printf("ERR CMD\n");
}

void run_stream(void) {
    State state;
    char line[4096];
    state_new(&state);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        TokenList tokens;
        tokenize_line(line, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        char verb[TOKEN_CAP];
        upper_copy(verb, tokens.items[0], TOKEN_CAP);
        if (strcmp(verb, "QUIT") == 0) {
            return;
        }
        dispatch(&state, &tokens);
    }
}

int main(void) {
    run_stream();
    return 0;
}
