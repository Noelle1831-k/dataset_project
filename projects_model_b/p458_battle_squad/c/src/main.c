#include "common.h"

StatusCode dispatch(OperationEngine *engine, const char *command, const Fields *fields) {
    if (strcmp(command, "RECRUIT") == 0) {
        return ops_recruit(engine, fields);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(engine, fields);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(engine, fields);
    }
    if (strcmp(command, "DRILL") == 0) {
        return ops_drill(engine, fields);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(engine, fields);
    }
    if (strcmp(command, "ROSTER") == 0) {
        return srch_run_roster(&engine->registry, fields);
    }
    if (strcmp(command, "STATS") == 0) {
        StatusCode status = lex_require_keys(fields, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        met_render_stats(&engine->registry, &engine->battle);
        return ST_OK;
    }
    return ST_UNKNOWN;
}

int main(void) {
    OperationEngine engine;
    StatusCode init = ops_init(&engine);
    if (init != ST_OK) {
        printf("ERR %s\n", st_tag(init));
        return 0;
    }
    char line[512];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        if (lex_tokenize(line, &tokens) != ST_OK) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char command[MAX_TOKEN];
        snprintf(command, sizeof(command), "%s", tokens.items[0]);
        lex_upper(command);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        Fields fields;
        StatusCode status = lex_parse_fields(&tokens, 1, &fields);
        if (status == ST_OK) {
            status = dispatch(&engine, command, &fields);
        }
        if (status != ST_OK) {
            printf("ERR %s\n", st_tag(status));
        }
    }
    ops_destroy(&engine);
    return 0;
}
