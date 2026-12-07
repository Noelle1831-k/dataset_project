#include "common.h"

static const char *const OPTIONAL_FILTER[] = {
    "modality", "region", "status", "minScore", "maxScore"
};
static const char *const TOP_KEY[] = {"top"};
static const char *const BOARD_OPTIONAL[] = {"modality", "region"};

static StatusCode perform_rollback(const Fields *fields, Registry *registry,
                                   Journal *journal, LineBuffer *out) {
    if (!lex_fields_only(fields, (const char *const[]){"steps"}, 1, NULL, 0)) {
        return ST_SYNTAX;
    }
    int64_t steps = 0;
    if (!lex_decode_uint(lex_value(fields, "steps"), &steps)) {
        return ST_BAD_ARG;
    }
    if (steps < 1 || steps > 64) {
        return ST_RANGE;
    }
    int64_t actual = 0;
    int64_t remaining = 0;
    if (!jrn_rollback(journal, registry, steps, &actual, &remaining)) {
        return ST_EMPTY;
    }
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%" PRId64 " depth=%" PRId64,
             actual, remaining);
    met_add(out, line);
    return ST_OK;
}

static StatusCode dispatch(const char *command, const Fields *fields,
                           Registry *registry, Journal *journal,
                           LineBuffer *out) {
    char line[MAX_LINE_LEN];
    StatusCode status;
    if (strcmp(command, "REGISTER") == 0) {
        status = ops_register(fields, registry, journal, line, sizeof(line));
        if (status == ST_OK) {
            met_add(out, line);
        }
        return status;
    }
    if (strcmp(command, "FIND") == 0) {
        status = ops_find(fields, registry, journal, line, sizeof(line));
        if (status == ST_OK) {
            met_add(out, line);
        }
        return status;
    }
    if (strcmp(command, "ANALYZE") == 0) {
        status = ops_analyze(fields, registry, journal, line, sizeof(line));
        if (status == ST_OK) {
            met_add(out, line);
        }
        return status;
    }
    if (strcmp(command, "REMOVE") == 0) {
        status = ops_remove(fields, registry, journal, line, sizeof(line));
        if (status == ST_OK) {
            met_add(out, line);
        }
        return status;
    }
    if (strcmp(command, "FILTER") == 0) {
        if (!lex_fields_only(fields, NULL, 0, OPTIONAL_FILTER, 5)) {
            return ST_SYNTAX;
        }
        return srch_filter(registry, fields, out);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        if (!lex_fields_only(fields, TOP_KEY, 1, BOARD_OPTIONAL, 2)) {
            return ST_SYNTAX;
        }
        int64_t top = 0;
        if (!lex_decode_uint(lex_value(fields, "top"), &top)) {
            return ST_BAD_ARG;
        }
        if (top < 1 || top > 20) {
            return ST_RANGE;
        }
        return srch_leaderboard(registry, top, fields, out);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return perform_rollback(fields, registry, journal, out);
    }
    if (strcmp(command, "INSPECT") == 0 || strcmp(command, "REPORT") == 0) {
        if (!lex_fields_only(fields, (const char *const[]){"id"}, 1, NULL, 0)) {
            return ST_SYNTAX;
        }
        char ident[MAX_ID_LEN + 1];
        if (!lex_decode_id(lex_value(fields, "id"), ident)) {
            return ST_BAD_ARG;
        }
        Study *study = reg_get(registry, ident);
        if (study == NULL) {
            return ST_NOT_FOUND;
        }
        if (strcmp(command, "REPORT") == 0) {
            if (!study->analyzed) {
                return ST_STATE;
            }
            met_report(study, out);
        } else {
            met_inspect(study, out);
        }
        return ST_OK;
    }
    return ST_SYNTAX;
}

int main(void) {
    static Registry registry;
    static LineBuffer out;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        if (!lex_tokenize(line, &tokens)) {
            puts("ERR SYNTAX");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        for (char *ch = tokens.tokens[0].text; *ch != '\0'; ch++) {
            *ch = (char)toupper((unsigned char)*ch);
        }
        if (strcmp(tokens.tokens[0].text, "EXIT") == 0 ||
            strcmp(tokens.tokens[0].text, "QUIT") == 0) {
            if (tokens.count == 1) {
                break;
            }
            puts("ERR SYNTAX");
            continue;
        }
        Fields fields;
        if (!lex_parse_fields(&tokens, 1, &fields)) {
            puts("ERR SYNTAX");
            continue;
        }
        met_reset(&out);
        StatusCode status = dispatch(tokens.tokens[0].text, &fields, &registry,
                                     &journal, &out);
        if (status != ST_OK) {
            puts(status_line(status));
        } else {
            for (int index = 0; index < out.count; index++) {
                puts(out.items[index]);
            }
        }
    }
    jrn_free(&journal);
    return 0;
}
