#include "common.h"

static void print_error(const CliError *err) {
    if (err->detail[0] != '\0') {
        printf("ERR %s %s\n", err->code, err->detail);
    } else {
        printf("ERR %s\n", err->code);
    }
}

static int route_command(const char *command, Registry *reg, Journal *journal,
                         const TokenVec *tokens, CliError *err) {
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(reg, journal, tokens, err);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(reg, journal, tokens, err);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(reg, journal, tokens, err);
    }
    if (strcmp(command, "IMPACT") == 0) {
        return srch_impact(reg, tokens, err);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_filter(reg, tokens, err);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(reg, journal, tokens, err);
    }
    lex_fail(err, "UNKNOWN_CMD", command);
    return 0;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[LEX_LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenVec tokens;
        CliError err;
        if (!lex_tokenize(line, &tokens, &err)) {
            print_error(&err);
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        const char *command = tokens.items[0];
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (tokens.count != 1) {
                printf("ERR ARGS %s\n", command);
                continue;
            }
            break;
        }
        if (!route_command(command, &registry, &journal, &tokens, &err)) {
            print_error(&err);
        }
    }
    jrn_destroy(&journal);
    reg_destroy(&registry);
    return 0;
}
