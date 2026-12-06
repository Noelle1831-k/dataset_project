#include "app.h"

static void upper_copy(const char *source, char *target) {
    size_t index = 0;
    while (source[index] != '\0') {
        char ch = source[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        target[index] = ch;
        index += 1;
    }
    target[index] = '\0';
}

static void print_error(ErrorCode code) {
    printf("%s\n", error_text(code));
}

static void handle_add(Store *store, History *history, TokenList tokens, int count) {
    Vendor vendor;
    ErrorCode code = parse_add(tokens, count, &vendor);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    if (store_has(store, vendor.id)) {
        printf("ERR DUP\n");
        return;
    }
    history_record(history, store);
    add_vendor(store, &vendor);
    printf("OK ADD %d\n", vendor.id);
}

static void handle_update(Store *store, History *history, TokenList tokens, int count) {
    UpdateArgs args;
    ErrorCode code = parse_update(tokens, count, &args);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    if (!store_has(store, args.id)) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_record(history, store);
    update_vendor(store, &args);
    printf("OK UPD %d\n", args.id);
}

static void handle_delete(Store *store, History *history, TokenList tokens, int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int id = 0;
    ErrorCode code = parse_id(tokens[1], &id);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    if (!store_has(store, id)) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_record(history, store);
    delete_vendor(store, id);
    printf("OK DEL %d\n", id);
}

static void handle_review(Store *store, History *history, TokenList tokens, int count) {
    int id = 0;
    int delta = 0;
    ErrorCode code = parse_review(tokens, count, &id, &delta);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    if (find_vendor(store, id) == NULL) {
        printf("ERR NOTFOUND\n");
        return;
    }
    history_record(history, store);
    int score = review_vendor(store, id, delta);
    printf("OK REVIEW %d %d\n", id, score);
}

static void handle_top(Store *store, TokenList tokens, int count) {
    TopArgs args;
    ErrorCode code = parse_top(tokens, count, &args);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    int cap = store_count(store);
    if (cap < 1) {
        cap = 1;
    }
    Vendor **rows = (Vendor **)malloc(sizeof(Vendor *) * (size_t)cap);
    if (rows == NULL) {
        printf("ERR STATE\n");
        return;
    }
    int total = top_vendors(store, &args, rows, cap);
    printf("TOP %d\n", total);
    char buffer[160];
    int index = 0;
    while (index < total) {
        format_row(rows[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
        index += 1;
    }
    free(rows);
}

static void handle_list(Store *store, TokenList tokens, int count) {
    char tier = 'A';
    ErrorCode code = parse_list(tokens, count, &tier);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    int cap = store_count(store);
    if (cap < 1) {
        cap = 1;
    }
    Vendor **rows = (Vendor **)malloc(sizeof(Vendor *) * (size_t)cap);
    if (rows == NULL) {
        printf("ERR STATE\n");
        return;
    }
    int total = list_by_tier(store, tier, rows, cap);
    printf("LIST %d\n", total);
    char buffer[160];
    int index = 0;
    while (index < total) {
        format_row(rows[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
        index += 1;
    }
    free(rows);
}

static void handle_alerts(Store *store, TokenList tokens, int count) {
    ErrorCode code = parse_alerts(tokens, count);
    if (code != ERR_NONE) {
        print_error(code);
        return;
    }
    int cap = store_count(store);
    if (cap < 1) {
        cap = 1;
    }
    Vendor **rows = (Vendor **)malloc(sizeof(Vendor *) * (size_t)cap);
    if (rows == NULL) {
        printf("ERR STATE\n");
        return;
    }
    int total = alert_vendors(store, rows, cap);
    printf("ALERTS %d\n", total);
    char buffer[160];
    int index = 0;
    while (index < total) {
        format_row(rows[index], buffer, sizeof(buffer));
        printf("%s\n", buffer);
        index += 1;
    }
    free(rows);
}

static void handle_report(Store *store, TokenList tokens, int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    long long average = 0;
    int total = store_count(store);
    if (total > 0) {
        average = total_score(store) / total;
    }
    int tiers[3];
    tier_totals(store, tiers);
    printf("REPORT %d %lld %lld %d %d\n", total, total_spend(store), average,
           median_score(store), alert_count(store));
    printf("TIERS %d %d %d\n", tiers[0], tiers[1], tiers[2]);
}

static void handle_undo(Store *store, History *history, TokenList tokens, int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (history_undo(history, store)) {
        printf("OK UNDO\n");
    } else {
        printf("ERR EMPTY\n");
    }
}

static void dispatch(Store *store, History *history, TokenList tokens, int count) {
    char command[MAX_TOKEN_LEN];
    upper_copy(tokens[0], command);
    if (strcmp(command, "ADD") == 0) {
        handle_add(store, history, tokens, count);
    } else if (strcmp(command, "UPD") == 0) {
        handle_update(store, history, tokens, count);
    } else if (strcmp(command, "DEL") == 0) {
        handle_delete(store, history, tokens, count);
    } else if (strcmp(command, "REVIEW") == 0) {
        handle_review(store, history, tokens, count);
    } else if (strcmp(command, "TOP") == 0) {
        handle_top(store, tokens, count);
    } else if (strcmp(command, "LIST") == 0) {
        handle_list(store, tokens, count);
    } else if (strcmp(command, "ALERTS") == 0) {
        handle_alerts(store, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(store, history, tokens, count);
    } else if (strcmp(command, "REPORT") == 0) {
        handle_report(store, tokens, count);
    } else {
        printf("ERR SYNTAX\n");
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[2048];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        TokenList tokens;
        int count = tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        char command[MAX_TOKEN_LEN];
        upper_copy(tokens[0], command);
        if (strcmp(command, "QUIT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    history_free(&history);
    store_free(&store);
    return 0;
}
