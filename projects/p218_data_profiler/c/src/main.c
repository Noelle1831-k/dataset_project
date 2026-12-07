#include "app.h"

static void print_rows(const char *label, const Record *rows, int count) {
    printf("%s %d\n", label, count);
    for (int i = 0; i < count; i += 1) {
        if (rows[i].score < 0) {
            printf("ROW %d %s _ %s\n", rows[i].id, rows[i].name, rows[i].city);
        } else {
            printf("ROW %d %s %d %s\n", rows[i].id, rows[i].name, rows[i].score,
                rows[i].city);
        }
    }
}

static const char *handle_query(const Store *store, char args[][MAX_WORD]) {
    const char *field = args[0];
    const char *op = args[1];
    const char *target = args[2];
    if (!valid_field(field)) {
        return "ERR FIELD";
    }
    if (strcmp(field, "score") == 0) {
        if (strcmp(op, "=") != 0 && strcmp(op, "!=") != 0 &&
            strcmp(op, "<") != 0 && strcmp(op, "<=") != 0 &&
            strcmp(op, ">") != 0 && strcmp(op, ">=") != 0) {
            return "ERR OP";
        }
        long long value = 0;
        if (strcmp(target, "_") != 0 && !parse_integer(target, &value)) {
            return "ERR VALUE";
        }
    } else if (strcmp(op, "=") != 0 && strcmp(op, "!=") != 0 &&
        strcmp(op, "~") != 0) {
        return "ERR OP";
    }
    Record matches[MAX_RECORDS];
    int count = run_query(store, field, op, target, matches);
    print_rows("MATCH", matches, count);
    return NULL;
}

static void dispatch(Store *store, History *history, ParsedCommand *parsed) {
    char msg[64];
    const char *result = NULL;
    if (strcmp(parsed->command, "CREATE") == 0) {
        result = create_row(store, history, parsed->args, msg);
    } else if (strcmp(parsed->command, "UPDATE") == 0) {
        result = update_row(store, history, parsed->args, msg);
    } else if (strcmp(parsed->command, "DELETE") == 0) {
        result = delete_row(store, history, parsed->args, msg);
    } else if (strcmp(parsed->command, "UNDO") == 0) {
        result = apply_undo(store, history, msg);
    } else if (strcmp(parsed->command, "QUERY") == 0) {
        result = handle_query(store, parsed->args);
    } else if (strcmp(parsed->command, "RANK") == 0) {
        int limit = 0;
        if (!parse_limit(parsed->args[0], &limit)) {
            printf("ERR K\n");
            return;
        }
        Record ranked[MAX_RECORDS];
        int count = rank_rows(store, limit, ranked);
        print_rows("RANK", ranked, count);
        return;
    } else if (strcmp(parsed->command, "PROFILE") == 0) {
        print_profile(store);
        return;
    }
    if (result != NULL) {
        printf("%s\n", result);
    }
}

int main(void) {
    Store store;
    History history;
    store_init(&store);
    history_init(&history);
    char line[MAX_WORD * 3];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[MAX_ARGS][MAX_WORD];
        int count = split_line(line, tokens, MAX_ARGS);
        if (count == 0) {
            continue;
        }
        ParsedCommand parsed;
        parse_command(tokens, count, &parsed);
        if (!parsed.valid) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        dispatch(&store, &history, &parsed);
    }
    return 0;
}
