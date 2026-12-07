#include "common.h"

static int handle_command(const ParsedLine *line, Registry *registry, Journal *journal,
                          Output *output) {
    StatusCode status = ST_COMMAND;
    if (strcmp(line->command, "REGISTER") == 0) {
        return ops_register(registry, journal, line, output);
    }
    if (strcmp(line->command, "ADDEX") == 0) {
        return ops_add_exercise(registry, journal, line, output);
    }
    if (strcmp(line->command, "PLAN") == 0) {
        return ops_plan(registry, line, output);
    }
    if (strcmp(line->command, "LOG") == 0) {
        return ops_log(registry, journal, line, output);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        static const char *const keys[1] = {"user"};
        status = lex_require(line, keys, 1);
        if (status != ST_OK) {
            return status;
        }
        Profile *profile = reg_get_profile(registry, lex_arg(line, "user"));
        if (profile == NULL) {
            return ST_NOT_FOUND;
        }
        met_report(output, profile);
        return ST_OK;
    }
    if (strcmp(line->command, "LEADERBOARD") == 0) {
        static const char *const keys[2] = {"metric", "limit"};
        status = lex_require(line, keys, 2);
        if (status != ST_OK) {
            return status;
        }
        const char *metric = NULL;
        int64_t limit = 0;
        status = lex_choice(line, "metric", DOM_METRICS, 3, &metric);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(line, "limit", 1, 20, &limit);
        if (status != ST_OK) {
            return status;
        }
        int metric_index = dom_metric_index(metric);
        RankRow rows[MAX_PROFILES];
        int shown = srch_leaderboard(registry, (MetricKind)metric_index, (int)limit, rows);
        met_leaderboard(output, metric, rows, shown);
        return ST_OK;
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        static const char *const keys[1] = {"steps"};
        status = lex_require(line, keys, 1);
        if (status != ST_OK) {
            return status;
        }
        int64_t steps = 0;
        status = lex_int(line, "steps", 1, 100, &steps);
        if (status != ST_OK) {
            return status;
        }
        int restored = jrn_rollback(journal, registry, (int)steps);
        char text[MAX_LINE];
        snprintf(text, sizeof(text), "OK ROLLBACK steps=%lld restored=%d",
                 (long long)steps, restored);
        out_add(output, text);
        return ST_OK;
    }
    return ST_COMMAND;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[MAX_LINE + 128];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        StatusCode status = lex_parse(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_code_name(status));
            continue;
        }
        if (parsed.command[0] == '\0') {
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.arg_count > 0) {
                printf("ERR ARGS\n");
                continue;
            }
            break;
        }
        Output output;
        out_init(&output);
        status = (StatusCode)handle_command(&parsed, &registry, &journal, &output);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_code_name(status));
            continue;
        }
        for (int index = 0; index < output.count; ++index) {
            printf("%s\n", output.lines[index]);
        }
    }
    return 0;
}
