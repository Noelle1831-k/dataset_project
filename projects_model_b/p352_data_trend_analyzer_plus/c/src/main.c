#include "common.h"

static bool known_command(const char *command) {
    return strcmp(command, "REGISTER") == 0 || strcmp(command, "INGEST") == 0 ||
           strcmp(command, "REVISE") == 0 || strcmp(command, "ROLLBACK") == 0 ||
           strcmp(command, "FILTER") == 0 || strcmp(command, "FORECAST") == 0;
}

static StatusCode dispatch(const ParsedLine *line, Registry *registry,
                           Journal *journal, Output *out) {
    if (strcmp(line->command, "REGISTER") == 0) {
        return ops_register(registry, journal, line, out);
    }
    if (strcmp(line->command, "INGEST") == 0) {
        return ops_ingest(registry, journal, line, out);
    }
    if (strcmp(line->command, "REVISE") == 0) {
        return ops_revise(registry, journal, line, out);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, line, out);
    }
    if (strcmp(line->command, "FILTER") == 0) {
        return srch_filter(registry, line, out);
    }
    return met_forecast(registry, line, out);
}

int main(void) {
    Registry registry;
    Journal journal;
    ParsedLine line;
    char text[512];
    memset(&registry, 0, sizeof(registry));
    memset(&journal, 0, sizeof(journal));
    while (fgets(text, sizeof(text), stdin) != NULL) {
        Output out;
        StatusCode status;
        size_t length = strlen(text);
        memset(&out, 0, sizeof(out));
        if (length > 0 && text[length - 1] == '\n') {
            text[length - 1] = '\0';
        } else if (!feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        status = lex_parse(text, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", dom_status_code(status));
            continue;
        }
        if (line.command[0] == '\0') {
            continue;
        }
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            if (line.count > 0) {
                printf("ERR ARG\n");
                continue;
            }
            break;
        }
        if (!known_command(line.command)) {
            printf("ERR CMD\n");
            continue;
        }
        status = dispatch(&line, &registry, &journal, &out);
        if (status != ST_OK) {
            printf("ERR %s\n", dom_status_code(status));
            continue;
        }
        {
            size_t index;
            for (index = 0; index < out.count; ++index) {
                printf("%s\n", out.lines[index]);
            }
        }
    }
    return 0;
}
