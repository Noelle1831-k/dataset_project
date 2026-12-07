#include "common.h"

static int is_blank(const char *line) {
    for (const char *p = line; *p; ++p) if (!isspace((unsigned char)*p)) return 0;
    return 1;
}

static StatusCode route_query(Engine *engine, const Parsed *args) {
    const char *mode = lex_get(args, "mode");
    if (mode == NULL || strcmp(mode, "filter") == 0) return srch_filter(&engine->reg, args);
    if (strcmp(mode, "top") == 0) return srch_top(&engine->reg, args);
    if (strcmp(mode, "stats") == 0) return met_stats(&engine->reg, args);
    return ST_BAD_ARG;
}

static StatusCode dispatch(Engine *engine, const Parsed *parsed, int *stop) {
    *stop = 0;
    if (parsed->stop) { *stop = 1; return ST_OK; }
    if (strcmp(parsed->command, "CREATE") == 0) return ops_create(engine, parsed);
    if (strcmp(parsed->command, "NOTE") == 0) return ops_note(engine, parsed);
    if (strcmp(parsed->command, "UPDATE") == 0) return ops_update(engine, parsed);
    if (strcmp(parsed->command, "REMOVE") == 0) return ops_remove(engine, parsed);
    if (strcmp(parsed->command, "ROLLBACK") == 0) return ops_rollback(engine, parsed);
    if (strcmp(parsed->command, "QUERY") == 0) return route_query(engine, parsed);
    return ST_SYNTAX;
}

int main(void) {
    static Engine engine;
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            int ch;
            while ((ch = fgetc(stdin)) != '\n' && ch != EOF) {}
            printf("ERR SYNTAX\n");
            continue;
        }
        if (is_blank(line)) continue;
        Parsed parsed;
        StatusCode status = lex_tokenize(line, &parsed);
        if (status != ST_OK) { printf("ERR %s\n", lex_code(status)); continue; }
        int stop = 0;
        status = dispatch(&engine, &parsed, &stop);
        if (status != ST_OK) printf("ERR %s\n", lex_code(status));
        if (stop) break;
    }
    return 0;
}
