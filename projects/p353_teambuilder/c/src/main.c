#include "app.h"

static void handle_init(State *state, char **args, int argc, char *out,
                        int cap) {
    if (argc != 1) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    int budget = 0;
    if (!parse_bounded(args[0], 0, MAX_BUDGET, &budget)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    state_reset(state, budget);
    out_append(out, cap, "OK INIT budget=%d", budget);
}

static void handle_top(State *state, char **args, int argc, char *out,
                       int cap) {
    if (argc != 1) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    int limit = 0;
    if (!parse_bounded(args[0], 1, CAPACITY, &limit)) {
        out_append(out, cap, "ERR RANGE");
        return;
    }
    rank_lines(state, limit, out, cap);
}

static void handle_state(State *state, char **args, int argc, char *out,
                         int cap) {
    if (argc < 1) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    const char *sub = args[0];
    if (strcmp(sub, "LIST") == 0) {
        list_lines(state, args + 1, argc - 1, out, cap);
        return;
    }
    if (strcmp(sub, "SHOW") == 0) {
        show_lines(state, args + 1, argc - 1, out, cap);
        return;
    }
    if (strcmp(sub, "STATS") == 0) {
        if (argc != 1) {
            out_append(out, cap, "ERR SYNTAX");
            return;
        }
        stats_line(state, out, cap);
        return;
    }
    if (strcmp(sub, "HISTORY") == 0) {
        if (argc != 1) {
            out_append(out, cap, "ERR SYNTAX");
            return;
        }
        history_lines(state, out, cap);
        return;
    }
    if (strcmp(sub, "TOP") == 0) {
        handle_top(state, args + 1, argc - 1, out, cap);
        return;
    }
    out_append(out, cap, "ERR SYNTAX");
}

static void handle_undo(State *state, char **args, int argc, char *out,
                        int cap) {
    (void)args;
    if (argc != 0) {
        out_append(out, cap, "ERR SYNTAX");
        return;
    }
    char cmd[CMD_CAP];
    char arg[ARG_CAP];
    if (!history_undo(state, cmd, arg)) {
        out_append(out, cap, "ERR UNDO");
        return;
    }
    out_append(out, cap, "OK UNDO %s %s", cmd, arg);
}

static void dispatch(State *state, char **tokens, int argc, char *out,
                     int cap) {
    const char *cmd = tokens[0];
    char **args = tokens + 1;
    int nargs = argc - 1;
    if (strcmp(cmd, "INIT") == 0) {
        handle_init(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "STATE") == 0) {
        handle_state(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "SCOUT") == 0) {
        cmd_scout(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "TRAIN") == 0) {
        cmd_train(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "CUT") == 0) {
        cmd_cut(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "MATCH") == 0) {
        cmd_match(state, args, nargs, out, cap);
        return;
    }
    out_append(out, cap, "ERR SYNTAX");
}

int main(void) {
    static State state;
    static char out[65536];
    char line[512];
    state_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        out[0] = '\0';
        dispatch(&state, tokens, count, out, (int)sizeof(out));
        if (out[0] != '\0') {
            fputs(out, stdout);
        }
    }
    return 0;
}
