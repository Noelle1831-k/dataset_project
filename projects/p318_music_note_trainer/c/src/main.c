#include "app.h"

static const char *read_fields(char **args, int count, long long *values) {
    if (count < 0) {
        return "ERR SYNTAX";
    }
    if (!parse_integers(args, count, values)) {
        return "ERR TYPE";
    }
    return NULL;
}

static void handle_add(Store *store, History *history, char **args, int count) {
    long long values[4];
    if (count != 4) {
        puts("ERR SYNTAX");
        return;
    }
    const char *error = read_fields(args, count, values);
    if (error != NULL) {
        puts(error);
        return;
    }
    if (!in_range(values[0], 1, 999999) || !in_range(values[1], 0, 11)) {
        puts("ERR RANGE");
        return;
    }
    if (!in_range(values[2], 1, 12) || !in_range(values[3], 1, 5)) {
        puts("ERR RANGE");
        return;
    }
    char result[160];
    add_exercise(store, history, (int)values[0], (int)values[1],
                 (int)values[2], (int)values[3], result, sizeof(result));
    puts(result);
}

static void handle_answer(Store *store, History *history, char **args, int count) {
    long long values[2];
    if (count != 2) {
        puts("ERR SYNTAX");
        return;
    }
    const char *error = read_fields(args, count, values);
    if (error != NULL) {
        puts(error);
        return;
    }
    if (!in_range(values[0], 1, 999999) || !in_range(values[1], 0, 11)) {
        puts("ERR RANGE");
        return;
    }
    char result[160];
    answer_exercise(store, history, (int)values[0], (int)values[1],
                    result, sizeof(result));
    puts(result);
}

static void handle_update(Store *store, History *history, char **args, int count) {
    long long values[4];
    if (count != 4) {
        puts("ERR SYNTAX");
        return;
    }
    const char *error = read_fields(args, count, values);
    if (error != NULL) {
        puts(error);
        return;
    }
    if (!in_range(values[0], 1, 999999) || !in_range(values[1], 0, 11)) {
        puts("ERR RANGE");
        return;
    }
    if (!in_range(values[2], 1, 12) || !in_range(values[3], 1, 5)) {
        puts("ERR RANGE");
        return;
    }
    char result[160];
    update_exercise(store, history, (int)values[0], (int)values[1],
                    (int)values[2], (int)values[3], result, sizeof(result));
    puts(result);
}

static void handle_delete(Store *store, History *history, char **args, int count) {
    long long values[1];
    if (count != 1) {
        puts("ERR SYNTAX");
        return;
    }
    const char *error = read_fields(args, count, values);
    if (error != NULL) {
        puts(error);
        return;
    }
    if (!in_range(values[0], 1, 999999)) {
        puts("ERR RANGE");
        return;
    }
    char result[160];
    delete_exercise(store, history, (int)values[0], result, sizeof(result));
    puts(result);
}

static void handle_rank(Store *store, char **args, int count) {
    long long values[3];
    if (count != 3) {
        puts("ERR SYNTAX");
        return;
    }
    const char *error = read_fields(args, count, values);
    if (error != NULL) {
        puts(error);
        return;
    }
    int valid = in_range(values[0], 1, 5) && in_range(values[1], 1, 5)
        && in_range(values[2], 0, 100000) && values[0] <= values[1];
    if (!valid) {
        puts("ERR RANGE");
        return;
    }
    Exercise *rows[MAX_ITEMS];
    int total = query_matching(store, (int)values[0], (int)values[1], rows);
    ranking_sort(rows, total);
    int display = total;
    if (values[2] > 0 && values[2] < display) {
        display = (int)values[2];
    }
    printf("RANK %d\n", display);
    int index = 0;
    while (index < display) {
        char row[160];
        format_rank_row(rows[index], row, sizeof(row));
        puts(row);
        index += 1;
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        const char *command = tokens[0];
        int argsCount = count - 1;
        char **args = &tokens[1];
        if (strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "ADD") == 0) {
            handle_add(&store, &history, args, argsCount);
        } else if (strcmp(command, "ANSWER") == 0) {
            handle_answer(&store, &history, args, argsCount);
        } else if (strcmp(command, "UPDATE") == 0) {
            handle_update(&store, &history, args, argsCount);
        } else if (strcmp(command, "DELETE") == 0) {
            handle_delete(&store, &history, args, argsCount);
        } else if (strcmp(command, "UNDO") == 0) {
            if (argsCount != 0) {
                puts("ERR SYNTAX");
            } else if (!history_undo(&store, &history)) {
                puts("ERR EMPTY_HISTORY");
            } else {
                puts("OK UNDO");
            }
        } else if (strcmp(command, "RANK") == 0) {
            handle_rank(&store, args, argsCount);
        } else if (strcmp(command, "STATS") == 0) {
            if (argsCount != 0) {
                puts("ERR SYNTAX");
            } else {
                char result[256];
                format_stats(&store, result, sizeof(result));
                puts(result);
            }
        } else {
            puts("ERR SYNTAX");
        }
    }
    history_free(&history);
    return 0;
}
