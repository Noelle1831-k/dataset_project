#include "common.h"

static void route(OperationEngine *engine, const Request *request, Result *result, bool *stop) {
    res_init(result);
    *stop = false;
    if (strcmp(request->command, "EXIT") == 0 || strcmp(request->command, "QUIT") == 0) {
        if (request->valid && request->pair_count > 0) {
            res_fail(result, ST_SYNTAX);
            return;
        }
        res_add(result, "BYE");
        *stop = true;
        return;
    }
    if (strcmp(request->command, "INIT") == 0) {
        if (!request->valid) {
            res_fail(result, ST_SYNTAX);
            return;
        }
        *result = ops_init(engine, request);
    } else if (strcmp(request->command, "MOVE") == 0) {
        if (!request->valid) {
            res_fail(result, ST_SYNTAX);
            return;
        }
        *result = ops_move(engine, request);
    } else if (strcmp(request->command, "ENGAGE") == 0) {
        if (!request->valid) {
            res_fail(result, ST_SYNTAX);
            return;
        }
        *result = ops_engage(engine, request);
    } else if (strcmp(request->command, "UPGRADE") == 0) {
        if (!request->valid) {
            res_fail(result, ST_SYNTAX);
            return;
        }
        *result = ops_upgrade(engine, request);
    } else if (strcmp(request->command, "ROLLBACK") == 0) {
        if (!request->valid) {
            res_fail(result, ST_SYNTAX);
            return;
        }
        *result = ops_rollback(engine, request);
    } else if (strcmp(request->command, "QUERY") == 0) {
        if (!request->valid) {
            res_fail(result, ST_SYNTAX);
            return;
        }
        *result = srch_query(&engine->state, &engine->registry, request);
    } else if (strcmp(request->command, "REPORT") == 0) {
        if (request->valid && request->pair_count > 0) {
            res_fail(result, ST_SYNTAX);
            return;
        }
        *result = met_report(&engine->state, &engine->registry, &engine->journal);
    } else {
        res_fail(result, ST_COMMAND);
    }
}

int main(void) {
    OperationEngine engine;
    char raw[512];
    ops_engine_init(&engine);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char *line = lex_trim(raw);
        Request request;
        Result result;
        bool stop = false;
        int index = 0;
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }
        lex_parse_request(line, &request);
        if (!request.present) {
            continue;
        }
        route(&engine, &request, &result, &stop);
        if (result.status == ST_OK) {
            for (index = 0; index < result.count; index++) {
                printf("%s\n", result.lines[index]);
            }
        } else {
            printf("ERR %s\n", st_code(result.status));
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&engine.journal);
    return 0;
}
