#include "common.h"

static const char *const ROLLBACK_KEYS[] = {"n"};

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_text(status));
}

static StatusCode rollback_command(Registry *reg, Journal *journal, const Fields *fields) {
    StatusCode status = lex_check_keys(fields, ROLLBACK_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t requested = 0;
    status = lex_int(fields, "n", 0, 1000, &requested);
    if (status != ST_OK) {
        return status;
    }
    int64_t undone = jrn_rollback(reg, journal, requested);
    printf("OK ROLLBACK undone=%" PRId64 " depth=%d\n", undone, jrn_depth(journal));
    return ST_OK;
}

static StatusCode dispatch(const char *verb, const Fields *fields, Registry *reg,
                           Journal *journal) {
    if (strcmp(verb, "REGISTER") == 0) {
        return ops_register(reg, journal, fields);
    }
    if (strcmp(verb, "ADD") == 0) {
        return ops_add_task(reg, journal, fields);
    }
    if (strcmp(verb, "ASSIGN") == 0) {
        return ops_assign(reg, journal, fields);
    }
    if (strcmp(verb, "AUTO") == 0) {
        return ops_auto(reg, journal, fields);
    }
    if (strcmp(verb, "PROGRESS") == 0) {
        return ops_progress(reg, journal, fields);
    }
    if (strcmp(verb, "REMOVE") == 0) {
        return ops_remove(reg, journal, fields);
    }
    if (strcmp(verb, "FILTER") == 0) {
        return srch_filter(reg, fields);
    }
    if (strcmp(verb, "REPORT") == 0) {
        StatusCode status = lex_check_keys(fields, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        return met_report(reg);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        return rollback_command(reg, journal, fields);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[1024];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof line, stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_LEN];
        int token_count = 0;
        StatusCode status = lex_tokenize(line, tokens, &token_count);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (token_count == 0) {
            continue;
        }
        char verb[TOKEN_LEN];
        size_t length = strlen(tokens[0]);
        for (size_t index = 0; index < length; ++index) {
            verb[index] = (char)toupper((unsigned char)tokens[0][index]);
        }
        verb[length] = '\0';
        if (strcmp(verb, "EXIT") == 0 || strcmp(verb, "QUIT") == 0) {
            return 0;
        }
        Fields fields;
        status = lex_parse_fields(&tokens[1], token_count - 1, &fields);
        if (status == ST_OK) {
            status = dispatch(verb, &fields, &registry, &journal);
        }
        if (status != ST_OK) {
            print_error(status);
        }
    }
    return 0;
}
