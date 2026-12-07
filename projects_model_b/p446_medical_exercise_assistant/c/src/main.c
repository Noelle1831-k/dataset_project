#include "common.h"

static void handle_report(const Registry *reg, const ParsedLine *line) {
    const char *allowed[] = {"scope", "patient", "k", "condition"};
    const char *required[] = {"scope"};
    const char *bad = chk_args(line, allowed, 4, required, 1);
    if (bad) { printf("%s\n", bad); return; }
    TextResult scope = lex_text(line, "scope", true);
    if (!scope.ok) { printf("%s\n", scope.error); return; }
    if (strcmp(scope.value, "patient") == 0) {
        const char *strict_allowed[] = {"scope", "patient"};
        const char *strict_required[] = {"scope", "patient"};
        bad = chk_args(line, strict_allowed, 2, strict_required, 2);
        if (bad) { printf("%s\n", bad); return; }
        TextResult patient = lex_text(line, "patient", true);
        if (!patient.ok) { printf("%s\n", patient.error); return; }
        Stats stats;
        if (!met_summarize(reg, patient.value, &stats)) printf("ERR NOT_FOUND\n");
        else if (stats.empty) printf("ERR EMPTY\n");
        else {
            char out[300];
            met_format_patient(out, sizeof(out), patient.value, &stats,
                ops_alert_count(reg, patient.value));
            printf("%s\n", out);
        }
        return;
    }
    if (strcmp(scope.value, "leaderboard") == 0) {
        ParsedLine subset = *line;
        int used = 0;
        for (int index = 0; index < line->argc; ++index) {
            if (strcmp(line->args[index].key, "scope") != 0) {
                subset.args[used++] = line->args[index];
            }
        }
        subset.argc = used;
        srch_leaderboard(reg, &subset);
        return;
    }
    printf("ERR ARG\n");
}

static bool route(Registry *reg, Journal *journal, const ParsedLine *line) {
    char out[160];
    const char *bad = NULL;
    if (strcmp(line->command, "DEFINE") == 0) {
        bad = ops_define(reg, journal, line, out, sizeof(out));
    } else if (strcmp(line->command, "ENROLL") == 0) {
        bad = ops_enroll(reg, journal, line, out, sizeof(out));
    } else if (strcmp(line->command, "LOG") == 0) {
        bad = ops_log(reg, journal, line, out, sizeof(out));
    } else if (strcmp(line->command, "FILTER") == 0) {
        srch_filter(reg, line);
        return false;
    } else if (strcmp(line->command, "REPORT") == 0) {
        handle_report(reg, line);
        return false;
    } else if (strcmp(line->command, "ROLLBACK") == 0) {
        const char *allowed[] = {"steps"};
        const char *required[] = {"steps"};
        bad = chk_args(line, allowed, 1, required, 1);
        if (!bad) {
            IntResult steps = lex_int(line, "steps", true, 0, 1, 50);
            if (!steps.ok) bad = steps.error;
            else bad = jrn_rollback(journal, reg, steps.value, out, sizeof(out));
        }
    } else if (strcmp(line->command, "EXIT") == 0 ||
            strcmp(line->command, "QUIT") == 0) {
        return true;
    } else {
        bad = "ERR UNKNOWN";
    }
    if (bad) printf("%s\n", bad);
    else printf("%s\n", out);
    return false;
}

int main(void) {
    Registry reg;
    Journal journal = {0};
    reg_init(&reg);
    char raw[1024];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        ParsedLine line = lex_line(raw);
        if (!line.has_command) {
            if (line.error) printf("%s\n", line.error);
            continue;
        }
        if (route(&reg, &journal, &line)) break;
    }
    jrn_free(&journal);
    reg_free(&reg);
    return 0;
}
