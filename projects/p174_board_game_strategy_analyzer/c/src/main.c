#include "app.h"

static Store g_store;
static History g_history;
static Output g_out;

static void handle_init(char tokens[][TOKEN_MAX], int argc, Output *out) {
    char buf[OUT_LEN];
    if (argc != 2) {
        out_push(out, "ERR ARG");
        return;
    }
    int lanes = 0;
    int capacity = 0;
    if (!parse_int(tokens[0], &lanes) || !parse_int(tokens[1], &capacity)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!in_range(lanes, 1, 8) || !in_range(capacity, 1, 4096)) {
        out_push(out, "ERR ARG");
        return;
    }
    store_reset(&g_store, lanes, capacity);
    history_clear(&g_history);
    snprintf(buf, sizeof(buf), "OK INIT %d %d", lanes, capacity);
    out_push(out, buf);
}

static void handle_undo(char tokens[][TOKEN_MAX], int argc, Output *out) {
    char buf[OUT_LEN];
    int steps = 0;
    if (argc != 1 || !parse_int(tokens[0], &steps)) {
        out_push(out, "ERR ARG");
        return;
    }
    if (!in_range(steps, 1, 64)) {
        out_push(out, "ERR ARG");
        return;
    }
    int applied = history_undo(&g_history, steps, &g_store);
    snprintf(buf, sizeof(buf), "OK UNDO %d", applied);
    out_push(out, buf);
}

static void dispatch(char cmd[], char tokens[][TOKEN_MAX], int argc, Output *out) {
    char buf[OUT_LEN];
    if (strcmp(cmd, "STATS") == 0) {
        if (argc != 0) {
            out_push(out, "ERR ARG");
            return;
        }
        format_stats(&g_store, buf, OUT_LEN);
        out_push(out, buf);
        return;
    }
    if (strcmp(cmd, "EVAL") == 0 || strcmp(cmd, "STATE") == 0) {
        int sid = 0;
        Strategy *strat = NULL;
        if (argc != 1) {
            out_push(out, "ERR ARG");
            return;
        }
        if (parse_int(tokens[0], &sid)) {
            strat = store_find(&g_store, sid);
        }
        if (strat == NULL) {
            out_push(out, "ERR NO_ID");
            return;
        }
        if (strcmp(cmd, "EVAL") == 0) {
            format_eval(strat, buf, OUT_LEN);
        } else {
            format_state(strat, buf, OUT_LEN);
        }
        out_push(out, buf);
        return;
    }
    if (strcmp(cmd, "ADD") == 0) {
        add_strategy(&g_store, &g_history, tokens, argc, out);
    } else if (strcmp(cmd, "MOVE") == 0) {
        move_strategy(&g_store, &g_history, tokens, argc, out);
    } else if (strcmp(cmd, "DEL") == 0) {
        delete_strategy(&g_store, &g_history, tokens, argc, out);
    } else if (strcmp(cmd, "QUERY") == 0) {
        run_query(&g_store, tokens, argc, out);
    } else if (strcmp(cmd, "INIT") == 0) {
        handle_init(tokens, argc, out);
    } else if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(tokens, argc, out);
    } else {
        out_push(out, "ERR CMD");
    }
}

int main(void) {
    char line[MAX_LINE];
    char tokens[MAX_TOKENS][TOKEN_MAX];
    char cmd[TOKEN_MAX];
    store_reset(&g_store, 4, 128);
    history_clear(&g_history);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        int argc = tokenize_line(line, tokens, MAX_TOKENS);
        if (argc == 0) {
            continue;
        }
        upper_copy(tokens[0], cmd, TOKEN_MAX);
        if (strcmp(cmd, "QUIT") == 0) {
            printf("BYE\n");
            return 0;
        }
        g_out.count = 0;
        dispatch(cmd, tokens + 1, argc - 1, &g_out);
        for (int i = 0; i < g_out.count; i += 1) {
            printf("%s\n", g_out.lines[i]);
        }
    }
    return 0;
}
