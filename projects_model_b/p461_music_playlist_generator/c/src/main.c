#include "common.h"

static StatusCode dispatch(const LexLine *line, OperationEngine *engine,
                           const Registry *registry, bool *stop) {
    char message[512];
    StatusCode status;
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (line->count != 0) return ST_SYNTAX;
        *stop = true;
        return ST_OK;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        status = ops_register(engine, line, message, sizeof(message));
        if (status == ST_OK) fprintf(stdout, "%s\n", message);
        return status;
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        status = ops_update(engine, line, message, sizeof(message));
        if (status == ST_OK) fprintf(stdout, "%s\n", message);
        return status;
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        status = ops_remove(engine, line, message, sizeof(message));
        if (status == ST_OK) fprintf(stdout, "%s\n", message);
        return status;
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        status = ops_rollback(engine, line, message, sizeof(message));
        if (status == ST_OK) fprintf(stdout, "%s\n", message);
        return status;
    }
    if (strcmp(line->command, "FILTER") == 0) {
        return srch_filter(registry, line, stdout);
    }
    if (strcmp(line->command, "PLAYLIST") == 0) {
        return srch_playlist(registry, line, stdout);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        return met_report(registry, line, stdout);
    }
    return ST_UNKNOWN_COMMAND;
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char raw[LINE_CAP];
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexLine line;
        StatusCode status;
        bool stop = false;
        if (lex_blank(raw)) continue;
        status = lex_parse(raw, &line);
        if (status == ST_OK) status = dispatch(&line, &engine, &registry, &stop);
        if (status != ST_OK) fprintf(stdout, "ERR %s\n", st_code(status));
        if (stop) break;
    }
    return 0;
}
