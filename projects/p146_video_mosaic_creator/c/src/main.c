#include "app.h"

static int numeric_command(Store *store, const TokenList *tokens, Err *err) {
    const char *command = tokens->words[0];
    if (strcmp(command, "ADD") == 0) {
        if (!expect_argc(tokens, 5, err)) {
            return 0;
        }
        if (!check_id(tokens->words[1], err) || !check_id(tokens->words[2], err)) {
            return 0;
        }
        int cell = 0;
        int duration = 0;
        int speed = 0;
        if (!parse_integer(tokens->words[3], 0, 63, &cell, err) ||
            !parse_integer(tokens->words[4], 100, 600000, &duration, err) ||
            !parse_integer(tokens->words[5], 250, 40000, &speed, err)) {
            return 0;
        }
        return add_clip_command(store, tokens->words[1], tokens->words[2],
                                cell, duration, speed, err);
    }
    if (strcmp(command, "MOVE") == 0) {
        if (!expect_argc(tokens, 2, err)) {
            return 0;
        }
        if (!check_id(tokens->words[1], err)) {
            return 0;
        }
        int cell = 0;
        if (!parse_integer(tokens->words[2], 0, 63, &cell, err)) {
            return 0;
        }
        return move_clip_command(store, tokens->words[1], cell, err);
    }
    if (strcmp(command, "UPDATE") == 0) {
        if (!expect_argc(tokens, 3, err)) {
            return 0;
        }
        if (!check_id(tokens->words[1], err)) {
            return 0;
        }
        int duration = 0;
        int speed = 0;
        if (!parse_integer(tokens->words[2], 100, 600000, &duration, err) ||
            !parse_integer(tokens->words[3], 250, 40000, &speed, err)) {
            return 0;
        }
        return update_clip_command(store, tokens->words[1], duration, speed, err);
    }
    return -1;
}

static int query_command(Store *store, const TokenList *tokens, Err *err) {
    if (tokens->count == 2) {
        if (!check_id(tokens->words[1], err)) {
            return 0;
        }
        return query_report(store, tokens->words[1], "", 0, 0, err);
    }
    if (tokens->count != 5) {
        return fail(err, "SYNTAX");
    }
    if (!check_id(tokens->words[1], err)) {
        return 0;
    }
    const char *field = tokens->words[2];
    if (strcmp(field, "cell") != 0 && strcmp(field, "duration") != 0 &&
        strcmp(field, "speed") != 0) {
        return fail(err, "ARGS");
    }
    int low = 0;
    int high = 0;
    if (!parse_integer(tokens->words[3], 0, 1000000000, &low, err) ||
        !parse_integer(tokens->words[4], 0, 1000000000, &high, err)) {
        return 0;
    }
    if (low > high) {
        return fail(err, "ARGS");
    }
    return query_report(store, tokens->words[1], field, low, high, err);
}

int dispatch(Store *store, const char *line, Err *err) {
    TokenList tokens;
    if (!tokenize_line(line, &tokens)) {
        return fail(err, "SYNTAX");
    }
    if (tokens.count == 0) {
        return 1;
    }
    const char *command = tokens.words[0];
    if (strcmp(command, "CREATE") == 0) {
        if (!expect_argc(&tokens, 3, err) || !check_id(tokens.words[1], err)) {
            return 0;
        }
        int rows = 0;
        int cols = 0;
        if (!parse_integer(tokens.words[2], 1, 8, &rows, err) ||
            !parse_integer(tokens.words[3], 1, 8, &cols, err)) {
            return 0;
        }
        return create_project(store, tokens.words[1], rows, cols, err);
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (!expect_argc(&tokens, 1, err) || !check_id(tokens.words[1], err)) {
            return 0;
        }
        return remove_clip_command(store, tokens.words[1], err);
    }
    if (strcmp(command, "UNDO") == 0) {
        if (!expect_argc(&tokens, 0, err)) {
            return 0;
        }
        const char *kind = history_undo(store, err);
        if (kind == NULL) {
            return 0;
        }
        printf("OK UNDO %s\n", kind);
        return 1;
    }
    if (strcmp(command, "QUERY") == 0) {
        return query_command(store, &tokens, err);
    }
    if (strcmp(command, "RANK") == 0) {
        if (!expect_argc(&tokens, 2, err) || !check_id(tokens.words[1], err)) {
            return 0;
        }
        int limit = 0;
        if (!parse_integer(tokens.words[2], 1, 1024, &limit, err)) {
            return 0;
        }
        return rank_report(store, tokens.words[1], limit, err);
    }
    if (strcmp(command, "STATS") == 0) {
        if (!expect_argc(&tokens, 1, err) || !check_id(tokens.words[1], err)) {
            return 0;
        }
        return stats_report(store, tokens.words[1], err);
    }
    int numeric = numeric_command(store, &tokens, err);
    if (numeric >= 0) {
        return numeric;
    }
    return fail(err, "SYNTAX");
}

int run_cli(void) {
    Store store;
    memset(&store, 0, sizeof(store));
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        if (!tokenize_line(line, &tokens)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 1 && strcmp(tokens.words[0], "QUIT") == 0) {
            break;
        }
        if (tokens.count == 0) {
            continue;
        }
        Err err;
        err_clear(&err);
        if (!dispatch(&store, line, &err)) {
            printf("ERR %s\n", err.code);
        }
    }
    return 0;
}

int main(void) {
    return run_cli();
}
