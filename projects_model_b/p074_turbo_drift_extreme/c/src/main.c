#include "common.h"

static void run_statistics(Registry *registry, Response *response) {
    Driver drivers[REG_MAX];
    int count = reg_copy(registry, drivers, REG_MAX);
    Metrics metrics = met_compute(drivers, count);
    char line[RESP_LINE];
    met_format_stats(&metrics, line, sizeof(line));
    resp_clear(response);
    resp_addf(response, "%s", line);
}

static void dispatch(Registry *registry, Journal *journal, const LexRequest *request,
                     Response *response) {
    OpsEngine engine;
    engine.registry = registry;
    engine.journal = journal;
    resp_clear(response);
    if (strcmp(request->command, "EXIT") == 0 || strcmp(request->command, "QUIT") == 0) {
        response->stop = true;
        return;
    }
    if (strcmp(request->command, "REGISTER") == 0) {
        ops_register(&engine, &request->fields, response);
    } else if (strcmp(request->command, "TUNE") == 0) {
        ops_tune(&engine, &request->fields, response);
    } else if (strcmp(request->command, "RUN") == 0) {
        ops_run(&engine, &request->fields, response);
    } else if (strcmp(request->command, "UNDO") == 0) {
        if (request->fields.count == 0) {
            ops_undo(&engine, response);
        } else {
            resp_addf(response, "ERR ARG");
        }
    } else if (strcmp(request->command, "FILTER") == 0) {
        srch_filter(registry, &request->fields, response);
    } else if (strcmp(request->command, "LEADERBOARD") == 0) {
        srch_leaderboard(registry, &request->fields, response);
    } else if (strcmp(request->command, "STATS") == 0) {
        if (request->fields.count == 0) {
            run_statistics(registry, response);
        } else {
            resp_addf(response, "ERR ARG");
        }
    } else {
        resp_addf(response, "ERR CMD");
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    Response response;
    char line[LEX_MAX_LINE];
    memset(&registry, 0, sizeof(registry));
    memset(&journal, 0, sizeof(journal));
    while (fgets(line, sizeof(line), stdin)) {
        LexRequest request;
        bool blank = true;
        StatusCode status = lex_parse_request(line, &request, &blank);
        if (status != ST_OK) {
            printf("ERR ARG\n");
            continue;
        }
        if (blank) {
            continue;
        }
        dispatch(&registry, &journal, &request, &response);
        if (response.count == 0 && !response.stop) {
            printf("ERR ARG\n");
        }
        for (int index = 0; index < response.count; index++) {
            printf("%s\n", response.lines[index]);
        }
        if (response.stop) {
            break;
        }
    }
    return 0;
}
