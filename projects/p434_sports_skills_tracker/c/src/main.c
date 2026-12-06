#include "app.h"

#define LINE_BUF 8192

int dispatch(Store *store, char tokens[][TOKEN_BUF], int count) {
    const char *verb = tokens[0];
    const char *category = NULL;
    long long k = 0;
    if (strcmp(verb, "ADD") == 0) {
        do_add(store, tokens, count);
        return 1;
    }
    if (strcmp(verb, "LOG") == 0) {
        do_log(store, tokens, count);
        return 1;
    }
    if (strcmp(verb, "SET") == 0) {
        do_set(store, tokens, count);
        return 1;
    }
    if (strcmp(verb, "DEL") == 0) {
        do_del(store, tokens, count);
        return 1;
    }
    if (strcmp(verb, "UNDO") == 0) {
        if (count != 1) {
            puts("ERR ARGS");
            return 1;
        }
        history_undo(store);
        return 1;
    }
    if (strcmp(verb, "TOP") == 0) {
        if (count < 2 || count > 3) {
            puts("ERR ARGS");
            return 1;
        }
        if (!parse_int(tokens[1], &k)) {
            puts("ERR ARGS");
            return 1;
        }
        if (k < 1 || k > TOP_LIMIT) {
            puts("ERR RANGE");
            return 1;
        }
        if (count == 3) {
            if (!is_ident(tokens[2], MAX_CATEGORY_LEN)) {
                puts("ERR ARGS");
                return 1;
            }
            category = tokens[2];
        }
        ranking_top(store, (int)k, category);
        return 1;
    }
    if (strcmp(verb, "LIST") == 0) {
        if (count > 2) {
            puts("ERR ARGS");
            return 1;
        }
        if (count == 2) {
            if (!is_ident(tokens[1], MAX_CATEGORY_LEN)) {
                puts("ERR ARGS");
                return 1;
            }
            category = tokens[1];
        }
        query_list(store, category);
        return 1;
    }
    if (strcmp(verb, "SEARCH") == 0) {
        if (count != 2) {
            puts("ERR ARGS");
            return 1;
        }
        if (!is_ident(tokens[1], MAX_NAME_LEN)) {
            puts("ERR ARGS");
            return 1;
        }
        query_search(store, tokens[1]);
        return 1;
    }
    if (strcmp(verb, "STATS") == 0) {
        if (count != 1) {
            puts("ERR ARGS");
            return 1;
        }
        analytics_stats(store);
        return 1;
    }
    if (strcmp(verb, "QUIT") == 0) {
        if (count != 1) {
            puts("ERR ARGS");
            return 1;
        }
        return 0;
    }
    puts("ERR CMD");
    return 1;
}

int main(void) {
    static Store store;
    char line[LINE_BUF];
    char tokens[MAX_TOKENS][TOKEN_BUF];
    int count;
    int rc;
    store_init(&store);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        rc = dispatch(&store, tokens, count);
        if (rc == 0) {
            break;
        }
    }
    return 0;
}
