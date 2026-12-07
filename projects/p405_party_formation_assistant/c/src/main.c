#include "app.h"

static void print_character(const char *prefix, const Character *ch) {
    printf("%s %d %s %s %d %d\n", prefix, ch->id, ch->name, ch->cls, ch->power, ch->synergy);
}

static void run_query(Store *store, const TokenList *tokens) {
    char mode[16];
    char cls[CLASS_LEN];
    int kind = query_kind(tokens, mode, cls);
    if (kind == 0) {
        if (tokens->count >= 2 && strcmp(tokens->items[1], "CLASS") == 0) {
            printf("ERR CLASS\n");
        } else {
            printf("ERR ARGS\n");
        }
        return;
    }
    if (kind == 2) {
        int ids[MAX_PARTY];
        int n = party_ids(store, ids, MAX_PARTY);
        int i;
        printf("QUERY %d\n", n);
        for (i = 0; i < n; i += 1) {
            printf("P %d\n", ids[i]);
        }
        return;
    }
    Character matches[MAX_ROSTER];
    int n = by_class(store, cls, matches, MAX_ROSTER);
    int i;
    printf("QUERY %d\n", n);
    for (i = 0; i < n; i += 1) {
        print_character("C", &matches[i]);
    }
}

static void run_top(Store *store, const TokenList *tokens) {
    long long k = 0;
    Character picked[MAX_ROSTER];
    int n;
    int i;
    if (!parse_top(tokens, &k)) {
        printf("ERR ARGS\n");
        return;
    }
    if (!in_range(k, 0, 999)) {
        printf("ERR RANGE\n");
        return;
    }
    n = top_k(store, (int)k, picked, MAX_ROSTER);
    printf("TOP %d\n", n);
    for (i = 0; i < n; i += 1) {
        print_character("T", &picked[i]);
    }
}

static void run_stats(const Store *store) {
    RosterStats stats = roster_stats(store);
    printf("STATS %d %d %d %d %d %d\n", stats.count, stats.sum, stats.mean,
           stats.low, stats.high, stats.classes);
}

static void dispatch(Store *store, History *history, const TokenList *tokens) {
    const char *cmd = tokens->items[0];
    if (strcmp(cmd, "ADD") == 0) {
        cmd_add(store, history, tokens);
        return;
    }
    if (strcmp(cmd, "DEL") == 0) {
        cmd_del(store, history, tokens);
        return;
    }
    if (strcmp(cmd, "SET") == 0) {
        cmd_set(store, history, tokens);
        return;
    }
    if (strcmp(cmd, "FORM") == 0) {
        cmd_form(store, history, tokens);
        return;
    }
    if (strcmp(cmd, "EVAL") == 0) {
        if (tokens->count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        cmd_eval(store);
        return;
    }
    if (strcmp(cmd, "UNDO") == 0) {
        cmd_undo(store, history, tokens);
        return;
    }
    if (strcmp(cmd, "INIT") == 0) {
        if (tokens->count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        store_reset(store);
        history_reset(history);
        printf("INIT OK\n");
        return;
    }
    if (strcmp(cmd, "QUERY") == 0) {
        run_query(store, tokens);
        return;
    }
    if (strcmp(cmd, "TOP") == 0) {
        run_top(store, tokens);
        return;
    }
    if (strcmp(cmd, "STATS") == 0) {
        if (tokens->count != 1) {
            printf("ERR ARGS\n");
            return;
        }
        run_stats(store);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    Store store;
    History history;
    char line[512];
    history_init(&history);
    store_reset(&store);
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        TokenList tokens;
        if (tokenize_line(line, &tokens) == 0) {
            continue;
        }
        if (strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, &tokens);
    }
    history_free(&history);
    return 0;
}
