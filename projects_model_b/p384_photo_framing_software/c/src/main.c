#include "common.h"

static bool validate_changes(Change *changes, int count, CliError *err) {
    for (int index = 0; index < count; index++) {
        int choice = 0;
        i64 parsed = 0;
        if (strcmp(changes[index].key, "style") == 0) {
            if (!lex_lower_choice(changes[index].value, DOM_STYLES, 3, &choice, err)) {
                return false;
            }
        } else if (strcmp(changes[index].key, "effect") == 0) {
            if (!lex_lower_choice(changes[index].value, DOM_EFFECTS, 3, &choice, err)) {
                return false;
            }
        } else if (strcmp(changes[index].key, "width") == 0) {
            if (!lex_parse_int(changes[index].value, 1, 2000, &parsed, err)) {
                return false;
            }
        } else if (!lex_parse_int(changes[index].value, 0, 500, &parsed, err)) {
            return false;
        }
    }
    return true;
}

static int dispatch(char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX], int count,
                    Registry *reg, Journal *journal, char *out, size_t cap,
                    CliError *err) {
    if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
        return 1;
    }
    if (strcmp(tokens[0], "REGISTER") == 0) {
        if (count != 6) {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return -1;
        }
        char id[33];
        if (!lex_parse_id(tokens[1], id, err)) return -1;
        int style = 0;
        int effect = 0;
        i64 width = 0;
        i64 border = 0;
        if (!lex_lower_choice(tokens[2], DOM_STYLES, 3, &style, err) ||
            !lex_parse_int(tokens[3], 1, 2000, &width, err) ||
            !lex_parse_int(tokens[4], 0, 500, &border, err) ||
            !lex_lower_choice(tokens[5], DOM_EFFECTS, 3, &effect, err)) {
            return -1;
        }
        Frame frame;
        if (!dom_parse_frame(id, style, width, border, effect, &frame, err)) return -1;
        return ops_register(reg, journal, &frame, out, cap, err) ? 0 : -1;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        if (count < 3) {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return -1;
        }
        char id[33];
        if (!lex_parse_id(tokens[1], id, err)) return -1;
        Change changes[4];
        const int pairs = lex_parse_pairs(&tokens[2], count - 2, changes, err);
        if (pairs < 0) return -1;
        if (!validate_changes(changes, pairs, err)) return -1;
        return ops_update(reg, journal, id, changes, pairs, out, cap, err) ? 0 : -1;
    }
    if (strcmp(tokens[0], "REMOVE") == 0) {
        if (count != 2) {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return -1;
        }
        char id[33];
        if (!lex_parse_id(tokens[1], id, err)) return -1;
        return ops_remove(reg, journal, id, out, cap, err) ? 0 : -1;
    }
    if (strcmp(tokens[0], "ROLLBACK") == 0) {
        if (count != 2) {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return -1;
        }
        i64 steps = 0;
        if (!lex_parse_int(tokens[1], 1, 1000000, &steps, err)) return -1;
        return ops_rollback(reg, journal, (int)steps, out, cap, err) ? 0 : -1;
    }
    if (strcmp(tokens[0], "FILTER") == 0) {
        FilterClauses clauses;
        if (!srch_parse_clauses(&tokens[1], count - 1, &clauses, err)) return -1;
        return srch_filter(reg, &clauses, out, cap, err) ? 0 : -1;
    }
    if (strcmp(tokens[0], "LEADERBOARD") == 0) {
        if (count != 2) {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return -1;
        }
        i64 limit = 0;
        if (!lex_parse_int(tokens[1], 1, 100, &limit, err)) return -1;
        return srch_leaderboard(reg, (int)limit, out, cap, err) ? 0 : -1;
    }
    if (strcmp(tokens[0], "REPORT") == 0) {
        if (count == 1 || (count == 2 && strcmp(tokens[1], "ALL") == 0)) {
            return met_summary(reg, out, cap) ? 0 : -1;
        }
        if (count == 2) {
            char id[33];
            if (!lex_parse_id(tokens[1], id, err)) return -1;
            Frame *frame = reg_get(reg, id);
            if (frame == NULL) {
                cli_set_error(err, ST_NOT_FOUND, "NOT_FOUND");
                return -1;
            }
            met_detail(frame, jrn_revision(journal), out, cap);
            return 0;
        }
        cli_set_error(err, ST_BAD_ARG, "SYNTAX");
        return -1;
    }
    cli_set_error(err, ST_BAD_ARG, "UNKNOWN_COMMAND");
    return -1;
}

int main(void) {
    Registry reg;
    Journal journal;
    reg_init(&reg);
    if (!jrn_init(&journal)) {
        return 1;
    }
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
        const int count = lex_tokenize(line, tokens);
        if (count == 0) {
            continue;
        }
        if (count < 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        char out[OUT_BUF];
        CliError err;
        err.status = ST_OK;
        snprintf(err.code, sizeof(err.code), "ARG");
        const int result = dispatch(tokens, count, &reg, &journal, out, sizeof(out), &err);
        if (result == 1) {
            break;
        }
        if (result < 0) {
            printf("ERR %s\n", err.code);
        } else {
            printf("%s\n", out);
        }
    }
    jrn_free(&journal);
    return 0;
}
