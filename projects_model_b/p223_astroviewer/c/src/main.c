#include "common.h"

StatusCode handle_command(Registry *reg, Journal *journal, TokenList *tokens,
                          Fault *fault, bool *stop) {
    char verb[32];
    TokenList args;
    size_t len = strlen(tokens->items[0]);
    if (len >= sizeof verb) {
        fault_raise(fault, "UNKNOWN_CMD");
        return ST_BAD_ARG;
    }
    memcpy(verb, tokens->items[0], len + 1);
    text_upper(verb);
    if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
        *stop = true;
        return ST_OK;
    }
    args.count = tokens->count - 1;
    for (int i = 1; i < tokens->count; ++i) {
        args.items[i - 1] = tokens->items[i];
    }
    if (strcmp(verb, "REGISTER") == 0) {
        return ops_register(reg, journal, &args, fault);
    }
    if (strcmp(verb, "UPDATE") == 0) {
        return ops_update(reg, journal, &args, fault);
    }
    if (strcmp(verb, "REMOVE") == 0) {
        return ops_remove(reg, journal, &args, fault);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, &args, fault);
    }
    if (strcmp(verb, "FILTER") == 0) {
        return srch_run_filter(reg, &args, fault);
    }
    if (strcmp(verb, "TOP") == 0) {
        return srch_run_top(reg, &args, fault);
    }
    if (strcmp(verb, "REPORT") == 0) {
        return met_run_report(reg, &args, fault);
    }
    fault_raise(fault, "UNKNOWN_CMD");
    return ST_BAD_ARG;
}

int main(void) {
    static Registry reg;
    Journal journal;
    char line[ASTRA_LINE_MAX];
    reg_init(&reg);
    if (jrn_init(&journal) != 0) {
        fprintf(stderr, "journal allocation failed\n");
        return 1;
    }
    while (fgets(line, (int)sizeof line, stdin) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        Fault fault;
        TokenList tokens;
        bool stop = false;
        fault_clear(&fault);
        if (lex_tokenize(line, &tokens, &fault) != ST_OK) {
            printf("ERR %s\n", fault.code);
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        if (handle_command(&reg, &journal, &tokens, &fault, &stop) != ST_OK) {
            printf("ERR %s\n", fault.code != NULL ? fault.code : "SYNTAX");
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    return 0;
}
