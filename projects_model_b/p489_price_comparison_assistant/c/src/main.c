#include "common.h"

static StatusCode dispatch(const char *command, char tokens[][LEX_TOKEN_MAX],
                           size_t count, Registry *reg, Journal *journal, bool *stop)
{
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(reg, journal, tokens, count);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(reg, journal, tokens, count);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(reg, journal, tokens, count);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, tokens, count);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(reg, tokens, count);
    }
    if (strcmp(command, "COMPARE") == 0) {
        return srch_compare(reg, tokens, count);
    }
    if (strcmp(command, "REPORT") == 0) {
        return met_report(reg, tokens, count);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (count != 0) {
            return ST_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    return ST_UNKNOWN;
}

int main(void)
{
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[2048];
    bool stop = false;
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        char tokens[LEX_ARRAY_TOKENS][LEX_TOKEN_MAX];
        size_t total = lex_tokenize(line, tokens, LEX_MAX_TOKENS);
        if (total == 0) {
            continue;
        }
        if (total > LEX_MAX_TOKENS) {
            printf("%s\n", dom_code(ST_SYNTAX));
            continue;
        }
        lex_upper(tokens[0]);
        StatusCode status = dispatch(tokens[0], tokens + 1, total - 1,
                                     &registry, &journal, &stop);
        if (status != ST_OK) {
            printf("%s\n", dom_code(status));
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
