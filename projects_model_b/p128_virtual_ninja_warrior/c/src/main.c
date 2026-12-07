#include "common.h"

static Status dispatch(OpsContext *ops, char **tokens, size_t count, bool *stop)
{
    char **args;
    size_t argc;
    Status status;
    int64_t value;
    FilterStatus wanted;

    *stop = false;
    if (count == 0) {
        return ST_OK;
    }
    args = tokens + 1;
    argc = count - 1;
    if (lex_word_eq(tokens[0], "EXIT") || lex_word_eq(tokens[0], "QUIT")) {
        *stop = true;
        return ST_OK;
    }
    if (lex_word_eq(tokens[0], "REGISTER")) {
        return ops_register(ops, args, argc);
    }
    if (lex_word_eq(tokens[0], "UPDATE")) {
        return ops_update(ops, args, argc);
    }
    if (lex_word_eq(tokens[0], "REMOVE")) {
        return ops_remove(ops, args, argc);
    }
    if (lex_word_eq(tokens[0], "MOVE")) {
        return ops_move(ops, args, argc);
    }
    if (lex_word_eq(tokens[0], "ROLLBACK")) {
        return ops_rollback(ops, args, argc);
    }
    if (lex_word_eq(tokens[0], "FILTER")) {
        status = lex_require_arity(argc, 2);
        if (status != ST_OK) {
            return status;
        }
        status = lex_parse_int(args[0], 0, 1000000000, &value);
        if (status != ST_OK) {
            return status;
        }
        status = lex_parse_status(args[1], &wanted);
        if (status != ST_OK) {
            return status;
        }
        srch_filter(&ops->registry, value, wanted);
        return ST_OK;
    }
    if (lex_word_eq(tokens[0], "RANK")) {
        status = lex_require_arity(argc, 1);
        if (status != ST_OK) {
            return status;
        }
        status = lex_parse_int(args[0], 1, 1000, &value);
        if (status != ST_OK) {
            return status;
        }
        srch_rank(&ops->registry, value);
        return ST_OK;
    }
    if (lex_word_eq(tokens[0], "REPORT")) {
        status = lex_require_arity(argc, 0);
        if (status != ST_OK) {
            return status;
        }
        met_report(&ops->registry);
        return ST_OK;
    }
    return ST_UNKNOWN_CMD;
}

int main(void)
{
    static char line[LEX_LINE_CAP];
    char *tokens[LEX_TOKEN_CAP];
    OpsContext ops;
    bool running = true;

    ops_init(&ops);
    while (running && lex_read_line(stdin, line, sizeof(line))) {
        size_t count;
        Status status;
        bool stop = false;

        lex_trim(line);
        if (line[0] == '\0') {
            continue;
        }
        count = lex_split(line, tokens, LEX_TOKEN_CAP);
        status = dispatch(&ops, tokens, count, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
        }
        if (stop) {
            running = false;
        }
    }
    return 0;
}
