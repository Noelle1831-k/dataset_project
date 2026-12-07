#include "common.h"

static void emit_error(Output *output, const char *code, const char *field) {
    char line[OUT_LINE_MAX];
    if (field != NULL) {
        snprintf(line, sizeof(line), "ERR %s %s", code, field);
    } else {
        snprintf(line, sizeof(line), "ERR %s", code);
    }
    out_add(output, line);
}

static void route_mutation(TokenList *tokens, OperationEngine *engine, Output *output) {
    const char *command = tokens->items[0];
    if (strcmp(command, "BUDGET") == 0) {
        if (tokens->count != 3) {
            emit_error(output, "SYNTAX", NULL);
            return;
        }
        if (!lex_valid_period(tokens->items[1])) {
            emit_error(output, "RANGE", "period");
            return;
        }
        int64_t limit = 0;
        if (!lex_parse_int(tokens->items[2], &limit)) {
            emit_error(output, "TYPE", "limit");
            return;
        }
        if (!lex_in_range(limit, 0, MAX_CENTS)) {
            emit_error(output, "RANGE", "limit");
            return;
        }
        ops_set_budget(engine, tokens->items[1], limit, output);
        return;
    }
    if (strcmp(command, "ADD") == 0) {
        if (tokens->count != 7) {
            emit_error(output, "SYNTAX", NULL);
            return;
        }
        int64_t ident = 0;
        if (!lex_parse_int(tokens->items[1], &ident)) {
            emit_error(output, "TYPE", "id");
            return;
        }
        if (!lex_in_range(ident, 1, MAX_ID)) {
            emit_error(output, "RANGE", "id");
            return;
        }
        if (!lex_valid_period(tokens->items[2])) {
            emit_error(output, "RANGE", "period");
            return;
        }
        char category[25];
        if (!lex_normalize_category(tokens->items[3], category)) {
            emit_error(output, "RANGE", "category");
            return;
        }
        int64_t amount = 0;
        if (!lex_parse_int(tokens->items[4], &amount)) {
            emit_error(output, "TYPE", "amount");
            return;
        }
        if (!lex_in_range(amount, 0, MAX_CENTS)) {
            emit_error(output, "RANGE", "amount");
            return;
        }
        int64_t day = 0;
        if (!lex_parse_int(tokens->items[5], &day)) {
            emit_error(output, "TYPE", "day");
            return;
        }
        if (!lex_in_range(day, 1, 31)) {
            emit_error(output, "RANGE", "day");
            return;
        }
        int64_t essential = 0;
        if (!lex_parse_int(tokens->items[6], &essential)) {
            emit_error(output, "TYPE", "essential");
            return;
        }
        if (!lex_in_range(essential, 0, 1)) {
            emit_error(output, "RANGE", "essential");
            return;
        }
        Expense expense;
        dom_make_expense(&expense, ident, tokens->items[2], category,
                         amount, day, essential);
        ops_add(engine, &expense, output);
        return;
    }
    if (strcmp(command, "UPDATE") == 0) {
        if (tokens->count != 6) {
            emit_error(output, "SYNTAX", NULL);
            return;
        }
        int64_t ident = 0;
        if (!lex_parse_int(tokens->items[1], &ident)) {
            emit_error(output, "TYPE", "id");
            return;
        }
        if (!lex_in_range(ident, 1, MAX_ID)) {
            emit_error(output, "RANGE", "id");
            return;
        }
        int64_t amount = 0;
        if (!lex_parse_int(tokens->items[2], &amount)) {
            emit_error(output, "TYPE", "amount");
            return;
        }
        if (!lex_in_range(amount, 0, MAX_CENTS)) {
            emit_error(output, "RANGE", "amount");
            return;
        }
        int64_t day = 0;
        if (!lex_parse_int(tokens->items[3], &day)) {
            emit_error(output, "TYPE", "day");
            return;
        }
        if (!lex_in_range(day, 1, 31)) {
            emit_error(output, "RANGE", "day");
            return;
        }
        char category[25];
        if (!lex_normalize_category(tokens->items[4], category)) {
            emit_error(output, "RANGE", "category");
            return;
        }
        int64_t essential = 0;
        if (!lex_parse_int(tokens->items[5], &essential)) {
            emit_error(output, "TYPE", "essential");
            return;
        }
        if (!lex_in_range(essential, 0, 1)) {
            emit_error(output, "RANGE", "essential");
            return;
        }
        ops_update(engine, ident, amount, day, category, essential, output);
        return;
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (tokens->count != 2) {
            emit_error(output, "SYNTAX", NULL);
            return;
        }
        int64_t ident = 0;
        if (!lex_parse_int(tokens->items[1], &ident)) {
            emit_error(output, "TYPE", "id");
            return;
        }
        if (!lex_in_range(ident, 1, MAX_ID)) {
            emit_error(output, "RANGE", "id");
            return;
        }
        ops_remove(engine, ident, output);
        return;
    }
    emit_error(output, "SYNTAX", NULL);
}

static void route_filter(Registry *registry, TokenList *tokens, Output *output) {
    if (tokens->count < 2) {
        emit_error(output, "SYNTAX", NULL);
        return;
    }
    if (!lex_valid_period(tokens->items[1])) {
        emit_error(output, "RANGE", "period");
        return;
    }
    FilterOptions options;
    const char *bad = NULL;
    if (!lex_parse_filter_options(tokens, 2, &options, &bad)) {
        if (bad != NULL && strcmp(bad, "SYNTAX") != 0) {
            emit_error(output, "ARG", bad);
        } else {
            emit_error(output, "SYNTAX", NULL);
        }
        return;
    }
    if (options.has_min && !lex_in_range(options.min, 0, MAX_CENTS)) {
        emit_error(output, "RANGE", "min");
        return;
    }
    if (options.has_max && !lex_in_range(options.max, 0, MAX_CENTS)) {
        emit_error(output, "RANGE", "max");
        return;
    }
    if (options.has_min && options.has_max && options.min > options.max) {
        emit_error(output, "RANGE", "range");
        return;
    }
    if (options.has_limit && !lex_in_range(options.limit, 1, MAX_FILTER_LIMIT)) {
        emit_error(output, "RANGE", "limit");
        return;
    }
    srch_filter(registry, tokens->items[1], &options, output);
}

void main_route(TokenList *tokens, OperationEngine *engine, Output *output) {
    const char *command = tokens->items[0];
    if (strcmp(command, "BUDGET") == 0 || strcmp(command, "ADD") == 0 ||
        strcmp(command, "UPDATE") == 0 || strcmp(command, "REMOVE") == 0) {
        route_mutation(tokens, engine, output);
    } else if (strcmp(command, "FILTER") == 0) {
        route_filter(engine->registry, tokens, output);
    } else if (strcmp(command, "REPORT") == 0) {
        if (tokens->count != 2) {
            emit_error(output, "SYNTAX", NULL);
        } else if (!lex_valid_period(tokens->items[1])) {
            emit_error(output, "RANGE", "period");
        } else {
            met_report(engine->registry, tokens->items[1], output);
        }
    } else if (strcmp(command, "ROLLBACK") == 0) {
        if (tokens->count != 2) {
            emit_error(output, "SYNTAX", NULL);
            return;
        }
        int64_t steps = 0;
        if (!lex_parse_int(tokens->items[1], &steps)) {
            emit_error(output, "TYPE", "steps");
            return;
        }
        if (!lex_in_range(steps, 1, MAX_STEPS)) {
            emit_error(output, "RANGE", "steps");
            return;
        }
        jrn_rollback(engine->journal, engine->registry, steps, output);
    } else {
        emit_error(output, "SYNTAX", NULL);
    }
}

int main_run(FILE *input, FILE *output) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OperationEngine engine;
    ops_init(&engine, &registry, &journal);
    char raw[512];
    Output produced;
    out_reset(&produced);
    while (fgets(raw, sizeof(raw), input) != NULL) {
        TokenList tokens;
        if (!lex_tokenize(raw, &tokens)) {
            emit_error(&produced, "SYNTAX", NULL);
        } else if (tokens.count == 0) {
            continue;
        } else if (strcmp(tokens.items[0], "EXIT") == 0 ||
                   strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        } else {
            main_route(&tokens, &engine, &produced);
        }
        for (size_t index = 0; index < produced.count; ++index) {
            fprintf(output, "%s\n", produced.lines[index]);
        }
        out_reset(&produced);
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}

int main(void) {
    return main_run(stdin, stdout);
}
