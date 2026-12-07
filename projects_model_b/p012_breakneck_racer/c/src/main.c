#include "common.h"

static void print_error(const Error *err) {
    printf("ERR %s\n", err->code[0] == '\0' ? "INTERNAL" : err->code);
}

static bool handle_rollback(Journal *journal, Registry *reg,
                            const ParsedLine *line, Error *err) {
    const char *required[] = {"n"};
    int64_t steps = 0;
    if (!lex_require(line, required, 1, NULL, 0, err)) {
        return false;
    }
    if (!lex_int(lex_get(line, "n"), 1, 32, &steps, err)) {
        return false;
    }
    int remaining = jrn_rollback(journal, (int)steps, reg, err);
    if (remaining < 0) {
        return false;
    }
    printf("OK ROLLBACK steps=%" PRId64 " remaining=%d\n", steps, remaining);
    return true;
}

static bool handle_leaderboard(Registry *reg, const ParsedLine *line, Error *err) {
    const char *required[] = {"k"};
    const char *optional[] = {"sort"};
    int64_t top_k = 0;
    char lines[12][OUT_LINE];
    int line_count = 0;
    const char *sort_key = "points";
    if (!lex_require(line, required, 1, optional, 1, err)) {
        return false;
    }
    if (!lex_int(lex_get(line, "k"), 1, 10, &top_k, err)) {
        return false;
    }
    if (lex_has(line, "sort")) {
        sort_key = lex_get(line, "sort");
        if (strcmp(sort_key, "points") != 0 && strcmp(sort_key, "best") != 0
            && strcmp(sort_key, "races") != 0) {
            lex_error(err, "ARG");
            return false;
        }
    }
    if (!srch_leaderboard(reg, (int)top_k, sort_key, lines, &line_count, err)) {
        return false;
    }
    for (int i = 0; i < line_count; i++) {
        printf("%s\n", lines[i]);
    }
    char summary[OUT_LINE];
    met_summary(reg, summary);
    printf("%s\n", summary);
    return true;
}

int main(void) {
    Registry reg;
    Journal journal;
    OpsEngine ops;
    reg_init(&reg);
    jrn_init(&journal);
    ops_init(&ops, &reg, &journal);

    char raw[512];
    bool finished = false;
    while (!finished && fgets(raw, sizeof(raw), stdin) != NULL) {
        ParsedLine line;
        Error err;
        memset(&err, 0, sizeof(err));
        if (!lex_parse_line(raw, &line, &err)) {
            print_error(&err);
            continue;
        }
        if (line.blank) {
            continue;
        }
        bool ok = true;
        if (strcmp(line.command, "REGISTER") == 0) {
            char out[OUT_LINE];
            ok = ops_register(&ops, &line, out, &err);
            if (ok) {
                printf("%s\n", out);
            }
        } else if (strcmp(line.command, "TUNE") == 0) {
            char out[OUT_LINE];
            ok = ops_tune(&ops, &line, out, &err);
            if (ok) {
                printf("%s\n", out);
            }
        } else if (strcmp(line.command, "RACE") == 0) {
            char out[OUT_LINE];
            ok = ops_race(&ops, &line, out, &err);
            if (ok) {
                printf("%s\n", out);
            }
        } else if (strcmp(line.command, "ROLLBACK") == 0) {
            ok = handle_rollback(&journal, &reg, &line, &err);
        } else if (strcmp(line.command, "FILTER") == 0) {
            char lines[REG_MAX_CARS + 1][OUT_LINE];
            int line_count = 0;
            ok = srch_filter(&reg, &line, lines, &line_count, &err);
            for (int i = 0; ok && i < line_count; i++) {
                printf("%s\n", lines[i]);
            }
        } else if (strcmp(line.command, "LEADERBOARD") == 0) {
            ok = handle_leaderboard(&reg, &line, &err);
        } else if (strcmp(line.command, "EXIT") == 0) {
            ok = lex_require(&line, NULL, 0, NULL, 0, &err);
            if (ok) {
                printf("BYE\n");
                finished = true;
            }
        } else {
            lex_error(&err, "SYNTAX");
            ok = false;
        }
        if (!ok) {
            print_error(&err);
        }
    }
    return 0;
}
