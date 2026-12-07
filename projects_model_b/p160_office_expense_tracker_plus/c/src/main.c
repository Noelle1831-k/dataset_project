#include "common.h"

static void uppercase(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

static bool blank_line(const char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        if (!isspace((unsigned char)text[index])) {
            return false;
        }
    }
    return true;
}

static StatusCode dispatch_report(const LexLine *line, Registry *registry) {
    if (line->argc == 0) {
        return ST_SYNTAX;
    }
    char mode[LEX_TOKEN_CAP];
    snprintf(mode, sizeof(mode), "%s", line->args[0]);
    uppercase(mode);
    if (strcmp(mode, "FILTER") == 0) {
        if (line->argc != 4) {
            return ST_SYNTAX;
        }
        char scope[DOM_TOKEN_CAP];
        int64_t minimum = 0;
        int64_t maximum = 0;
        StatusCode status = lex_decode_scope(line->args[1], scope);
        if (status == ST_OK) {
            status = lex_decode_amount(line->args[2], &minimum);
        }
        if (status == ST_OK) {
            status = lex_decode_amount(line->args[3], &maximum);
        }
        if (status != ST_OK) {
            return status;
        }
        if (minimum > maximum) {
            return ST_BAD_ARG;
        }
        size_t count = 0;
        DomExpense *items = srch_filter(registry, scope, minimum, maximum, &count);
        met_print_filter(items, count);
        free(items);
        return ST_OK;
    }
    if (strcmp(mode, "STATS") == 0) {
        if (line->argc != 2) {
            return ST_SYNTAX;
        }
        char scope[DOM_TOKEN_CAP];
        StatusCode status = lex_decode_scope(line->args[1], scope);
        if (status != ST_OK) {
            return status;
        }
        int64_t budget = strcmp(scope, "*") == 0 ? UNSET_BUDGET : reg_budget_for(registry, scope);
        size_t count = 0;
        DomExpense *items = srch_filter(registry, scope, 0, MAX_AMOUNT, &count);
        met_print_stats(scope, items, count, budget);
        free(items);
        return ST_OK;
    }
    if (strcmp(mode, "TOP") == 0) {
        if (line->argc != 2) {
            return ST_SYNTAX;
        }
        int limit = 0;
        StatusCode status = lex_decode_top(line->args[1], &limit);
        if (status != ST_OK) {
            return status;
        }
        size_t count = 0;
        CategoryRow *rows = srch_ranked(registry, limit, &count);
        met_print_top(rows, count);
        free(rows);
        return ST_OK;
    }
    if (strcmp(mode, "CATEGORIES") == 0) {
        if (line->argc != 1) {
            return ST_SYNTAX;
        }
        met_print_categories(registry);
        return ST_OK;
    }
    return ST_SYNTAX;
}

static StatusCode dispatch(const LexLine *line, Registry *registry,
                           JournalLog *journal, bool *stop) {
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        StatusCode status = lex_expect_arity(line->argc, 0, 0);
        if (status == ST_OK) {
            *stop = true;
        }
        return status;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        if (lex_expect_arity(line->argc, 3, 3) != ST_OK) {
            return ST_SYNTAX;
        }
        char id[DOM_TOKEN_CAP];
        char category[DOM_TOKEN_CAP];
        int64_t amount = 0;
        StatusCode status = lex_decode_id(line->args[0], id);
        if (status == ST_OK) {
            status = lex_decode_id(line->args[1], category);
        }
        if (status == ST_OK) {
            status = lex_decode_amount(line->args[2], &amount);
        }
        return status == ST_OK ? ops_register(registry, journal, id, category, amount) : status;
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        if (lex_expect_arity(line->argc, 2, 3) != ST_OK) {
            return ST_SYNTAX;
        }
        char id[DOM_TOKEN_CAP];
        char category[DOM_TOKEN_CAP];
        bool change = line->argc == 3;
        int64_t amount = 0;
        StatusCode status = lex_decode_id(line->args[0], id);
        if (status == ST_OK) {
            status = lex_decode_amount(line->args[1], &amount);
        }
        if (status == ST_OK && change) {
            status = lex_decode_id(line->args[2], category);
        }
        return status == ST_OK
                   ? ops_update(registry, journal, id, amount, category, change)
                   : status;
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        if (lex_expect_arity(line->argc, 1, 1) != ST_OK) {
            return ST_SYNTAX;
        }
        char id[DOM_TOKEN_CAP];
        StatusCode status = lex_decode_id(line->args[0], id);
        return status == ST_OK ? ops_remove(registry, journal, id) : status;
    }
    if (strcmp(line->command, "BUDGET") == 0) {
        if (lex_expect_arity(line->argc, 2, 2) != ST_OK) {
            return ST_SYNTAX;
        }
        char category[DOM_TOKEN_CAP];
        int64_t limit = 0;
        StatusCode status = lex_decode_id(line->args[0], category);
        if (status == ST_OK) {
            status = lex_decode_amount(line->args[1], &limit);
        }
        return status == ST_OK ? ops_budget(registry, journal, category, limit) : status;
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        if (lex_expect_arity(line->argc, 1, 1) != ST_OK) {
            return ST_SYNTAX;
        }
        int steps = 0;
        StatusCode status = lex_decode_steps(line->args[0], &steps);
        return status == ST_OK ? ops_rollback(registry, journal, steps) : status;
    }
    if (strcmp(line->command, "REPORT") == 0) {
        return dispatch_report(line, registry);
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    JournalLog journal;
    reg_init(&registry);
    jrn_init(&journal);
    char input[8192];
    bool stop = false;
    while (!stop && fgets(input, sizeof(input), stdin) != NULL) {
        if (blank_line(input)) {
            continue;
        }
        LexLine line;
        StatusCode status = lex_parse(input, &line);
        if (status == ST_SYNTAX) {
            printf("ERR SYNTAX\n");
            continue;
        }
        status = dispatch(&line, &registry, &journal, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_text(status));
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
