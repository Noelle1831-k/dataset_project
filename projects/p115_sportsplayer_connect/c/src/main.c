#include "app.h"

void run_find(Store *store, char tokens[][TOKEN_MAX], int count, char *out) {
    if (count != 3) {
        snprintf(out, REPLY_MAX, "ERR BAD_ARG");
        return;
    }
    Player *target = store_find(store, tokens[1]);
    if (target == NULL) {
        snprintf(out, REPLY_MAX, "ERR NO_ID");
        return;
    }
    int limit = 0;
    if (!parse_int(tokens[2], &limit)
        || !in_range(limit, FIND_MIN, FIND_MAX)) {
        snprintf(out, REPLY_MAX, "ERR BAD_ARG");
        return;
    }
    Row rows[MAX_PLAYERS];
    int row_count = build_candidates(store, target, rows);
    Row top[FIND_MAX];
    int top_count = take_top(rows, row_count, limit, top);
    if (top_count <= 0) {
        snprintf(out, REPLY_MAX, "OK NONE");
        return;
    }
    find_lines(top, top_count, out);
}

bool dispatch(Store *store, History *history, char tokens[][TOKEN_MAX],
              int count, char *reply) {
    char verb[TOKEN_MAX];
    copy_upper(tokens[0], verb);
    if (strcmp(verb, "ADD") == 0) {
        apply_add(store, history, tokens, count, reply);
        return true;
    }
    if (strcmp(verb, "UPDATE") == 0) {
        apply_update(store, history, tokens, count, reply);
        return true;
    }
    if (strcmp(verb, "DEL") == 0) {
        apply_delete(store, history, tokens, count, reply);
        return true;
    }
    if (strcmp(verb, "BOOK") == 0) {
        apply_book(store, history, tokens, count, reply);
        return true;
    }
    if (strcmp(verb, "FIND") == 0) {
        run_find(store, tokens, count, reply);
        return true;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (count != 1) {
            snprintf(reply, REPLY_MAX, "ERR BAD_ARG");
        } else {
            snprintf(reply, REPLY_MAX, "%s", history_undo(history, store));
        }
        return true;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (count != 1) {
            snprintf(reply, REPLY_MAX, "ERR BAD_ARG");
        } else {
            stats_lines(store, reply);
        }
        return true;
    }
    if (strcmp(verb, "QUIT") == 0) {
        return false;
    }
    snprintf(reply, REPLY_MAX, "ERR UNKNOWN_CMD");
    return true;
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_blank(line) || is_comment(line)) {
            continue;
        }
        char tokens[TOKEN_COUNT][TOKEN_MAX];
        int count = split_tokens(line, tokens);
        if (count <= 0) {
            continue;
        }
        char reply[REPLY_MAX];
        if (!dispatch(&store, &history, tokens, count, reply)) {
            break;
        }
        printf("%s\n", reply);
    }
    return 0;
}
