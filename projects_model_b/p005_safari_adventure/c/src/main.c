#include "common.h"

static bool command_known(const char *command) {
    return strcmp(command, "INIT") == 0 || strcmp(command, "REGISTER") == 0 ||
           strcmp(command, "ACT") == 0 || strcmp(command, "QUERY") == 0 ||
           strcmp(command, "ROLLBACK") == 0 || strcmp(command, "REPORT") == 0 ||
           strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0;
}

static const char *dispatch(OperationEngine *engine, const LexLine *line,
                            LineList *out, bool *should_stop) {
    *should_stop = false;
    if (!command_known(line->command)) return "UNKNOWN_COMMAND";
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (line->arg_count != 0 || line->positional_count != 0) return "BAD_ARG";
        ll_add(out, "BYE");
        *should_stop = true;
        return NULL;
    }
    if (strcmp(line->command, "ACT") == 0) return ops_act(engine, line, out);
    if (line->positional_count != 0) return "BAD_ARG";
    if (strcmp(line->command, "INIT") == 0) return ops_start(engine, line, out);
    if (strcmp(line->command, "REGISTER") == 0) return ops_register(engine, line, out);
    if (strcmp(line->command, "QUERY") == 0) return ops_query(engine, line, out);
    if (strcmp(line->command, "ROLLBACK") == 0) return ops_rollback(engine, line, out);
    return ops_report(engine, line, out);
}

int main(void) {
    OperationEngine engine;
    ops_engine_init(&engine);
    char raw[8192];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        size_t length = strlen(raw);
        while (length > 0 && (raw[length - 1] == '\n' || raw[length - 1] == '\r')) {
            raw[--length] = '\0';
        }
        LexLine line;
        const char *error = NULL;
        int parsed = lex_parse(raw, &line, &error);
        if (parsed < 0) {
            printf("ERR %s\n", error);
            continue;
        }
        if (parsed == 0) continue;
        LineList output;
        ll_init(&output);
        bool should_stop = false;
        error = dispatch(&engine, &line, &output, &should_stop);
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            for (int index = 0; index < output.count; ++index) {
                printf("%s\n", output.items[index]);
            }
        }
        ll_free(&output);
        if (should_stop) break;
    }
    ops_engine_free(&engine);
    return 0;
}
