#include "common.h"

static void trim_newline(char *line) {
    size_t start = 0;
    size_t end = strlen(line);
    size_t out = 0;
    while (line[start] != '\0' && isspace((unsigned char)line[start])) {
        start += 1;
    }
    while (end > start && isspace((unsigned char)line[end - 1])) {
        end -= 1;
    }
    while (start < end) {
        line[out] = line[start];
        out += 1;
        start += 1;
    }
    line[out] = '\0';
}

static void route(Registry *reg, Journal *journal, int64_t *seq, const Parsed *parsed) {
    static const char *rank_allowed[] = {"k", "type", "minposture", "maxrisk"};
    static const char *no_fields[] = {NULL};
    DeviceVec all;
    DeviceVec rows;
    MetricsReport report;
    RankQuery query;
    StatusCode code;
    all.items = NULL;
    all.len = 0;
    all.cap = 0;
    rows.items = NULL;
    rows.len = 0;
    rows.cap = 0;
    if (strcmp(parsed->command, "ENROLL") == 0) {
        ops_enroll(reg, journal, seq, &parsed->fields);
        return;
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        ops_update(reg, journal, seq, &parsed->fields);
        return;
    }
    if (strcmp(parsed->command, "THREAT") == 0) {
        ops_threat(reg, journal, seq, &parsed->fields);
        return;
    }
    if (strcmp(parsed->command, "SCAN") == 0) {
        ops_scan(reg, &parsed->fields);
        return;
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        jrn_rollback(reg, journal, seq, &parsed->fields);
        return;
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        code = lex_check_shape(&parsed->fields, no_fields, 0, no_fields, 0);
        if (code != ST_OK) {
            out_err(code);
            return;
        }
        reg_ordered(reg, &all);
        met_evaluate(&all, &report);
        met_render(&report);
        vec_free(&all);
        return;
    }
    if (strcmp(parsed->command, "RANK") == 0) {
        code = lex_check_shape(&parsed->fields, rank_allowed, 4, no_fields, 0);
        if (code != ST_OK) {
            out_err(code);
            return;
        }
        code = srch_parse_bounds(&parsed->fields, &query);
        if (code != ST_OK) {
            out_err(code);
            return;
        }
        reg_ordered(reg, &all);
        srch_rank(&all, &query, &rows, &report.count);
        srch_render(&rows, report.count);
        vec_free(&rows);
        vec_free(&all);
        return;
    }
    out_err(ST_SYNTAX);
}

int main(void) {
    Registry reg;
    Journal journal;
    Parsed parsed;
    int64_t seq = 0;
    char line[DOM_LINE_MAX];
    memset(&reg, 0, sizeof(Registry));
    memset(&journal, 0, sizeof(Journal));
    while (fgets(line, DOM_LINE_MAX, stdin) != NULL) {
        size_t length = strlen(line);
        if (length == DOM_LINE_MAX - 1 && line[length - 1] != '\n') {
            int ch = 0;
            while ((ch = fgetc(stdin)) != EOF && ch != '\n') {
                continue;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        trim_newline(line);
        if (line[0] == '\0') {
            continue;
        }
        if (lex_tokenize(line, &parsed) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.fields.count > 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        route(&reg, &journal, &seq, &parsed);
    }
    reg_free(&reg);
    jrn_free(&journal);
    return 0;
}
