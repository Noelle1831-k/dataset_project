#include "app.h"

void dispatch(State *state, History *hist, char *tokens[], int count, int *stop) {
    if (count <= 0) {
        return;
    }
    if (text_is(tokens[0], "QUIT")) {
        *stop = 1;
        return;
    }
    if (text_is(tokens[0], "INIT")) {
        if (count != 2) {
            print_err("ARGS");
            return;
        }
        if (!valid_id(tokens[1])) {
            print_err("DOMAIN");
            return;
        }
        history_clear(hist);
        state_reset(state, tokens[1]);
        state->initialized = 1;
        printf("OK %s\n", tokens[1]);
        return;
    }
    if (!state->initialized) {
        print_err("NO_INIT");
        return;
    }
    int argc = count - 1;
    char **args = &tokens[1];
    if (text_is(tokens[0], "ADD_CAR")) {
        mutation_add_car(state, hist, args, argc);
        return;
    }
    if (text_is(tokens[0], "TUNE")) {
        mutation_tune(state, hist, args, argc);
        return;
    }
    if (text_is(tokens[0], "RACE")) {
        mutation_race(state, hist, args, argc);
        return;
    }
    if (text_is(tokens[0], "WEATHER")) {
        mutation_weather(state, hist, args, argc);
        return;
    }
    if (text_is(tokens[0], "UNDO")) {
        if (argc != 0) {
            print_err("ARGS");
            return;
        }
        if (!history_undo(hist, state)) {
            print_err("EMPTY_HISTORY");
            return;
        }
        printf("OK %d\n", history_depth(hist));
        return;
    }
    if (text_is(tokens[0], "RANK")) {
        if (argc != 0) {
            print_err("ARGS");
            return;
        }
        ranking_report(state);
        return;
    }
    if (text_is(tokens[0], "QUERY")) {
        query_command(state, args, argc);
        return;
    }
    if (text_is(tokens[0], "STATS")) {
        analytics_stats(state, args, argc);
        return;
    }
    print_err("SYNTAX");
}

int main(void) {
    char line[512];
    char *tokens[MAX_TOKENS];
    State state;
    History hist;
    state_reset(&state, "");
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count <= 0) {
            continue;
        }
        int stop = 0;
        dispatch(&state, &hist, tokens, count, &stop);
        if (stop) {
            break;
        }
    }
    history_clear(&hist);
    return 0;
}
