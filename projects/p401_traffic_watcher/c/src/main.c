#include "app.h"

static History shared_history;

static void print_error(Result code) {
    printf("%s\n", err_text(code));
}

static void handle_add(Store *store, History *history,
                       char tokens[][TOKEN_LEN], int count) {
    Segment *added = NULL;
    Result result = mutate_add(store, history, tokens, count, &added);
    if (result != RES_OK) {
        print_error(result);
        return;
    }
    printf("OK ADD %s %d %s\n", added->id, added->score, added->status);
}

static void handle_upd(Store *store, History *history,
                       char tokens[][TOKEN_LEN], int count) {
    Segment *updated = NULL;
    Result result = mutate_upd(store, history, tokens, count, &updated);
    if (result != RES_OK) {
        print_error(result);
        return;
    }
    printf("OK UPD %s %d %s\n", updated->id, updated->score, updated->status);
}

static void handle_del(Store *store, History *history,
                       char tokens[][TOKEN_LEN], int count) {
    Result result = mutate_del(store, history, tokens, count);
    if (result != RES_OK) {
        print_error(result);
        return;
    }
    printf("OK DEL %s\n", tokens[1]);
}

static void handle_obs(Store *store, History *history,
                       char tokens[][TOKEN_LEN], int count) {
    Segment *updated = NULL;
    Result result = mutate_obs(store, history, tokens, count, &updated);
    if (result != RES_OK) {
        print_error(result);
        return;
    }
    printf("OK OBS %s %d %s %d\n", updated->id, updated->score,
           updated->status, updated->delay);
}

static void handle_top(Store *store, char tokens[][TOKEN_LEN], int count) {
    if (count != 2 && count != 3) {
        print_error(ERR_SYNTAX);
        return;
    }
    int limit = 0;
    Result error = RES_OK;
    if (!parse_field(tokens[1], 1, 1000, &limit, &error)) {
        print_error(error);
        return;
    }
    const char *wanted = count == 3 ? tokens[2] : "ANY";
    if (!valid_filter(wanted)) {
        print_error(ERR_SYNTAX);
        return;
    }
    Segment *out[MAX_SEGMENTS];
    int chosen = top_segments(store, limit, wanted, out, MAX_SEGMENTS);
    if (chosen == 0) {
        printf("NONE\n");
        return;
    }
    char line[256];
    for (int i = 0; i < chosen; i += 1) {
        rank_line(line, sizeof(line), i + 1, out[i]);
        printf("%s\n", line);
    }
}

static void handle_stats(Store *store, int count) {
    if (count != 1) {
        print_error(ERR_SYNTAX);
        return;
    }
    Stats stats;
    char line[256];
    compute_stats(store, &stats);
    format_stats(&stats, line, sizeof(line));
    printf("%s\n", line);
}

static void handle_undo(Store *store, History *history, int count) {
    if (count != 1) {
        print_error(ERR_SYNTAX);
        return;
    }
    char action[8];
    if (!history_undo(history, store, action)) {
        print_error(ERR_EMPTY);
        return;
    }
    printf("UNDO %s\n", action);
}

int main(void) {
    Store store;
    char line[8192];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    store_init(&store);
    history_init(&shared_history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_tokens(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        const char *command = tokens[0];
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "ADD") == 0) {
            handle_add(&store, &shared_history, tokens, count);
        } else if (strcmp(command, "UPD") == 0) {
            handle_upd(&store, &shared_history, tokens, count);
        } else if (strcmp(command, "DEL") == 0) {
            handle_del(&store, &shared_history, tokens, count);
        } else if (strcmp(command, "OBS") == 0) {
            handle_obs(&store, &shared_history, tokens, count);
        } else if (strcmp(command, "TOP") == 0) {
            handle_top(&store, tokens, count);
        } else if (strcmp(command, "STATS") == 0) {
            handle_stats(&store, count);
        } else if (strcmp(command, "UNDO") == 0) {
            handle_undo(&store, &shared_history, count);
        } else {
            print_error(ERR_UNKNOWN);
        }
    }
    return 0;
}
