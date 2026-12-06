#include "app.h"

static void dispatch_report(State *state, char **args, int argc, Out *out) {
    const char *mode;
    char **rest;
    int rest_count;
    if (!state->initialized) {
        out_add(out, "ERR NOINIT");
        return;
    }
    if (argc == 0) {
        out_add(out, "ERR ARGS");
        return;
    }
    mode = args[0];
    rest = args + 1;
    rest_count = argc - 1;
    if (strcmp(mode, "LIST") == 0) {
        report_list(state, rest, rest_count, out);
        return;
    }
    if (strcmp(mode, "RANK") == 0) {
        report_rank(state, rest, rest_count, out);
        return;
    }
    if (strcmp(mode, "STATS") == 0) {
        if (rest_count != 0) {
            out_add(out, "ERR ARGS");
            return;
        }
        report_stats(state, out);
        return;
    }
    if (strcmp(mode, "GOALS") == 0) {
        if (rest_count != 0) {
            out_add(out, "ERR ARGS");
            return;
        }
        report_goals(state, out);
        return;
    }
    if (strcmp(mode, "REC") == 0) {
        if (rest_count != 0) {
            out_add(out, "ERR ARGS");
            return;
        }
        report_rec(state, out);
        return;
    }
    out_add(out, "ERR MODE");
}

static void dispatch(State *state, History *history, char **tokens, int argc, Out *out) {
    const char *verb = tokens[0];
    char **args = tokens + 1;
    int arg_count = argc - 1;
    if (strcmp(verb, "SETUP") == 0) {
        cmd_setup(state, args, arg_count, out);
    } else if (strcmp(verb, "ADD") == 0) {
        cmd_add(state, history, args, arg_count, out);
    } else if (strcmp(verb, "UPD") == 0) {
        cmd_upd(state, history, args, arg_count, out);
    } else if (strcmp(verb, "DEL") == 0) {
        cmd_del(state, history, args, arg_count, out);
    } else if (strcmp(verb, "BUDGET") == 0) {
        cmd_budget(state, history, args, arg_count, out);
    } else if (strcmp(verb, "GOAL") == 0) {
        cmd_goal(state, history, args, arg_count, out);
    } else if (strcmp(verb, "SAVE") == 0) {
        cmd_save(state, history, args, arg_count, out);
    } else if (strcmp(verb, "UNDO") == 0) {
        cmd_undo(state, history, args, arg_count, out);
    } else if (strcmp(verb, "REPORT") == 0) {
        dispatch_report(state, args, arg_count, out);
    } else {
        out_add(out, "ERR UNKNOWN");
    }
}

int main(void) {
    State state;
    History history;
    Out out;
    char *line;
    state_init(&state);
    history_init(&history);
    out_init(&out);
    while ((line = read_line(stdin)) != NULL) {
        char *tokens[32];
        int argc = tokenize(line, tokens, 32);
        if (argc == 0) {
            free(line);
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            free(line);
            break;
        }
        dispatch(&state, &history, tokens, argc, &out);
        for (int i = 0; i < out.count; i++) {
            fputs(out.lines[i], stdout);
            fputc('\n', stdout);
        }
        out_clear(&out);
        free(line);
    }
    out_clear(&out);
    free(out.lines);
    history_free(&history);
    state_free(&state);
    return 0;
}
