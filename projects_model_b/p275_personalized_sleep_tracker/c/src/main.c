#include "common.h"

static StatusCode dispatch(Engine *engine, const Parsed *parsed) {
    const char *command = parsed->command;
    if (strcmp(command, "REGISTER") == 0) return ops_register(engine, parsed);
    if (strcmp(command, "LOG") == 0) return ops_log(engine, parsed);
    if (strcmp(command, "UPDATE") == 0) return ops_update(engine, parsed);
    if (strcmp(command, "REMOVE") == 0) return ops_remove(engine, parsed);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(engine, parsed);
    if (strcmp(command, "QUERY") == 0) return srch_query(&engine->registry, parsed);
    if (strcmp(command, "REPORT") == 0) return met_report(&engine->registry, parsed);
    return ST_UNKNOWN;
}

int main(void) {
    static Engine engine;
    char line[256];
    reg_init(&engine.registry);
    jrn_init(&engine.journal, &engine.registry);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        StatusCode status;
        if (lex_blank(line)) continue;
        status = lex_parse(line, &parsed);
        if (status != ST_OK) {
            printf("%s\n", st_code(status));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.npairs != 0) printf("%s\n", st_code(ST_SYNTAX));
            break;
        }
        status = dispatch(&engine, &parsed);
        if (status != ST_OK) printf("%s\n", st_code(status));
    }
    return 0;
}
