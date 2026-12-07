#include "common.h"

static Engine g_engine;

static StatusCode dispatch(const char *line, char lines[][MAX_LINE], int *line_count,
                           int *stop) {
    char tokens[MAX_TOKENS][MAX_TOKEN];
    char verb[MAX_KEY];
    Fields fields;
    int token_count = 0;
    int arg_start = 1;
    int index = 0;
    int count = 0;
    StatusCode status = ST_OK;
    *stop = 0;
    *line_count = 0;
    token_count = lex_tokenize(line, tokens, MAX_TOKENS);
    if (token_count < 0) {
        return ST_SYNTAX;
    }
    if (token_count == 0) {
        return ST_OK;
    }
    status = lex_split(tokens, token_count, verb, &arg_start);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
        *stop = 1;
        return ST_OK;
    }
    status = lex_fields(tokens, arg_start, token_count, &fields);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(verb, "REGISTER") == 0) {
        status = ops_register(&g_engine, &fields, lines[0], MAX_LINE);
        *line_count = 1;
        return status;
    }
    if (strcmp(verb, "CLOSE") == 0) {
        status = ops_close(&g_engine, &fields, lines[0], MAX_LINE);
        *line_count = 1;
        return status;
    }
    if (strcmp(verb, "REFUND") == 0) {
        status = ops_refund(&g_engine, &fields, lines[0], MAX_LINE);
        *line_count = 1;
        return status;
    }
    if (strcmp(verb, "INSPECT") == 0) {
        status = ops_inspect(&g_engine, &fields, lines[0], MAX_LINE);
        *line_count = 1;
        return status;
    }
    if (strcmp(verb, "FILTER") == 0) {
        Deal deals[MAX_DEALS];
        status = srch_select(&g_engine.registry, &fields, deals, &count, MAX_DEALS);
        if (status != ST_OK) {
            return status;
        }
        *line_count = met_selection(deals, count, lines, MAX_LINES);
        return ST_OK;
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        Row rows[MAX_DEALS];
        status = srch_leaderboard(&g_engine.registry, &fields, rows, &count, MAX_DEALS);
        if (status != ST_OK) {
            return status;
        }
        *line_count = met_leaderboard(rows, count, lines, MAX_LINES);
        return ST_OK;
    }
    if (strcmp(verb, "REPORT") == 0) {
        status = lex_require(&fields, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        *line_count = met_report(&g_engine.registry, lines, MAX_LINES);
        return ST_OK;
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        status = ops_rollback(&g_engine, &fields, lines[0], MAX_LINE);
        *line_count = 1;
        return status;
    }
    (void)index;
    return ST_SYNTAX;
}

int main(void) {
    char line[1024];
    char lines[MAX_LINES][MAX_LINE];
    reg_init(&g_engine.registry);
    jrn_init(&g_engine.journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        int stop = 0;
        int count = 0;
        int index = 0;
        StatusCode status = ST_OK;
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        status = dispatch(line, lines, &count, &stop);
        if (stop) {
            return 0;
        }
        if (status != ST_OK) {
            printf("%s\n", status_code_text(status));
            continue;
        }
        for (index = 0; index < count; index += 1) {
            printf("%s\n", lines[index]);
        }
    }
    return 0;
}
