#include "common.h"

static char *cli_trim(char *text) {
    char *start = text;
    while (isspace((unsigned char)*start)) {
        start++;
    }
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    return start;
}

static StatusCode run_command(Registry *registry, Journal *journal,
                              const Token *token, char out[], size_t cap,
                              char err[LEX_ERR_MAX]) {
    out[0] = '\0';
    ArgList args;
    if (strcmp(token->verb, "FILTER") == 0) {
        if (lex_split_args(token, &args, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        FilterCriteria criteria;
        if (srch_parse_filter(&args, &criteria, err) != ST_OK) {
            return ST_BAD_ARG;
        }
        Archive *rows = NULL;
        size_t count = srch_select(registry->items, registry->count, &criteria, &rows);
        met_print_filter(rows, count);
        free(rows);
        return ST_OK;
    }
    if (lex_split_args(token, &args, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (strcmp(token->verb, "REGISTER") == 0) {
        return ops_register(registry, journal, &args, out, cap, err);
    }
    if (strcmp(token->verb, "UPDATE") == 0) {
        return ops_update(registry, journal, &args, out, cap, err);
    }
    if (strcmp(token->verb, "REMOVE") == 0) {
        return ops_remove(registry, journal, &args, out, cap, err);
    }
    if (strcmp(token->verb, "RESTORE") == 0) {
        return ops_restore(registry, &args, out, cap, err);
    }
    if (strcmp(token->verb, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, &args, out, cap, err);
    }
    if (strcmp(token->verb, "REPORT") == 0) {
        if (args.count > 0) {
            snprintf(err, LEX_ERR_MAX, "UNKNOWN_ARG");
            return ST_BAD_ARG;
        }
        Metrics metrics;
        met_compute(registry->items, registry->count, &metrics);
        met_render_report(&metrics, out, cap);
        return ST_OK;
    }
    snprintf(err, LEX_ERR_MAX, "UNKNOWN_CMD");
    return ST_BAD_ARG;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *stripped = cli_trim(line);
        if (*stripped == '\0') {
            continue;
        }
        Token token;
        if (!lex_tokenize(stripped, &token)) {
            continue;
        }
        if (strcmp(token.verb, "EXIT") == 0 || strcmp(token.verb, "QUIT") == 0) {
            break;
        }
        char out[512];
        char err[LEX_ERR_MAX];
        err[0] = '\0';
        StatusCode status = run_command(&registry, &journal, &token, out,
                                        sizeof(out), err);
        if (status != ST_OK) {
            printf("ERR %s\n", err);
        } else if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
