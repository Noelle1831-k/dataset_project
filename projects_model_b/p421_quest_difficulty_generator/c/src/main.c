#include "common.h"

static StatusCode dispatch(Engine *engine, const ParsedLine *line, bool *stop) {
    *stop = false;
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        StatusCode status = lex_require_keys(line, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        printf("OK BYE\n");
        *stop = true;
        return ST_OK;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        return ops_register(engine, line);
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        return ops_update(engine, line);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        return ops_remove(engine, line);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, line);
    }
    if (strcmp(line->command, "FILTER") == 0) {
        return srch_filter(&engine->registry, line);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        StatusCode status = ST_OK;
        met_report(&engine->registry, line, &status);
        return status;
    }
    return ST_UNKNOWN;
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char buffer[2048];
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        ParsedLine line;
        StatusCode status = lex_parse_line(buffer, &line);
        if (status == ST_EMPTY) {
            continue;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        bool stop = false;
        status = dispatch(&engine, &line, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
        }
        if (stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
