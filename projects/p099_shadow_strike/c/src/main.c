#include "app.h"

static int dispatch(GameState *state, History *history, char tokens[][MAX_TOKEN],
                    int count, char *out) {
    char command[MAX_TOKEN];
    upper_copy(tokens[0], command, MAX_TOKEN);
    if (strcmp(command, "INIT") == 0) {
        if (count != 1) {
            set_error(out, "ARGS");
            return 0;
        }
        store_init(state);
        history_reset(history);
        snprintf(out, OUT_SIZE, "OK INIT");
        return 0;
    }
    if (strcmp(command, "ADD") == 0) {
        if (count != 5) {
            set_error(out, "ARGS");
            return 0;
        }
        if (!valid_name(tokens[1]) || !valid_name(tokens[2])) {
            set_error(out, "BAD_ID");
            return 0;
        }
        int difficulty;
        int value;
        if (!bounded_token(tokens[3], 1, 100, &difficulty, out)) {
            return 0;
        }
        if (!bounded_token(tokens[4], 0, 10000, &value, out)) {
            return 0;
        }
        command_add(state, history, tokens[1], tokens[2], difficulty, value, out);
        return 0;
    }
    if (strcmp(command, "UPDATE") == 0) {
        if (count != 4) {
            set_error(out, "ARGS");
            return 0;
        }
        if (!valid_name(tokens[1])) {
            set_error(out, "BAD_ID");
            return 0;
        }
        command_update(state, history, tokens[1], tokens[2], tokens[3], out);
        return 0;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (count != 2) {
            set_error(out, "ARGS");
            return 0;
        }
        if (!valid_name(tokens[1])) {
            set_error(out, "BAD_ID");
            return 0;
        }
        command_remove(state, history, tokens[1], out);
        return 0;
    }
    if (strcmp(command, "STRIKE") == 0) {
        if (count != 4) {
            set_error(out, "ARGS");
            return 0;
        }
        if (!valid_name(tokens[1])) {
            set_error(out, "BAD_ID");
            return 0;
        }
        int power;
        int stealth;
        if (!bounded_token(tokens[2], 1, 100, &power, out)) {
            return 0;
        }
        if (!bounded_token(tokens[3], 0, 100, &stealth, out)) {
            return 0;
        }
        command_strike(state, history, tokens[1], power, stealth, out);
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            set_error(out, "ARGS");
            return 0;
        }
        if (!history_undo(history, state)) {
            set_error(out, "NO_HISTORY");
            return 0;
        }
        snprintf(out, OUT_SIZE, "OK UNDO %d", history->count);
        return 0;
    }
    if (strcmp(command, "QUERY") == 0) {
        if (count != 4) {
            set_error(out, "ARGS");
            return 0;
        }
        if (strcmp(tokens[1], "-") != 0 && !valid_name(tokens[1])) {
            set_error(out, "BAD_ID");
            return 0;
        }
        char status[MAX_TOKEN];
        lower_copy(tokens[2], status, MAX_TOKEN);
        if (strcmp(status, "-") != 0 && strcmp(status, "active") != 0 &&
            strcmp(status, "down") != 0) {
            set_error(out, "BAD_FIELD");
            return 0;
        }
        int minimum;
        if (!bounded_token(tokens[3], 0, 10000, &minimum, out)) {
            return 0;
        }
        run_query(state, tokens[1], status, minimum, out);
        return 0;
    }
    if (strcmp(command, "RANK") == 0) {
        if (count != 2) {
            set_error(out, "ARGS");
            return 0;
        }
        int limit;
        if (!bounded_token(tokens[1], 1, 100, &limit, out)) {
            return 0;
        }
        run_rank(state, limit, out);
        return 0;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            set_error(out, "ARGS");
            return 0;
        }
        stats_line(state, out);
        return 0;
    }
    if (strcmp(command, "QUIT") == 0) {
        if (count != 1) {
            set_error(out, "ARGS");
            return 0;
        }
        snprintf(out, OUT_SIZE, "OK QUIT");
        return 1;
    }
    set_error(out, "BAD_CMD");
    return 0;
}

int main(void) {
    static GameState state;
    static History history;
    static char line[MAX_LINE];
    static char tokens[MAX_TOKENS][MAX_TOKEN];
    static char output[OUT_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        int quit = dispatch(&state, &history, tokens, count, output);
        printf("%s\n", output);
        if (quit) {
            break;
        }
    }
    return 0;
}
