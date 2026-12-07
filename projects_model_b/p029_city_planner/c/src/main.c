#include "common.h"

static StatusCode dispatch_command(OperationEngine *engine,
                                   const Registry *registry,
                                   const ParsedRequest *request,
                                   LineBuffer *output) {
    char line[CITY_LINE_CAP];
    StatusCode status;
    if (strcmp(request->command, "QUERY") == 0) {
        return srch_run_query(registry, request, output);
    }
    if (strcmp(request->command, "INIT") == 0) {
        status = ops_initialize(engine, request, line, sizeof(line));
    } else if (strcmp(request->command, "BUILD") == 0) {
        status = ops_build(engine, request, line, sizeof(line));
    } else if (strcmp(request->command, "UPGRADE") == 0) {
        status = ops_upgrade(engine, request, line, sizeof(line));
    } else if (strcmp(request->command, "DEMOLISH") == 0) {
        status = ops_demolish(engine, request, line, sizeof(line));
    } else if (strcmp(request->command, "STEP") == 0) {
        status = ops_step(engine, request, line, sizeof(line));
    } else if (strcmp(request->command, "ROLLBACK") == 0) {
        status = ops_rollback(engine, request, line, sizeof(line));
    } else {
        return ST_COMMAND;
    }
    if (status == ST_OK) lb_add(output, line);
    return status;
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_clear(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    char input[4096];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        ParsedRequest request;
        StatusCode status = lex_parse_line(input, &request);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code_name(status));
            continue;
        }
        if (!request.present) continue;
        if (request.stop) break;
        LineBuffer output;
        lb_reset(&output);
        status = dispatch_command(&engine, &registry, &request, &output);
        if (status != ST_OK) {
            printf("ERR %s\n", status_code_name(status));
            continue;
        }
        for (int index = 0; index < output.count; ++index) {
            printf("%s\n", output.lines[index]);
        }
    }
    return 0;
}
