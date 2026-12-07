#include "common.h"

static const char *const PROFILE_KEYS[] = {"id", "band"};
static const char *const ID_KEY[] = {"id"};

static StatusCode dispatch(Registry *registry, Journal *journal, const LexLine *line) {
    char output[512];
    StatusCode status;
    if (strcmp(line->command, "REGISTER") == 0) {
        status = ops_register(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "UPDATE") == 0) {
        status = ops_update(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "REMOVE") == 0) {
        status = ops_remove(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        status = ops_rollback(registry, journal, line, output, sizeof(output));
    } else if (strcmp(line->command, "PROFILE") == 0) {
        status = lex_check_allowed(line, PROFILE_KEYS, 2);
        if (status != ST_OK) return status;
        status = lex_require(line, ID_KEY, 1);
        if (status != ST_OK) return status;
        char ident[P218_MAX_ID + 1];
        status = lex_id(lex_get(line, "id"), ident, sizeof(ident));
        if (status != ST_OK) return status;
        Dataset *dataset = reg_find(registry, ident);
        if (dataset == NULL) return ST_NOT_FOUND;
        int64_t band = 0;
        if (lex_has(line, "band")) {
            status = lex_int(lex_get(line, "band"), "band", 0, 1000000000LL, &band);
            if (status != ST_OK) return status;
        }
        status = met_profile_line(dataset, band, output, sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        return status;
    } else if (strcmp(line->command, "FILTER") == 0) {
        return srch_filter(registry, line, stdout);
    } else if (strcmp(line->command, "RANK") == 0) {
        return srch_rank(registry, line, stdout);
    } else {
        return ST_UNKNOWN;
    }
    if (status == ST_OK) {
        printf("%s\n", output);
    }
    return status;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal, 2500);
    char raw[P218_MAX_LINE];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        StatusCode status = lex_tokenize(raw, &line);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            break;
        }
        status = dispatch(&registry, &journal, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code(status));
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
