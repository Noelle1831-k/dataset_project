#include "app.h"

static void handle_init(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    int maxhp = 0;
    int atk = 0;
    int def = 0;
    int potions = 0;
    if (nargs != 4) {
        snprintf(out, cap, "ERR BAD_CMD");
        return;
    }
    if (!in_range(args[0], 1, 9999, &maxhp)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (!in_range(args[1], 1, 999, &atk)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (!in_range(args[2], 0, 999, &def)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (!in_range(args[3], 0, 99, &potions)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    state_reset(state, maxhp, atk, def, potions);
    snprintf(out, cap, "OK INIT hp=%d atk=%d def=%d potions=%d", maxhp, atk, def, potions);
}

static void handle_undo(State *state, char args[][MAX_TOKEN_LEN], int nargs, char *out, size_t cap) {
    int steps = 1;
    int actual;
    if (!state->has_hero) {
        snprintf(out, cap, "ERR NO_INIT");
        return;
    }
    if (nargs > 1) {
        snprintf(out, cap, "ERR BAD_CMD");
        return;
    }
    if (nargs == 1 && !in_range(args[0], 1, 1000, &steps)) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    actual = history_undo(state, steps);
    if (actual == 0) {
        snprintf(out, cap, "ERR NO_UNDO");
        return;
    }
    snprintf(out, cap, "OK UNDO %d undoable=%d", actual, history_depth(state));
}

static void dispatch(State *state, const char *command, char args[][MAX_TOKEN_LEN],
                     int nargs, char *out, size_t cap) {
    if (strcmp(command, "INIT") == 0) {
        handle_init(state, args, nargs, out, cap);
    } else if (strcmp(command, "ROOM") == 0) {
        run_room(state, args, nargs, out, cap);
    } else if (strcmp(command, "MOVE") == 0) {
        if (!state->has_hero) {
            snprintf(out, cap, "ERR NO_INIT");
        } else {
            move_hero(state, args, nargs, out, cap);
        }
    } else if (strcmp(command, "FIGHT") == 0) {
        if (!state->has_hero) {
            snprintf(out, cap, "ERR NO_INIT");
        } else {
            fight(state, args, nargs, out, cap);
        }
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(state, args, nargs, out, cap);
    } else if (strcmp(command, "QUERY") == 0) {
        run_query(state, args, nargs, out, cap);
    } else if (strcmp(command, "STATS") == 0) {
        if (!state->has_hero) {
            snprintf(out, cap, "ERR NO_INIT");
        } else if (nargs != 0) {
            snprintf(out, cap, "ERR BAD_CMD");
        } else {
            stats_line(state, out, cap);
        }
    } else {
        snprintf(out, cap, "ERR BAD_CMD");
    }
}

int main(void) {
    static State state;
    static Snapshot history_pool[MAX_HISTORY];
    static char out[OUT_CAP];
    char line[1024];
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    char command[MAX_TOKEN_LEN];
    int ntok;
    state_init(&state);
    state.history = history_pool;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ntok = split_tokens(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        upper_copy(tokens[0], command, sizeof(command));
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&state, command, &tokens[1], ntok - 1, out, sizeof(out));
        printf("%s\n", out);
    }
    return 0;
}
