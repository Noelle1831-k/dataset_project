#include "app.h"

static void print_outcome(const char *verb, Outcome outcome) {
    if (outcome.ok) {
        printf("OK %s %s\n", verb, outcome.payload);
    } else {
        printf("%s\n", outcome.payload);
    }
}

static void handle_add(Store *store, History *hist, char **tokens, int count) {
    if (count != 4) {
        puts("ERR SYNTAX");
        return;
    }
    print_outcome("ADDED", apply_add(store, hist, tokens[1], tokens[2], tokens[3]));
}

static void handle_upd(Store *store, History *hist, char **tokens, int count) {
    if (count != 3) {
        puts("ERR SYNTAX");
        return;
    }
    print_outcome("UPDATED", apply_upd(store, hist, tokens[1], tokens[2]));
}

static void handle_del(Store *store, History *hist, char **tokens, int count) {
    if (count != 2) {
        puts("ERR SYNTAX");
        return;
    }
    print_outcome("DELETED", apply_del(store, hist, tokens[1]));
}

static void handle_undo(Store *store, History *hist, int count) {
    if (count != 1) {
        puts("ERR SYNTAX");
        return;
    }
    char pid[MAX_ID_LEN + 1];
    if (history_undo(store, hist, pid)) {
        printf("OK UNDONE %s\n", pid);
    } else {
        puts("ERR UNDO");
    }
}

static void handle_range(Store *store, char **tokens, int count) {
    if (count != 4) {
        puts("ERR SYNTAX");
        return;
    }
    if (!valid_metric(tokens[1])) {
        puts("ERR ID");
        return;
    }
    long long lo = 0;
    long long hi = 0;
    if (!parse_integer(tokens[2], &lo) || !parse_integer(tokens[3], &hi)) {
        puts("ERR ARG");
        return;
    }
    if (!in_value_range(lo) || !in_value_range(hi) || !bounds_ok(lo, hi)) {
        puts("ERR ARG");
        return;
    }
    Point rows[MAX_POINTS];
    int found = range_scan(store, tokens[1], lo, hi, rows, MAX_POINTS);
    printf("LIST %d\n", found);
    for (int i = 0; i < found; i += 1) {
        printf("ITEM %s %lld\n", rows[i].id, rows[i].value);
    }
}

static void handle_scan(Store *store, char **tokens, int count) {
    if (count != 4) {
        puts("ERR SYNTAX");
        return;
    }
    long long bp = 0;
    long long k = 0;
    if (!valid_metric(tokens[1]) || !parse_bp(tokens[2], &bp) || !parse_count(tokens[3], &k)) {
        puts("ERR ARG");
        return;
    }
    long long total = 0;
    RankRow rows[MAX_POINTS];
    scan_anomalies(store, tokens[1], bp, k, &total, rows, MAX_POINTS);
    printf("ANOM %lld\n", total);
    for (int i = 0; i < MAX_POINTS; i += 1) {
        if ((long long)i >= k) {
            break;
        }
        if (i >= total) {
            break;
        }
        printf("ITEM %s %lld %lld %lld\n", rows[i].id, rows[i].value, rows[i].dev, rows[i].score);
    }
}

static void handle_top(Store *store, char **tokens, int count) {
    if (count != 3) {
        puts("ERR SYNTAX");
        return;
    }
    long long k = 0;
    if (!valid_metric(tokens[1]) || !parse_count(tokens[2], &k)) {
        puts("ERR ARG");
        return;
    }
    RankRow rows[MAX_POINTS];
    int found = rank_top(store, tokens[1], k, rows, MAX_POINTS);
    printf("TOP %d\n", found);
    for (int i = 0; i < found; i += 1) {
        printf("RANK %d %s %lld %lld\n", i + 1, rows[i].id, rows[i].value, rows[i].score);
    }
}

static void handle_stats(Store *store, char **tokens, int count) {
    if (count != 2) {
        puts("ERR SYNTAX");
        return;
    }
    if (!valid_metric(tokens[1])) {
        puts("ERR ID");
        return;
    }
    Stats stats = describe_metric(store, tokens[1]);
    char text[256];
    format_stats(&stats, text, sizeof(text));
    puts(text);
}

static void dispatch(Store *store, History *hist, char **tokens, int count) {
    const char *cmd = tokens[0];
    if (strcmp(cmd, "ADD") == 0) {
        handle_add(store, hist, tokens, count);
    } else if (strcmp(cmd, "UPD") == 0) {
        handle_upd(store, hist, tokens, count);
    } else if (strcmp(cmd, "DEL") == 0) {
        handle_del(store, hist, tokens, count);
    } else if (strcmp(cmd, "UNDO") == 0) {
        handle_undo(store, hist, count);
    } else if (strcmp(cmd, "RANGE") == 0) {
        handle_range(store, tokens, count);
    } else if (strcmp(cmd, "SCAN") == 0) {
        handle_scan(store, tokens, count);
    } else if (strcmp(cmd, "TOP") == 0) {
        handle_top(store, tokens, count);
    } else if (strcmp(cmd, "STATS") == 0) {
        handle_stats(store, tokens, count);
    } else {
        puts("ERR CMD");
    }
}

int main(void) {
    Store store;
    History hist;
    store_init(&store);
    history_init(&hist);
    char line[BUFFER_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&store, &hist, tokens, count);
    }
    history_free(&hist);
    return 0;
}
