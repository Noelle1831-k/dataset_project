#include "app.h"

static const char *run_add(LedgerStore *store, ActionHistory *history,
                           char *tokens[], int count) {
    Tx item;
    const char *error;
    const char *status;
    if (count != 6) {
        return "ARGS";
    }
    error = parse_id(tokens[1], &item.id);
    if (error != NULL) {
        return error;
    }
    error = parse_type(tokens[2], &item.type);
    if (error != NULL) {
        return error;
    }
    error = parse_amount(tokens[3], &item.amount);
    if (error != NULL) {
        return error;
    }
    error = parse_category(tokens[4], item.category);
    if (error != NULL) {
        return error;
    }
    error = parse_date(tokens[5], &item.date);
    if (error != NULL) {
        return error;
    }
    status = add_transaction(store, history, &item);
    if (strcmp(status, "OK") != 0) {
        return status;
    }
    printf("OK ADD %d\n", item.id);
    return NULL;
}

static const char *run_update(LedgerStore *store, ActionHistory *history,
                              char *tokens[], int count) {
    Tx item;
    const char *error;
    const char *status;
    if (count != 6) {
        return "ARGS";
    }
    error = parse_id(tokens[1], &item.id);
    if (error != NULL) {
        return error;
    }
    error = parse_type(tokens[2], &item.type);
    if (error != NULL) {
        return error;
    }
    error = parse_amount(tokens[3], &item.amount);
    if (error != NULL) {
        return error;
    }
    error = parse_category(tokens[4], item.category);
    if (error != NULL) {
        return error;
    }
    error = parse_date(tokens[5], &item.date);
    if (error != NULL) {
        return error;
    }
    status = update_transaction(store, history, &item);
    if (strcmp(status, "OK") != 0) {
        return status;
    }
    printf("OK UPDATE %d\n", item.id);
    return NULL;
}

static const char *run_delete(LedgerStore *store, ActionHistory *history,
                              char *tokens[], int count) {
    int ident;
    const char *error;
    const char *status;
    if (count != 2) {
        return "ARGS";
    }
    error = parse_id(tokens[1], &ident);
    if (error != NULL) {
        return error;
    }
    status = delete_transaction(store, history, ident);
    if (strcmp(status, "OK") != 0) {
        return status;
    }
    printf("OK DEL %d\n", ident);
    return NULL;
}

static const char *run_undo(LedgerStore *store, ActionHistory *history, int count) {
    ActionEntry entry;
    if (count != 1) {
        return "ARGS";
    }
    if (!apply_undo(store, history, &entry)) {
        return "EMPTY_HISTORY";
    }
    printf("OK UNDO %s %d\n", entry.kind, entry.id);
    return NULL;
}

static const char *run_list(LedgerStore *store, char *tokens[], int count) {
    char type_filter;
    char category[MAX_CATEGORY + 1];
    int start;
    int end;
    const char *error;
    Tx selected[MAX_ITEMS];
    int selected_count;
    int index;
    if (count != 5) {
        return "ARGS";
    }
    error = parse_filter_type(tokens[1], &type_filter);
    if (error != NULL) {
        return error;
    }
    error = parse_filter_category(tokens[2], category);
    if (error != NULL) {
        return error;
    }
    error = parse_date(tokens[3], &start);
    if (error != NULL) {
        return error;
    }
    error = parse_date(tokens[4], &end);
    if (error != NULL) {
        return error;
    }
    if (start > end) {
        return "BAD_RANGE";
    }
    selected_count = query_collect(store, type_filter, category, start, end,
                                   selected, MAX_ITEMS);
    query_sort(selected, selected_count);
    printf("LIST %d\n", selected_count);
    for (index = 0; index < selected_count; index += 1) {
        printf("%d %c %lld %s %d\n", selected[index].id, selected[index].type,
               selected[index].amount, selected[index].category,
               selected[index].date);
    }
    return NULL;
}

static const char *run_stats(LedgerStore *store, int count) {
    Summary summary;
    char output[256];
    if (count != 1) {
        return "ARGS";
    }
    summary = summarize(store);
    format_summary(&summary, output, sizeof(output));
    printf("%s\n", output);
    return NULL;
}

static const char *run_top(LedgerStore *store, char *tokens[], int count) {
    long long limit;
    const char *error;
    CatStat rows[MAX_ITEMS];
    int row_count;
    int index;
    if (count != 2) {
        return "ARGS";
    }
    error = parse_positive(tokens[1], &limit, "BAD_K");
    if (error != NULL) {
        return error;
    }
    row_count = ranking_top(store, limit, rows, MAX_ITEMS);
    printf("TOP %d\n", row_count);
    for (index = 0; index < row_count; index += 1) {
        printf("%s %lld %lld %lld %d\n", rows[index].category, rows[index].net,
               rows[index].income, rows[index].expense, rows[index].count);
    }
    return NULL;
}

static const char *dispatch(LedgerStore *store, ActionHistory *history,
                            char *tokens[], int count) {
    if (strcmp(tokens[0], "ADD") == 0) {
        return run_add(store, history, tokens, count);
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        return run_update(store, history, tokens, count);
    }
    if (strcmp(tokens[0], "DEL") == 0) {
        return run_delete(store, history, tokens, count);
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        return run_undo(store, history, count);
    }
    if (strcmp(tokens[0], "LIST") == 0) {
        return run_list(store, tokens, count);
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        return run_stats(store, count);
    }
    if (strcmp(tokens[0], "TOP") == 0) {
        return run_top(store, tokens, count);
    }
    return "UNKNOWN_CMD";
}

int main(void) {
    LedgerStore store;
    ActionHistory history;
    char line[LINE_SIZE];
    char *tokens[MAX_TOKENS];
    store_init(&store);
    history_init(&history);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = split_line(line, tokens, MAX_TOKENS);
        const char *status;
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR ARGS\n");
            continue;
        }
        status = dispatch(&store, &history, tokens, count);
        if (status != NULL) {
            printf("ERR %s\n", status);
        }
    }
    return 0;
}
