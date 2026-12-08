#include "common.h"

static void main_error(const LexError *error, char *out, size_t cap) {
    if (strcmp(error->code, "ARG") == 0) {
        snprintf(out, cap, "ERR ARG field=%s", error->field);
    } else if (strcmp(error->code, "UNKNOWN") == 0) {
        snprintf(out, cap, "ERR UNKNOWN cmd=%s", error->field);
    } else {
        snprintf(out, cap, "ERR SYNTAX");
    }
}

static bool main_dispatch(OperationEngine *engine, const Tokenized *token,
                          LineList *lines, char *error, size_t cap) {
    if (strcmp(token->command, "INIT") == 0) {
        return ops_do_init(engine, &token->fields, lines, error, cap);
    }
    if (strcmp(token->command, "PLACE") == 0) {
        return ops_place(engine, &token->fields, lines, error, cap);
    }
    if (strcmp(token->command, "LINK") == 0) {
        return ops_link(engine, &token->fields, lines, error, cap);
    }
    if (strcmp(token->command, "REMOVE") == 0) {
        return ops_remove(engine, &token->fields, lines, error, cap);
    }
    if (strcmp(token->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, &token->fields, lines, error, cap);
    }
    if (!engine->registry->active) {
        snprintf(error, cap, "ERR STATE");
        return false;
    }
    if (strcmp(token->command, "QUERY") == 0) {
        return srch_query(engine->registry, &token->fields, lines, error, cap);
    }
    if (strcmp(token->command, "REPORT") == 0) {
        return met_report(engine->registry, lines, error, cap);
    }
    snprintf(error, cap, "ERR SYNTAX");
    return false;
}

int main(void) {
    char raw[1024];
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_bind(&engine, &registry, &journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexError lex_error;
        Tokenized token;
        LineList lines;
        char error[160];
        int index;
        lex_lines_init(&lines);
        if (!lex_parse_line(raw, &token, &lex_error)) {
            main_error(&lex_error, error, sizeof(error));
            printf("%s\n", error);
            continue;
        }
        if (token.blank) {
            continue;
        }
        if (strcmp(token.command, "EXIT") == 0 ||
            strcmp(token.command, "QUIT") == 0) {
            break;
        }
        if (main_dispatch(&engine, &token, &lines, error, sizeof(error))) {
            for (index = 0; index < lines.count; ++index) {
                printf("%s\n", lines.items[index]);
            }
        } else {
            printf("%s\n", error);
        }
    }
    jrn_clear(&journal);
    reg_free(&registry);
    return 0;
}
