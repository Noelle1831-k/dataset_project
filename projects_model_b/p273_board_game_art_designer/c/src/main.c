#include "common.h"

static bool known_command(const char *command) {
    return strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
        strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0 ||
        strcmp(command, "FILTER") == 0 || strcmp(command, "LEADERBOARD") == 0 ||
        strcmp(command, "REPORT") == 0 || strcmp(command, "INSPECT") == 0;
}

static bool blank_line(const char *line) {
    for (const char *p = line; *p != '\0'; ++p) {
        if (!isspace((unsigned char)*p)) return false;
    }
    return true;
}

static StatusCode dispatch(const Parsed *parsed, OperationEngine *engine, StrList *out) {
    if (strcmp(parsed->command, "REGISTER") == 0) return ops_register(engine, &parsed->fields, out);
    if (strcmp(parsed->command, "UPDATE") == 0) return ops_update(engine, &parsed->fields, out);
    if (strcmp(parsed->command, "REMOVE") == 0) return ops_remove(engine, &parsed->fields, out);
    if (strcmp(parsed->command, "ROLLBACK") == 0) return ops_rollback(engine, &parsed->fields, out);
    if (strcmp(parsed->command, "FILTER") == 0) return srch_filter(engine->registry, &parsed->fields, out);
    if (strcmp(parsed->command, "LEADERBOARD") == 0) return srch_leaderboard(engine->registry, &parsed->fields, out);
    if (strcmp(parsed->command, "INSPECT") == 0) {
        Asset *asset = NULL;
        StatusCode code = ops_inspect(engine, &parsed->fields, &asset);
        if (code != ST_OK) return code;
        char line[256];
        met_format_asset(asset, line, sizeof(line));
        return sl_push(out, line) ? ST_OK : ST_BAD_ARG;
    }
    if (parsed->fields.count != 0) return ST_BAD_ARG;
    char line[256];
    met_report(engine->registry, line, sizeof(line));
    return sl_push(out, line) ? ST_OK : ST_BAD_ARG;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OperationEngine engine;
    ops_init(&engine, &registry, &journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') line[--len] = '\0';
        if (len > 0 && line[len - 1] == '\r') line[--len] = '\0';
        Parsed parsed = lex_parse_line(line);
        if (!parsed.ok) {
            if (!blank_line(line)) {
                printf("ERR SYNTAX\n");
                fflush(stdout);
            }
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) break;
        if (!known_command(parsed.command)) {
            printf("ERR UNKNOWN_COMMAND\n");
            continue;
        }
        StrList output;
        sl_init(&output);
        StatusCode code = dispatch(&parsed, &engine, &output);
        if (code == ST_OK) {
            for (size_t i = 0; i < output.count; ++i) printf("%s\n", output.items[i]);
        } else {
            printf("ERR %s\n", lex_code_name(code));
        }
        sl_free(&output);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
