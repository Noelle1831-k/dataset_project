#include "app.h"

static void print_code(const char *code, const Dataset *ds) {
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    printf("OK %d\n", ds_count(ds));
}

static void handle_add(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    char ident[ID_BUF];
    if (!parse_id(tokens[1], ident)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int value = 0;
    if (!parse_value(tokens[2], &value)) {
        int raw = 0;
        printf("%s\n", parse_integer(tokens[2], &raw) ? "ERR RANGE" : "ERR TYPE");
        return;
    }
    print_code(add_record(ds, history, ident, value), ds);
}

static void handle_set(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    char ident[ID_BUF];
    if (!parse_id(tokens[1], ident)) {
        printf("ERR SYNTAX\n");
        return;
    }
    int value = 0;
    if (!parse_value(tokens[2], &value)) {
        int raw = 0;
        printf("%s\n", parse_integer(tokens[2], &raw) ? "ERR RANGE" : "ERR TYPE");
        return;
    }
    print_code(set_record(ds, history, ident, value), ds);
}

static void handle_del(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    if (count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    char ident[ID_BUF];
    if (!parse_id(tokens[1], ident)) {
        printf("ERR SYNTAX\n");
        return;
    }
    print_code(del_record(ds, history, ident), ds);
}

static void handle_batch(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    int size = 0;
    if (count < 2 || !parse_integer(tokens[1], &size)) {
        printf("ERR TYPE\n");
        return;
    }
    if (!batch_limit_ok(size)) {
        printf("ERR RANGE\n");
        return;
    }
    int expect = 2 + size * 2;
    if (count != expect) {
        printf("ERR SYNTAX\n");
        return;
    }
    Record entries[BATCH_MAX];
    int index = 0;
    while (index < size) {
        char ident[ID_BUF];
        if (!parse_id(tokens[2 + index * 2], ident)) {
            printf("ERR SYNTAX\n");
            return;
        }
        int value = 0;
        if (!parse_value(tokens[3 + index * 2], &value)) {
            int raw = 0;
            printf("%s\n", parse_integer(tokens[3 + index * 2], &raw) ? "ERR RANGE" : "ERR TYPE");
            return;
        }
        memset(&entries[index], 0, sizeof(Record));
        memcpy(entries[index].id, ident, ID_BUF);
        entries[index].value = value;
        index += 1;
    }
    print_code(batch_apply(ds, history, entries, size), ds);
}

static void handle_undo(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int restored = hist_undo(ds, history);
    if (restored < 0) {
        printf("ERR EMPTY\n");
        return;
    }
    printf("OK %d\n", ds_count(ds));
}

static void handle_list(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    (void)history;
    if (count != 1 && count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int low = VALUE_MIN;
    int high = VALUE_MAX;
    if (count == 3) {
        int lowToken = 0;
        int highToken = 0;
        if (!parse_integer(tokens[1], &lowToken) || !parse_integer(tokens[2], &highToken)) {
            printf("ERR TYPE\n");
            return;
        }
        low = lowToken;
        high = highToken;
        if (!bounds_valid(low, high)) {
            printf("ERR RANGE\n");
            return;
        }
    }
    Record pairs[CAPACITY];
    int found = scan_records(ds, low, high, pairs);
    printf("COUNT %d\n", found);
    int index = 0;
    while (index < found) {
        printf("%s %d\n", pairs[index].id, pairs[index].value);
        index += 1;
    }
}

static void handle_stats(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    (void)history;
    (void)tokens;
    if (count != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    compute_stats(ds, &stats);
    char buffer[160];
    format_stats(&stats, buffer, sizeof(buffer));
    printf("%s\n", buffer);
}

static void handle_anom(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    (void)history;
    if (count != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    int alpha = 0;
    if (!parse_bounded(tokens[1], 1, 10000, &alpha)) {
        int raw = 0;
        printf("%s\n", parse_integer(tokens[1], &raw) ? "ERR RANGE" : "ERR TYPE");
        return;
    }
    int limit = 0;
    if (!parse_bounded(tokens[2], 1, 100, &limit)) {
        int raw = 0;
        printf("%s\n", parse_integer(tokens[2], &raw) ? "ERR RANGE" : "ERR TYPE");
        return;
    }
    Anomaly shown[CAPACITY];
    int found = 0;
    int visible = detect_anomalies(ds, (long long)alpha, limit, shown, &found);
    printf("ANOM %d %d\n", found, visible);
    int index = 0;
    while (index < visible) {
        printf("%s %d %lld\n", shown[index].id, shown[index].value, shown[index].score);
        index += 1;
    }
}

void dispatch_line(Dataset *ds, History *history, char tokens[][TOKEN_BUF], int count) {
    if (count == 0) {
        return;
    }
    if (ci_equal(tokens[0], "ADD")) {
        handle_add(ds, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "SET")) {
        handle_set(ds, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "DEL")) {
        handle_del(ds, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "BATCH")) {
        handle_batch(ds, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "UNDO")) {
        handle_undo(ds, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "LIST")) {
        handle_list(ds, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "STATS")) {
        handle_stats(ds, history, tokens, count);
        return;
    }
    if (ci_equal(tokens[0], "ANOM")) {
        handle_anom(ds, history, tokens, count);
        return;
    }
    printf("ERR CMD\n");
}

int main(void) {
    Dataset ds;
    History history;
    dataset_init(&ds);
    history_init(&history);
    char line[8192];
    char tokens[TOKEN_MAX][TOKEN_BUF];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, TOKEN_MAX);
        if (count == 0) {
            continue;
        }
        if (ci_equal(tokens[0], "QUIT") || ci_equal(tokens[0], "EOF")) {
            break;
        }
        dispatch_line(&ds, &history, tokens, count);
    }
    return 0;
}
