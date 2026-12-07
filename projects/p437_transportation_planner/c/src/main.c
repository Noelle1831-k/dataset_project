#include "app.h"

static void handle_plan(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
                        char *out, int cap) {
    long long max_min = 0;
    long long budget = 0;
    int s1;
    int s2;
    if (argc != 4) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (!is_code(tokens[0]) || !is_code(tokens[1])) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    s1 = parse_bounded(tokens[2], 0, PLAN_LIMIT, &max_min);
    s2 = parse_bounded(tokens[3], 0, PLAN_LIMIT, &budget);
    if (s1 == 1 || s2 == 1) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (s1 == 2 || s2 == 2) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    plan_trip(state, tokens[0], tokens[1], max_min, budget, out, cap);
}

static void handle_rank(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
                        char *out, int cap) {
    char token[16];
    const char *mode;
    long long limit = 0;
    int status;
    if (argc != 2) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    upper_copy(tokens[0], token, 16);
    mode = strcmp(token, "ALL") == 0 ? "ALL" : parse_mode(tokens[0]);
    if (mode == NULL) {
        snprintf(out, (size_t)cap, "ERR MODE");
        return;
    }
    status = parse_bounded(tokens[1], 0, PLAN_LIMIT, &limit);
    if (status == 1) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    if (status == 2) {
        snprintf(out, (size_t)cap, "ERR RANGE");
        return;
    }
    rank_command(state, mode, limit, out, cap);
}

static void handle_stats(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
                         char *out, int cap) {
    char token[8];
    const char *mode;
    if (argc != 1) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    upper_copy(tokens[0], token, 8);
    mode = strcmp(token, "ALL") == 0 ? "ALL" : parse_mode(tokens[0]);
    if (mode == NULL) {
        snprintf(out, (size_t)cap, "ERR MODE");
        return;
    }
    stats_command(state, mode, out, cap);
}

static void handle_undo(Store *state, int argc, char *out, int cap) {
    if (argc != 0) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    undo(state, out, cap);
}

static void handle_hist(Store *state, int argc, char *out, int cap) {
    if (argc != 0) {
        snprintf(out, (size_t)cap, "ERR ARG");
        return;
    }
    history_describe(&state->history, out, cap);
}

static void dispatch(Store *state, char tokens[MAX_TOKENS][MAX_TOKEN_LEN], int argc,
                     char *out, int cap) {
    char cmd[8];
    char (*args)[MAX_TOKEN_LEN] = tokens + 1;
    int nargs = argc > 0 ? argc - 1 : 0;
    upper_copy(tokens[0], cmd, 8);
    if (strcmp(cmd, "ADD") == 0) {
        add_route(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "UPD") == 0) {
        update_route(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        delete_route(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "PLAN") == 0) {
        handle_plan(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "RANK") == 0) {
        handle_rank(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        handle_stats(state, args, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(state, nargs, out, cap);
        return;
    }
    if (strcmp(cmd, "HIST") == 0) {
        handle_hist(state, nargs, out, cap);
        return;
    }
    snprintf(out, (size_t)cap, "ERR CMD");
}

int main(void) {
    Store *state;
    char tokens[MAX_TOKENS][MAX_TOKEN_LEN];
    char line[8192];
    char out[16384];
    char cmd[8];
    state = (Store *)malloc(sizeof(Store));
    if (state == NULL) {
        printf("ERR MEM\n");
        return 1;
    }
    store_init(state);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int argc = split_line(line, tokens);
        if (argc == 0) {
            continue;
        }
        upper_copy(tokens[0], cmd, 8);
        if (strcmp(cmd, "QUIT") == 0) {
            break;
        }
        dispatch(state, tokens, argc, out, (int)sizeof(out));
        printf("%s\n", out);
    }
    free(state);
    return 0;
}
