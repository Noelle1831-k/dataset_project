#include "common.h"

static StatusCode dispatch(Registry *registry, Journal *journal,
                           const ParsedLine *line, Output *out, bool *stop) {
    *stop = false;
    if (strcmp(line->command, "EXIT") == 0 ||
        strcmp(line->command, "QUIT") == 0) {
        *stop = true;
        return ST_OK;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        return ops_register(registry, journal, line, out);
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        return ops_update(registry, journal, line, out);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        return ops_remove(registry, journal, line, out);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, line, out);
    }
    if (strcmp(line->command, "SEARCH") == 0) {
        return srch_run(registry, line, out);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        return met_report(registry, line, out);
    }
    if (strcmp(line->command, "INSPECT") == 0) {
        return ops_inspect(registry, line, out);
    }
    return ST_SYNTAX;
}

int main(void) {
    static Registry registry;
    static Journal journal;
    static Output output;
    reg_init(&registry);
    jrn_init(&journal);
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *start = line;
        while (*start != '\0' && isspace((unsigned char)*start)) {
            start += 1;
        }
        char *end = start + strlen(start);
        while (end > start && isspace((unsigned char)end[-1])) {
            end -= 1;
        }
        *end = '\0';
        if (start[0] == '\0') {
            continue;
        }
        ParsedLine parsed;
        output.count = 0;
        bool stop = false;
        StatusCode status = lex_parse_line(start, &parsed);
        if (status == ST_OK) {
            status = dispatch(&registry, &journal, &parsed, &output, &stop);
        }
        if (status != ST_OK) {
            output.count = 0;
            out_add(&output, "ERR %s", lex_status_text(status));
        }
        for (int index = 0; index < output.count; ++index) {
            printf("%s\n", output.lines[index]);
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
