#include "common.h"

static const char *const REPORT_KEYS[1] = {"period"};
static const char *const BOARD_KEYS[2] = {"metric", "k"};

static const char *status_text(StatusCode status)
{
    if (status == ST_BAD_ARG) {
        return "BAD_ARG";
    }
    if (status == ST_BAD_SYNTAX) {
        return "BAD_SYNTAX";
    }
    if (status == ST_NOT_FOUND) {
        return "NOT_FOUND";
    }
    if (status == ST_DUPLICATE) {
        return "DUPLICATE";
    }
    if (status == ST_EMPTY) {
        return "EMPTY";
    }
    return "BAD_ARG";
}

static StatusCode dispatch_report(OperationEngine *engine, const TokenList *tokens,
                                  Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, REPORT_KEYS, 1, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, REPORT_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    const char *label = lex_pair(&pairs, "period");
    Period spec;
    st = srch_parse_period(label, &spec);
    if (st != ST_OK) {
        return st;
    }
    Registry *reg = engine->registry;
    const Entry **selected = NULL;
    if (reg->entry_count > 0) {
        selected = malloc((size_t)reg->entry_count * sizeof(const Entry *));
        if (selected == NULL) {
            return ST_BAD_ARG;
        }
    }
    int count = srch_select(reg, &spec, selected, reg->entry_count);
    Summary summary;
    met_summarize(selected, count, label, &summary);
    met_format_report(&summary, resp);
    free(selected);
    return ST_OK;
}

static StatusCode dispatch_board(OperationEngine *engine, const TokenList *tokens,
                                 Response *resp)
{
    PairList pairs;
    StatusCode st = lex_parse_pairs(tokens, BOARD_KEYS, 2, &pairs);
    if (st != ST_OK) {
        return st;
    }
    st = lex_require(&pairs, BOARD_KEYS, 1);
    if (st != ST_OK) {
        return st;
    }
    int metric = 0;
    if (lex_decode_choice(lex_pair(&pairs, "metric"), DOM_BOARD_METRICS, 3, &metric) != ST_OK) {
        return ST_BAD_ARG;
    }
    long long wanted = DEFAULT_TOP;
    const char *k_text = lex_pair(&pairs, "k");
    if (k_text != NULL && lex_decode_int(k_text, 1, 100, &wanted) != ST_OK) {
        return ST_BAD_ARG;
    }
    RowList rows;
    srch_rows_init(&rows);
    const char *unit = "cents";
    if (metric == 0) {
        srch_spend_rows(engine->registry, &rows);
    } else if (metric == 1) {
        srch_util_rows(engine->registry, &rows);
        unit = "bp";
    } else {
        srch_funded_rows(engine->registry, &rows);
    }
    srch_top_k(&rows, (int)wanted);
    met_format_leaderboard(DOM_BOARD_METRICS[metric], &rows, unit, resp);
    srch_rows_free(&rows);
    return ST_OK;
}

static StatusCode dispatch(OperationEngine *engine, const char *command,
                           const TokenList *tokens, Response *resp)
{
    if (strcmp(command, "REPORT") == 0) {
        return dispatch_report(engine, tokens, resp);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return dispatch_board(engine, tokens, resp);
    }
    return ops_apply(engine, command, tokens, resp);
}

static int handle_line(OperationEngine *engine, const char *raw, Response *resp)
{
    TokenList tokens;
    StatusCode st = lex_tokenize(raw, &tokens);
    if (st != ST_OK) {
        met_respond(resp, "ERR BAD_SYNTAX");
        return 0;
    }
    if (tokens.count == 0) {
        return 0;
    }
    char command[TOKEN_MAX];
    strncpy(command, tokens.items[0], TOKEN_MAX - 1);
    command[TOKEN_MAX - 1] = '\0';
    for (int index = 0; command[index] != '\0'; index++) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return 1;
    }
    st = dispatch(engine, command, &tokens, resp);
    if (st != ST_OK) {
        met_respond(resp, "ERR %s", status_text(st));
    }
    return 0;
}

int main(void)
{
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal, &registry);
    ops_init(&engine, &registry, &journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Response resp;
        resp.count = 0;
        if (handle_line(&engine, line, &resp)) {
            break;
        }
        for (int index = 0; index < resp.count; index++) {
            fputs(resp.lines[index], stdout);
            fputc('\n', stdout);
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
