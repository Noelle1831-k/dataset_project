#include "common.h"

StatusCode dispatch_command(Engine *engine, const char *command,
                            const Fields *fields, char *out, size_t cap, bool *stop) {
    *stop = false;
    if (strcmp(command, "INIT") == 0) {
        return ops_init(engine, fields, out, cap);
    }
    if (strcmp(command, "ROLL") == 0) {
        return ops_roll(engine, fields, out, cap);
    }
    if (strcmp(command, "INSPECT") == 0) {
        return ops_inspect(engine, fields, out, cap);
    }
    if (strcmp(command, "FILTER") == 0) {
        return ops_filter(engine, fields, out, cap);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, fields, out, cap);
    }
    if (strcmp(command, "UNDO") == 0) {
        return ops_undo(engine, fields, out, cap);
    }
    if (strcmp(command, "STATS") == 0) {
        return ops_stats(engine, fields, out, cap);
    }
    return ST_UNKNOWN;
}

int main(void) {
    static Engine engine;
    char line[LINE_CAP];
    ops_init_engine(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        char output[TEXT_CAP];
        output[0] = '\0';
        StatusCode status = lex_parse_line(line, &parsed);
        bool stop = false;
        if (status != ST_OK) {
            snprintf(output, sizeof(output), "ERR %s", lex_status_name(status));
        } else if (parsed.command[0] == '\0') {
            continue;
        } else if (strcmp(parsed.command, "EXIT") == 0
                   || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.fields.count > 0) {
                snprintf(output, sizeof(output), "ERR ARG");
            } else {
                snprintf(output, sizeof(output), "BYE");
                stop = true;
            }
        } else {
            status = dispatch_command(&engine, parsed.command, &parsed.fields,
                                      output, sizeof(output), &stop);
            if (status != ST_OK) {
                snprintf(output, sizeof(output), "ERR %s", lex_status_name(status));
            }
        }
        if (output[0] != '\0') {
            printf("%s\n", output);
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
