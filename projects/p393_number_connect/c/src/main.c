#include "app.h"

static void print_error(const char *code) {
    printf("%s\n", code);
}

static void do_init(Store *store, History *hist, char *tokens[], int count) {
    int rows = 0;
    int cols = 0;
    int target = 0;
    if (!parse_init(tokens, count, &rows, &cols, &target)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    if (rows < 1 || rows > 20 || cols < 1 || cols > 20) {
        print_error("ERR RANGE");
        return;
    }
    if (target < 1 || target > rows * cols) {
        print_error("ERR RANGE");
        return;
    }
    store_reset(store, rows, cols, target);
    history_clear(hist);
    printf("OK INIT %d %d %d\n", rows, cols, target);
}

static void do_set(Store *store, History *hist, char *tokens[], int count) {
    int r = 0;
    int c = 0;
    int value = 0;
    if (!parse_set(tokens, count, &r, &c, &value)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    const char *error = apply_set(store, hist, r, c, value);
    if (error != NULL) {
        print_error(error);
        return;
    }
    printf("OK SET %d %d %d\n", r, c, value);
}

static void do_step(Store *store, History *hist, char *tokens[], int count) {
    int r = 0;
    int c = 0;
    if (!parse_step(tokens, count, &r, &c)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    const char *error = apply_step(store, hist, r, c);
    if (error != NULL) {
        print_error(error);
        return;
    }
    int complete = analytics_complete(store) ? 1 : 0;
    printf("OK STEP %d %d %d\n", store->path_len, analytics_score(store), complete);
}

static void do_undo(Store *store, History *hist, int count) {
    if (count != 1) {
        print_error("ERR BAD_ARGS");
        return;
    }
    int kind = 0;
    const char *error = history_undo_last(store, hist, &kind);
    if (error != NULL) {
        print_error(error);
        return;
    }
    const char *name = kind == ACTION_SET ? "SET" : "STEP";
    printf("OK UNDO %s\n", name);
}

static void do_query(Store *store, char *tokens[], int count) {
    int r1 = 0;
    int c1 = 0;
    int r2 = 0;
    int c2 = 0;
    if (!parse_query(tokens, count, &r1, &c1, &r2, &c2)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    if (!store->initialized) {
        print_error("ERR NO_INIT");
        return;
    }
    int occupied = 0;
    int total = 0;
    int smallest = 0;
    int largest = 0;
    if (!query_range_stats(store, r1, c1, r2, c2, &occupied, &total, &smallest, &largest)) {
        print_error("ERR RANGE");
        return;
    }
    printf("QUERY %d %d %d %d\n", occupied, total, smallest, largest);
}

static void do_top(Store *store, char *tokens[], int count) {
    int limit = 0;
    if (!parse_top(tokens, count, &limit)) {
        print_error("ERR BAD_ARGS");
        return;
    }
    if (!store->initialized) {
        print_error("ERR NO_INIT");
        return;
    }
    if (limit <= 0) {
        print_error("ERR BAD_ARGS");
        return;
    }
    Candidate result[MAX_CELLS];
    int found = rank_candidates(store, limit, result, MAX_CELLS);
    printf("TOP %d\n", found);
    for (int index = 0; index < found; index += 1) {
        printf("CAND %d %d %d %d %d\n", result[index].rank, result[index].r,
               result[index].c, result[index].value, result[index].mobility);
    }
}

static void do_stats(Store *store, History *hist, int count) {
    if (count != 1) {
        print_error("ERR BAD_ARGS");
        return;
    }
    if (!store->initialized) {
        print_error("ERR NO_INIT");
        return;
    }
    int values[10];
    analytics_stats(store, hist, values);
    printf("STATS");
    for (int index = 0; index < 10; index += 1) {
        printf(" %d", values[index]);
    }
    printf("\n");
}

int main(void) {
    Store store;
    History hist;
    char line[512];
    char *tokens[MAX_TOKENS];
    store.initialized = 0;
    history_init(&hist);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        const char *command = tokens[0];
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "INIT") == 0) {
            do_init(&store, &hist, tokens, count);
        } else if (strcmp(command, "SET") == 0) {
            do_set(&store, &hist, tokens, count);
        } else if (strcmp(command, "STEP") == 0) {
            do_step(&store, &hist, tokens, count);
        } else if (strcmp(command, "UNDO") == 0) {
            do_undo(&store, &hist, count);
        } else if (strcmp(command, "QUERY") == 0) {
            do_query(&store, tokens, count);
        } else if (strcmp(command, "TOP") == 0) {
            do_top(&store, tokens, count);
        } else if (strcmp(command, "STATS") == 0) {
            do_stats(&store, &hist, count);
        } else {
            print_error("ERR UNKNOWN");
        }
    }
    return 0;
}
