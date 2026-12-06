#include "app.h"

#define MAX_AMOUNT 100000000

static int fail(const char *code) {
    printf("ERR %s\n", code);
    return 0;
}

static int report_count(const Store *store) {
    printf("OK %d\n", store_count(store));
    return 0;
}

int handle_command(Store *store, History *history, char tokens[][TOKEN_CAP], int count) {
    const char *command = tokens[0];
    if (strcmp(command, "ADD") == 0) {
        if (count != 5) {
            return fail("ARG");
        }
        if (!token_ok(tokens[1]) || !token_ok(tokens[2])) {
            return fail("SYNTAX");
        }
        long long amount = 0;
        long long day = 0;
        if (!as_int(tokens[3], &amount) || !as_int(tokens[4], &day)) {
            return fail("SYNTAX");
        }
        if (!in_range(amount, 0, MAX_AMOUNT) || !in_range(day, 1, 366)) {
            return fail("RANGE");
        }
        const char *error = add_expense(store, history, tokens[1], tokens[2], amount, (int)day);
        if (error != NULL) {
            return fail(error);
        }
        return report_count(store);
    }
    if (strcmp(command, "UPD") == 0) {
        if (count != 4) {
            return fail("ARG");
        }
        if (!token_ok(tokens[1]) || !token_ok(tokens[3])) {
            return fail("SYNTAX");
        }
        long long amount = 0;
        if (!as_int(tokens[2], &amount)) {
            return fail("SYNTAX");
        }
        if (!in_range(amount, 0, MAX_AMOUNT)) {
            return fail("RANGE");
        }
        const char *error = update_expense(store, history, tokens[1], amount, tokens[3]);
        if (error != NULL) {
            return fail(error);
        }
        return report_count(store);
    }
    if (strcmp(command, "DEL") == 0) {
        if (count != 2) {
            return fail("ARG");
        }
        if (!token_ok(tokens[1])) {
            return fail("SYNTAX");
        }
        const char *error = delete_expense(store, history, tokens[1]);
        if (error != NULL) {
            return fail(error);
        }
        return report_count(store);
    }
    if (strcmp(command, "BUDGET") == 0) {
        if (count != 3) {
            return fail("ARG");
        }
        if (!token_ok(tokens[1])) {
            return fail("SYNTAX");
        }
        long long limit = 0;
        if (!as_int(tokens[2], &limit)) {
            return fail("SYNTAX");
        }
        if (!in_range(limit, 0, MAX_AMOUNT)) {
            return fail("RANGE");
        }
        const char *error = set_budget(store, history, tokens[1], limit);
        if (error != NULL) {
            return fail(error);
        }
        printf("OK BUDGET %s %lld\n", tokens[1], limit);
        return 0;
    }
    if (strcmp(command, "TOP") == 0) {
        if (count != 2) {
            return fail("ARG");
        }
        long long k = 0;
        if (!as_int(tokens[1], &k)) {
            return fail("SYNTAX");
        }
        if (!in_range(k, 1, 100)) {
            return fail("RANGE");
        }
        Expense items[MAX_EXPENSES];
        int found = top_expenses(store, k, items, MAX_EXPENSES);
        printf("TOPLIST %d\n", found);
        int index = 0;
        while (index < found) {
            printf("TOP %d %s %lld %s %d\n", index + 1, items[index].id,
                   items[index].amount, items[index].cat, items[index].day);
            index += 1;
        }
        return 0;
    }
    if (strcmp(command, "RANGE") == 0) {
        if (count != 3) {
            return fail("ARG");
        }
        long long low = 0;
        long long high = 0;
        if (!as_int(tokens[1], &low) || !as_int(tokens[2], &high)) {
            return fail("SYNTAX");
        }
        if (!in_range(low, 0, 366) || !in_range(high, 0, 366)) {
            return fail("RANGE");
        }
        if (low > high) {
            return fail("RANGE");
        }
        Expense items[MAX_EXPENSES];
        int found = range_scan(store, (int)low, (int)high, items, MAX_EXPENSES);
        printf("RANGE %d\n", found);
        int index = 0;
        while (index < found) {
            printf("ROW %s %s %lld %d\n", items[index].id, items[index].cat,
                   items[index].amount, items[index].day);
            index += 1;
        }
        return 0;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (count != 2) {
            return fail("ARG");
        }
        if (!token_ok(tokens[1])) {
            return fail("SYNTAX");
        }
        CategoryReport report = category_report(store, tokens[1]);
        char line[512];
        format_report(tokens[1], &report, line, sizeof(line));
        printf("%s\n", line);
        return 0;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            return fail("ARG");
        }
        char line[512];
        overall_stats(store, line, sizeof(line));
        printf("%s\n", line);
        return 0;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            return fail("ARG");
        }
        char kind[8];
        if (!undo_last(store, history, kind)) {
            return fail("EMPTY_HISTORY");
        }
        printf("OK UNDO %s\n", kind);
        return 0;
    }
    return fail("UNKNOWN");
}

int main(void) {
    Store store;
    History history;
    char tokens[MAX_TOKENS][TOKEN_CAP];
    char line[8192];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = parse_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        handle_command(&store, &history, tokens, count);
    }
    return 0;
}
