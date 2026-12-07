#include "common.h"

static void print_lex_error(LexStatus status) {
    if (status == LEX_RANGE) {
        printf("ERR RANGE\n");
    } else {
        printf("ERR SYNTAX\n");
    }
}

static int is_blank(const char *line) {
    for (size_t index = 0; line[index] != '\0'; index++) {
        if (!isspace((unsigned char)line[index])) {
            return 0;
        }
    }
    return 1;
}

static int dispatch(OperationEngine *engine, Registry *registry,
                    Journal *journal, TokenList *tokens) {
    char *command = tokens->words[0];
    int args = tokens->count - 1;
    if (strcmp(command, "REGISTER") == 0) {
        if (args != 6) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        OpResult result;
        ops_register(engine, tokens, &result);
        if (result.ok) {
            printf("%s\n", result.line);
        } else {
            printf("ERR %s\n", result.code);
        }
    } else if (strcmp(command, "MUSTER") == 0) {
        if (args != 2) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        OpResult result;
        ops_muster(engine, tokens, &result);
        if (result.ok) {
            printf("%s\n", result.line);
        } else {
            printf("ERR %s\n", result.code);
        }
    } else if (strcmp(command, "MARCH") == 0) {
        if (args != 3) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        OpResult result;
        ops_march(engine, tokens, &result);
        if (result.ok) {
            printf("%s\n", result.line);
        } else {
            printf("ERR %s\n", result.code);
        }
    } else if (strcmp(command, "FILTER") == 0) {
        const char *error = NULL;
        if (!srch_render_filter(registry, tokens, 1, &error)) {
            printf("ERR %s\n", error);
        }
    } else if (strcmp(command, "REPORT") == 0) {
        if (args > 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        int64_t limit = 3;
        if (args == 1) {
            LexStatus status = lex_bounded_int(tokens->words[1], 1, 10,
                                               &limit);
            if (status != LEX_OK) {
                print_lex_error(status);
                return 0;
            }
        }
        Province *ranked = NULL;
        size_t ranked_count = 0;
        srch_top(registry, (size_t)limit, &ranked, &ranked_count);
        met_render_report(registry, ranked, ranked_count);
        free(ranked);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        if (args != 1) {
            printf("ERR SYNTAX\n");
            return 0;
        }
        int64_t steps = 0;
        LexStatus status = lex_bounded_int(tokens->words[1], 0, 10000, &steps);
        if (status != LEX_OK) {
            print_lex_error(status);
            return 0;
        }
        size_t depth = 0;
        if (jrn_rollback(journal, registry, steps, &depth) != 0) {
            printf("ERR RANGE\n");
        } else {
            printf("OK ROLLBACK %" PRId64 " %zu\n", steps, depth);
        }
    } else {
        printf("ERR SYNTAX\n");
    }
    return 0;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (is_blank(line)) {
            continue;
        }
        TokenList tokens;
        LexStatus status = lex_tokenize(line, &tokens);
        if (status == LEX_EMPTY) {
            continue;
        }
        if (status != LEX_OK) {
            print_lex_error(status);
            continue;
        }
        lex_uppercase(tokens.words[0]);
        if (strcmp(tokens.words[0], "EXIT") == 0 ||
            strcmp(tokens.words[0], "QUIT") == 0) {
            break;
        }
        dispatch(&engine, &registry, &journal, &tokens);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
