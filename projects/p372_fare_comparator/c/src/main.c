#include "app.h"

static void print_error(const char *code) {
    printf("ERR %s\n", code);
}

static void handle_compare(Store *store, char *tokens[], int count) {
    if (count < 2) {
        print_error("ARGS");
        return;
    }
    CompareArgs args;
    memset(&args, 0, sizeof(args));
    if (!split_compare(tokens, count, &args)) {
        print_error(args.error);
        return;
    }
    RankedRow rows[MAX_PLANS];
    int row_count = 0;
    const char *error = compare_fares(store, &args, rows, &row_count);
    if (error != NULL) {
        print_error(error);
        return;
    }
    printf("COUNT %d\n", row_count);
    int ranks[MAX_PLANS];
    ranks_with_ties(rows, row_count, ranks);
    int i = 0;
    while (i < row_count) {
        printf("RANK %d %s %s %lld\n", ranks[i], rows[i].id, rows[i].mode, rows[i].total);
        i += 1;
    }
    int best = best_row(rows, row_count);
    if (best >= 0) {
        printf("BEST %s %lld\n", rows[best].id, rows[best].total);
    }
}

static void handle_stats(Store *store, char *tokens[], int count) {
    char mode[12];
    const char *error = parse_stats_mode(tokens, count, mode);
    if (error != NULL) {
        print_error(error);
        return;
    }
    Stats stats = summarize(store, mode);
    print_stats(&stats);
}

static void handle_undo(Store *store, History *history, char *tokens[], int count) {
    long long steps = 0;
    const char *error = parse_undo(tokens, count, &steps);
    if (error != NULL) {
        print_error(error);
        return;
    }
    error = history_undo(store, history, steps);
    if (error != NULL) {
        print_error(error);
        return;
    }
    printf("OK UNDO %lld\n", steps);
}

static void dispatch(Store *store, History *history, char *tokens[], int count) {
    char command[12];
    upper_copy(tokens[0], command, 12);
    if (strcmp(command, "ADD") == 0) {
        const char *error = add_plan_command(store, history, tokens, count);
        if (error == NULL) {
            printf("OK ADD %s\n", tokens[1]);
        } else {
            print_error(error);
        }
    } else if (strcmp(command, "UPDATE") == 0) {
        const char *error = update_plan_command(store, history, tokens, count);
        if (error == NULL) {
            printf("OK UPDATE %s\n", tokens[1]);
        } else {
            print_error(error);
        }
    } else if (strcmp(command, "DEL") == 0) {
        const char *error = delete_plan_command(store, history, tokens, count);
        if (error == NULL) {
            printf("OK DEL %s\n", tokens[1]);
        } else {
            print_error(error);
        }
    } else if (strcmp(command, "TRIP") == 0) {
        const char *error = add_trip_command(store, history, tokens, count);
        if (error == NULL) {
            printf("OK TRIP %s\n", tokens[1]);
        } else {
            print_error(error);
        }
    } else if (strcmp(command, "COMPARE") == 0) {
        handle_compare(store, tokens, count);
    } else if (strcmp(command, "STATS") == 0) {
        handle_stats(store, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        handle_undo(store, history, tokens, count);
    } else {
        print_error("UNKNOWN_CMD");
    }
}

int main(void) {
    Store store;
    History history;
    memset(&store, 0, sizeof(store));
    memset(&history, 0, sizeof(history));
    char line[4096];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[12];
        upper_copy(tokens[0], command, 12);
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, tokens, count);
    }
    return 0;
}
