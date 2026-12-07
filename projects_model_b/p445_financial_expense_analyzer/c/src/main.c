#include "common.h"

void resp_init(CommandResult *result) {
    result->count = 0;
    result->stop = false;
}

void resp_push(CommandResult *result, const char *line) {
    if (result->count < OUT_MAX_LINES) {
        snprintf(result->lines[result->count], OUT_LINE_MAX, "%s", line);
        result->count += 1;
    }
}

static void route_error(CommandResult *result, const char *error) {
    resp_init(result);
    resp_push(result, error);
}

static size_t arity_error(int token_count, size_t exact) {
    if ((size_t)token_count < exact) {
        return 1;
    }
    if ((size_t)token_count > exact) {
        return 2;
    }
    return 0;
}

static void handle_report(OperationEngine *engine, const Token *tokens,
                          int token_count, CommandResult *result) {
    if (token_count < 2) {
        route_error(result, "ERR SYNTAX");
        return;
    }
    const char *mode = tokens[1].text;
    if (strcmp(mode, "SUMMARY") == 0) {
        if (token_count > 2) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        met_summary(&engine->registry, result);
        return;
    }
    if (strcmp(mode, "CATEGORY") == 0) {
        if (token_count < 3) {
            route_error(result, "ERR SYNTAX");
            return;
        }
        if (token_count > 3) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        if (!lex_valid_category(&tokens[2])) {
            route_error(result, "ERR BAD_CATEGORY");
            return;
        }
        CategoryName names[MAX_CATEGORIES];
        int name_count = reg_names(&engine->registry, names, MAX_CATEGORIES);
        bool found = false;
        for (int i = 0; i < name_count; ++i) {
            if (strcmp(names[i].name, tokens[2].text) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            route_error(result, "ERR NOT_FOUND");
            return;
        }
        met_category(&engine->registry, tokens[2].text, result);
        return;
    }
    if (strcmp(mode, "TOP") == 0) {
        if (token_count < 3) {
            route_error(result, "ERR SYNTAX");
            return;
        }
        if (token_count > 3) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        int64_t limit = 0;
        const char *error = NULL;
        if (lex_decode_positive(&tokens[2], 1000000LL, "ERR BAD_K",
                                &limit, &error) != ST_OK) {
            route_error(result, error);
            return;
        }
        if (limit == 0) {
            route_error(result, "ERR EMPTY");
            return;
        }
        met_render_top(&engine->registry, limit, result);
        return;
    }
    route_error(result, "ERR BAD_MODE");
}

void route_line(OperationEngine *engine, const char *line, CommandResult *result) {
    Token tokens[TOKEN_MAX];
    resp_init(result);
    int token_count = lex_tokenize(line, tokens, TOKEN_MAX);
    if (token_count == 0) {
        return;
    }
    const char *command = tokens[0].text;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (token_count > 1) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        resp_init(result);
        resp_push(result, "BYE");
        result->stop = true;
        return;
    }
    const char *error = NULL;
    if (strcmp(command, "BUDGET") == 0) {
        size_t bad = arity_error(token_count, 3);
        if (bad == 1) {
            route_error(result, "ERR SYNTAX");
            return;
        }
        if (bad == 2) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        if (!lex_valid_category(&tokens[1])) {
            route_error(result, "ERR BAD_CATEGORY");
            return;
        }
        int64_t limit = 0;
        if (lex_decode_positive(&tokens[2], 1000000000LL, "ERR BAD_LIMIT",
                                &limit, &error) != ST_OK) {
            route_error(result, error);
            return;
        }
        if (ops_budget(engine, tokens[1].text, limit, result, &error) != ST_OK) {
            route_error(result, error);
        }
        return;
    }
    if (strcmp(command, "REGISTER") == 0) {
        size_t bad = arity_error(token_count, 5);
        if (bad == 1) {
            route_error(result, "ERR SYNTAX");
            return;
        }
        if (bad == 2) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        if (!lex_valid_id(&tokens[1])) {
            route_error(result, "ERR BAD_ID");
            return;
        }
        if (!lex_valid_category(&tokens[2])) {
            route_error(result, "ERR BAD_CATEGORY");
            return;
        }
        int64_t amount = 0;
        int64_t day = 0;
        if (lex_decode_positive(&tokens[3], 1000000000LL, "ERR BAD_AMOUNT",
                                &amount, &error) != ST_OK) {
            route_error(result, error);
            return;
        }
        if (lex_decode_int(&tokens[4], 1, 366, "ERR BAD_DAY", &day, &error) != ST_OK) {
            route_error(result, error);
            return;
        }
        if (ops_register(engine, tokens[1].text, tokens[2].text, amount,
                         (int)day, result, &error) != ST_OK) {
            route_error(result, error);
        }
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        size_t bad = arity_error(token_count, 4);
        if (bad == 1) {
            route_error(result, "ERR SYNTAX");
            return;
        }
        if (bad == 2) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        if (!lex_valid_id(&tokens[1])) {
            route_error(result, "ERR BAD_ID");
            return;
        }
        int64_t amount = 0;
        int64_t day = 0;
        if (lex_decode_positive(&tokens[2], 1000000000LL, "ERR BAD_AMOUNT",
                                &amount, &error) != ST_OK) {
            route_error(result, error);
            return;
        }
        if (lex_decode_int(&tokens[3], 1, 366, "ERR BAD_DAY", &day, &error) != ST_OK) {
            route_error(result, error);
            return;
        }
        if (ops_update(engine, tokens[1].text, amount, (int)day, result, &error) != ST_OK) {
            route_error(result, error);
        }
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        size_t bad = arity_error(token_count, 2);
        if (bad == 1) {
            route_error(result, "ERR SYNTAX");
            return;
        }
        if (bad == 2) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        if (!lex_valid_id(&tokens[1])) {
            route_error(result, "ERR BAD_ID");
            return;
        }
        if (ops_remove(engine, tokens[1].text, result, &error) != ST_OK) {
            route_error(result, error);
        }
        return;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        size_t bad = arity_error(token_count, 2);
        if (bad == 1) {
            route_error(result, "ERR SYNTAX");
            return;
        }
        if (bad == 2) {
            route_error(result, "ERR TOO_MANY");
            return;
        }
        int64_t steps = 0;
        if (lex_decode_positive(&tokens[1], (int64_t)jrn_size(&engine->journal),
                                "ERR BAD_STEPS", &steps, &error) != ST_OK) {
            route_error(result, error);
            return;
        }
        if (ops_rollback(engine, steps, result, &error) != ST_OK) {
            route_error(result, error);
        }
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        handle_report(engine, tokens, token_count, result);
        return;
    }
    route_error(result, "ERR UNKNOWN_COMMAND");
}

void run_engine(void) {
    OperationEngine engine;
    CommandResult result;
    ops_init(&engine);
    char physical[8192];
    bool stopped = false;
    while (!stopped && fgets(physical, sizeof(physical), stdin) != NULL) {
        route_line(&engine, physical, &result);
        for (int i = 0; i < result.count; ++i) {
            printf("%s\n", result.lines[i]);
        }
        stopped = result.stop;
    }
}

int main(void) {
    run_engine();
    return 0;
}
