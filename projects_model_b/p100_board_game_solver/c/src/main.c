#include "common.h"

static void route(OperationEngine *engine, const Parsed *parsed,
                  Response *response)
{
    if (strcmp(parsed->command, "INIT") == 0) {
        ops_initialize(engine, parsed, response);
    } else if (strcmp(parsed->command, "ADD") == 0) {
        ops_add(engine, parsed, response);
    } else if (strcmp(parsed->command, "MOVE") == 0) {
        ops_move(engine, parsed, response);
    } else if (strcmp(parsed->command, "FILTER") == 0) {
        srch_filter(engine, parsed, response);
    } else if (strcmp(parsed->command, "RANK") == 0) {
        srch_rank(engine, parsed, response);
    } else if (strcmp(parsed->command, "REPORT") == 0) {
        if (lex_has(parsed, "id")) {
            met_unit_report(engine, parsed, response);
        } else {
            met_report(engine, parsed, response);
        }
    } else if (strcmp(parsed->command, "UNDO") == 0) {
        ops_undo(engine, parsed, response);
    } else {
        res_error(response, "UNKNOWN");
    }
}

static void render(const Response *response)
{
    int index;
    if (response->err != NULL) {
        printf("ERR %s\n", response->err);
        return;
    }
    for (index = 0; index < response->count; ++index) {
        printf("%s\n", response->lines[index]);
    }
}

int main(void)
{
    OperationEngine engine;
    char line[1024];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Parsed parsed;
        Response response;
        lex_parse_line(line, &parsed);
        if (parsed.blank) {
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        res_init(&response);
        if (parsed.err != NULL) {
            res_error(&response, parsed.err);
        } else {
            route(&engine, &parsed, &response);
        }
        render(&response);
    }
    ops_free(&engine);
    return 0;
}
