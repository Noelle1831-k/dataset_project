#include "common.h"

static bool is_command(const char *command, const char *expected) {
    return strcmp(command, expected) == 0;
}

void handle_rollback(Result *out, const ParsedLine *line, Registry *reg,
                            Journal *jrn) {
    int64_t n = 1;
    if (line->count > 2) {
        res_error(out, "BAD_ARG");
        return;
    }
    if (line->count == 2 && strchr(line->tokens[1], '=') == NULL) {
        if (!lex_decode_int(line->tokens[1], &n)) {
            res_error(out, "BAD_INT");
            return;
        }
    } else if (line->count == 2) {
        ParsedLine wrapped;
        Pairs pairs;
        memset(&wrapped, 0, sizeof(wrapped));
        wrapped.count = 2;
        snprintf(wrapped.tokens[0], sizeof(wrapped.tokens[0]), "ROLLBACK");
        snprintf(wrapped.tokens[1], sizeof(wrapped.tokens[1]), "%s", line->tokens[1]);
        lex_parse_pairs(&wrapped, &pairs);
        if (!pairs.ok) {
            res_error(out, pairs.error);
            return;
        }
        const char *bad = lex_reject_unknown(&pairs, (const char *const[]){"n"}, 1);
        if (bad != NULL) {
            res_error(out, bad);
            return;
        }
        const char *raw = lex_pair(&pairs, "n");
        if (raw == NULL) {
            res_error(out, "MISSING_FIELD");
            return;
        }
        if (!lex_decode_int(raw, &n)) {
            res_error(out, "BAD_INT");
            return;
        }
    }
    if (n < 1 || n > 99) {
        res_error(out, "RANGE");
        return;
    }
    const char *error = NULL;
    if (!jrn_rollback(jrn, reg, n, &error)) {
        res_error(out, error);
        return;
    }
    res_line(out, "OK ROLLED_BACK n=%" PRId64 " journal=%d", n, jrn_size(jrn));
}

void handle_report(Result *out, const Pairs *pairs, const Registry *reg) {
    static const char *const KEYS[] = {"scope", "match"};
    const char *bad = lex_reject_unknown(pairs, KEYS, 2);
    if (bad != NULL) {
        res_error(out, bad);
        return;
    }
    const char *raw_scope = lex_pair(pairs, "scope");
    char scope[MAX_TOKEN_LEN + 1] = "all";
    if (raw_scope != NULL) {
        lex_normalize_word(raw_scope, scope, sizeof(scope));
    }
    if (strcmp(scope, "all") == 0) {
        met_report_all(out, reg);
        return;
    }
    if (strcmp(scope, "match") != 0) {
        res_error(out, "BAD_ARG");
        return;
    }
    const char *raw_match = lex_pair(pairs, "match");
    if (raw_match == NULL) {
        res_error(out, "MISSING_FIELD");
        return;
    }
    if (!lex_valid_id(raw_match)) {
        res_error(out, "BAD_ARG");
        return;
    }
    char id[MAX_ID_LEN + 1];
    lex_normalize_id(raw_match, id, sizeof(id));
    const Match *match = reg_get_const(reg, id);
    if (match == NULL) {
        res_error(out, "NOT_FOUND");
        return;
    }
    met_report_match(out, reg, match);
}

void execute(Result *out, const ParsedLine *line, Registry *reg, Journal *jrn) {
    res_reset(out);
    if (line->count == 0) {
        return;
    }
    char command[MAX_TOKEN_LEN + 1];
    lex_command_of(line->tokens[0], command, sizeof(command));
    if (is_command(command, "EXIT") || is_command(command, "QUIT")) {
        res_line(out, "BYE");
        return;
    }
    if (is_command(command, "ROLLBACK")) {
        handle_rollback(out, line, reg, jrn);
        return;
    }
    bool known = is_command(command, "REGISTER") || is_command(command, "RECORD") ||
                 is_command(command, "UPDATE") || is_command(command, "REMOVE") ||
                 is_command(command, "FILTER") || is_command(command, "REPORT");
    if (!known) {
        res_error(out, "UNKNOWN_COMMAND");
        return;
    }
    Pairs pairs;
    lex_parse_pairs(line, &pairs);
    if (!pairs.ok) {
        res_error(out, pairs.error);
        return;
    }
    if (is_command(command, "REPORT")) {
        handle_report(out, &pairs, reg);
    } else if (is_command(command, "REGISTER")) {
        ops_register(out, reg, jrn, &pairs);
    } else if (is_command(command, "RECORD")) {
        ops_record(out, reg, jrn, &pairs);
    } else if (is_command(command, "UPDATE")) {
        ops_update(out, reg, jrn, &pairs);
    } else if (is_command(command, "REMOVE")) {
        ops_remove(out, reg, jrn, &pairs);
    } else {
        srch_run(out, reg, jrn, &pairs);
    }
}

int main(void) {
    Registry reg;
    Journal jrn;
    memset(&reg, 0, sizeof(reg));
    memset(&jrn, 0, sizeof(jrn));
    char raw[MAX_LINE * 8];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        ParsedLine line;
        lex_tokenize(raw, &line);
        Result out;
        res_reset(&out);
        if (!line.ok) {
            res_error(&out, line.error);
        } else if (line.count > 0) {
            execute(&out, &line, &reg, &jrn);
        }
        for (int i = 0; i < out.count; i++) {
            printf("%s\n", out.lines[i]);
        }
        if (line.ok && out.count == 1 && strcmp(out.lines[0], "BYE") == 0) {
            break;
        }
    }
    return 0;
}
