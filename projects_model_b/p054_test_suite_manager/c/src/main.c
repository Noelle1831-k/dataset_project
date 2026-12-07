#include "common.h"

static TestCase scratch[CASES_MAX];
static SuiteRow row_buffer[SUITE_ROWS_MAX];
static char report_buffer[4096];

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void run_suite(const Registry *reg, const char *suite, int argc) {
    if (argc != 1) {
        emit_error("SYNTAX");
        return;
    }
    int count = reg_suite_cases(reg, suite, scratch, CASES_MAX);
    if (count == 0) {
        emit_error("EMPTY");
        return;
    }
    srch_run_plan(scratch, count);
    int64_t start = 0;
    for (int index = 0; index < count; ++index) {
        TestCase *item = &scratch[index];
        int64_t end = start + item->duration_ms;
        printf("RUN %d %s p=%d start=%" PRId64 " end=%" PRId64 " status=%s score=%" PRId64 "\n",
               index + 1, item->id, item->priority, start, end,
               kStatusNames[item->status], dom_score(item));
        start = end;
    }
    char summary[512];
    met_format_summary(summary, sizeof(summary), suite, scratch, count);
    printf("%s\n", summary);
}

static void filter_cases_cmd(const Registry *reg, char (*args)[TOKEN_MAX], int argc) {
    Filters filters;
    char err[16];
    if (!srch_parse_filters(args, argc, &filters, err)) {
        emit_error(err);
        return;
    }
    int count = srch_filter(reg, &filters, scratch, CASES_MAX);
    for (int index = 0; index < count; ++index) {
        TestCase *item = &scratch[index];
        printf("CASE %s %s p=%d %s %" PRId64 " %" PRId64 "\n",
               item->id, item->suite, item->priority, kStatusNames[item->status],
               item->duration_ms, dom_score(item));
    }
    printf("COUNT %d\n", count);
}

static void report_cmd(const Registry *reg, int argc) {
    if (argc != 0) {
        emit_error("SYNTAX");
        return;
    }
    int rows = srch_rank_suites(reg, row_buffer, SUITE_ROWS_MAX);
    met_format_report(report_buffer, sizeof(report_buffer), reg, row_buffer, rows);
    printf("%s\n", report_buffer);
}

int main(void) {
    Registry reg;
    Journal log;
    reg_init(&reg);
    jrn_init(&log);
    char line[1024];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char tokens[MAX_TOKENS][TOKEN_MAX];
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        char command[TOKEN_MAX];
        if (!lex_decode_command(tokens[0], command)) {
            emit_error("SYNTAX");
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        char (*args)[TOKEN_MAX] = tokens + 1;
        int argc = count - 1;
        char err[16];
        if (strcmp(command, "CREATE") == 0) {
            if (!ops_create(&reg, &log, args, argc, err)) {
                emit_error(err);
            }
        } else if (strcmp(command, "UPDATE") == 0) {
            if (!ops_update(&reg, &log, args, argc, err)) {
                emit_error(err);
            }
        } else if (strcmp(command, "REMOVE") == 0) {
            if (!ops_remove(&reg, &log, args, argc, err)) {
                emit_error(err);
            }
        } else if (strcmp(command, "ROLLBACK") == 0) {
            if (!ops_rollback(&reg, &log, args, argc, err)) {
                emit_error(err);
            }
        } else if (strcmp(command, "RUN") == 0) {
            run_suite(&reg, argc == 1 ? args[0] : "", argc);
        } else if (strcmp(command, "FILTER") == 0) {
            filter_cases_cmd(&reg, args, argc);
        } else if (strcmp(command, "REPORT") == 0) {
            report_cmd(&reg, argc);
        } else {
            printf("ERR UNKNOWN %s\n", tokens[0]);
        }
    }
    reg_free(&reg);
    jrn_free(&log);
    return 0;
}
