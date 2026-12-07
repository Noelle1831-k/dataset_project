#include "common.h"

static void handle_status(RegContext *reg, const LexArgs *args) {
    if (!lex_has_arg(args, "id")) {
        met_print_error(STATUS_SYNTAX);
        return;
    }
    DomKingdom *kingdom = reg_get(reg, lex_arg(args, "id"));
    if (kingdom == NULL) {
        met_print_error(STATUS_NOTFOUND);
        return;
    }
    met_print_status(kingdom);
}

static void handle_report(RegContext *reg, const LexArgs *args) {
    const char *sort_text = lex_arg(args, "sort");
    SrchSort sort = SRCH_SORT_SCORE;
    if (sort_text == NULL) {
        sort_text = "score";
    }
    if (!srch_parse_sort(sort_text, &sort)) {
        met_print_error(STATUS_SORT);
        return;
    }
    int64_t limit = 5;
    if (lex_has_arg(args, "limit")) {
        if (lex_positive(args, "limit", 50, &limit) != STATUS_OK) {
            met_print_error(STATUS_SYNTAX);
            return;
        }
    }
    met_print_report(reg, sort, limit);
}

static void handle_rollback(RegContext *reg, JrnContext *journal, const LexArgs *args) {
    if (!lex_has_arg(args, "steps")) {
        met_print_error(STATUS_SYNTAX);
        return;
    }
    int64_t steps = 0;
    if (lex_positive(args, "steps", 100, &steps) != STATUS_OK) {
        met_print_error(STATUS_SYNTAX);
        return;
    }
    DomState *state = jrn_undo(journal, steps);
    if (state == NULL) {
        met_print_error(STATUS_RANGE);
        return;
    }
    reg_restore(reg, state);
    printf("ROLLBACK steps=%" PRId64 " remaining=%zu\n", steps, jrn_count(journal));
    dom_state_destroy(state);
}

int main(void) {
    RegContext *reg = reg_create();
    JrnContext *journal = jrn_create();
    OpsContext *ops = ops_create(reg, journal);
    if (reg == NULL || journal == NULL || ops == NULL) {
        return 1;
    }
    char buffer[4096];
    bool stop = false;
    while (!stop && fgets(buffer, sizeof(buffer), stdin) != NULL) {
        LexLine line;
        const StatusCode parsed = lex_parse_line(buffer, &line);
        if (parsed != STATUS_OK) {
            met_print_error(parsed);
            lex_line_destroy(&line);
            continue;
        }
        if (line.blank) {
            lex_line_destroy(&line);
            continue;
        }
        if (line.stop) {
            stop = true;
        } else if (strcmp(line.command, "FOUND") == 0) {
            StatusCode status = ops_found(ops, &line.args);
            if (status != STATUS_OK) {
                met_print_error(status);
            }
        } else if (strcmp(line.command, "DEVELOP") == 0) {
            StatusCode status = ops_develop(ops, &line.args);
            if (status != STATUS_OK) {
                met_print_error(status);
            }
        } else if (strcmp(line.command, "RECRUIT") == 0) {
            StatusCode status = ops_recruit(ops, &line.args);
            if (status != STATUS_OK) {
                met_print_error(status);
            }
        } else if (strcmp(line.command, "MARCH") == 0) {
            StatusCode status = ops_march(ops, &line.args);
            if (status != STATUS_OK) {
                met_print_error(status);
            }
        } else if (strcmp(line.command, "STATUS") == 0) {
            handle_status(reg, &line.args);
        } else if (strcmp(line.command, "REPORT") == 0) {
            handle_report(reg, &line.args);
        } else if (strcmp(line.command, "ROLLBACK") == 0) {
            handle_rollback(reg, journal, &line.args);
        } else {
            met_print_error(STATUS_UNKNOWN);
        }
        lex_line_destroy(&line);
    }
    ops_destroy(ops);
    jrn_destroy(journal);
    reg_destroy(reg);
    return 0;
}
