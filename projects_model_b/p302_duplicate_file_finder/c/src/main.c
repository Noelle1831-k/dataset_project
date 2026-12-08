#include "common.h"

static bool blank_line(const char *line) {
    size_t i;
    for (i = 0; line[i] != '\0'; ++i)
        if (!isspace((unsigned char)line[i])) return false;
    return true;
}

int main(void) {
    char line[1024];
    Registry reg;
    Journal journal;
    reg_init(&reg);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        StatusCode status;
        bool stop = false;
        if (blank_line(line)) continue;
        status = lex_parse_line(line, &parsed);
        if (status == ST_EMPTY) continue;
        if (status == ST_OK) {
            if (strcmp(parsed.command, "INDEX") == 0) status = ops_index(&parsed, &reg, &journal);
            else if (strcmp(parsed.command, "UPDATE") == 0) status = ops_update(&parsed, &reg, &journal);
            else if (strcmp(parsed.command, "REMOVE") == 0) status = ops_remove(&parsed, &reg, &journal);
            else if (strcmp(parsed.command, "ROLLBACK") == 0) status = ops_rollback(&parsed, &reg, &journal);
            else if (strcmp(parsed.command, "REPORT") == 0) {
                int stats_mode;
                size_t top;
                status = met_prepare_report(&parsed, &stats_mode, &top);
                if (status == ST_OK) {
                    if (stats_mode) met_render_stats(&reg);
                    else met_render_groups(&reg, top);
                }
            } else if (strcmp(parsed.command, "FILTER") == 0) {
                FilterSpec spec;
                FileRecord matches[MAX_ACTIVE];
                int count;
                status = srch_prepare_filter(&parsed, &spec);
                if (status == ST_OK) {
                    count = srch_filter(&reg, &spec, matches);
                    met_render_filter(matches, count, spec.limit);
                }
            } else if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
                status = lex_require_only(&parsed, NULL, 0);
                if (status == ST_OK) {
                    printf("BYE active=%d history=%d\n", reg.count, jrn_size(&journal));
                    stop = true;
                }
            } else status = ST_SYNTAX;
        }
        if (status != ST_OK) printf("%s\n", status_text(status));
        if (stop) break;
    }
    return 0;
}
