#include "common.h"

static int fail(const Err *err) {
    printf("ERR %s\n", err->code);
    return 0;
}

static int dispatch(const Command *command, Registry *registry, Journal *journal,
                    bool *stop) {
    Err err;
    const char *cmd = command->name;
    *stop = false;
    if (strcmp(cmd, "REGISTER") == 0) {
        const char *allowed[] = {"id", "car", "pace", "grip"};
        char id[ID_LEN];
        CarKind car;
        int64_t pace;
        int64_t grip;
        Racer racer;
        if (!lex_check_keys(command, allowed, 4, &err)) return fail(&err);
        if (!lex_id(command, "id", true, id, &err)) return fail(&err);
        if (!lex_car(command, "car", true, &car, &err)) return fail(&err);
        if (!lex_int(command, "pace", 0, 100, true, 0, &pace, &err)) return fail(&err);
        if (!lex_int(command, "grip", 0, 100, true, 0, &grip, &err)) return fail(&err);
        if (!ops_register(registry, journal, id, car, (int)pace, (int)grip, &racer, &err)) {
            return fail(&err);
        }
        printf("OK REGISTER id=%s status=%s score=0 best=-1 penalty=0\n",
               racer.id, dom_status_name(racer.status));
    } else if (strcmp(cmd, "SPRINT") == 0) {
        const char *allowed[] = {"id", "laps", "traffic", "weather"};
        char id[ID_LEN];
        int64_t laps;
        int64_t traffic;
        WeatherKind weather;
        SprintResult result;
        if (!lex_check_keys(command, allowed, 4, &err)) return fail(&err);
        if (!lex_id(command, "id", true, id, &err)) return fail(&err);
        if (!lex_int(command, "laps", 1, 8, true, 0, &laps, &err)) return fail(&err);
        if (!lex_int(command, "traffic", 0, 100, true, 0, &traffic, &err)) return fail(&err);
        if (!lex_weather(command, "weather", false, &weather, &err)) return fail(&err);
        if (!ops_sprint(registry, journal, id, (int)laps, (int)traffic, weather,
                        &result, &err)) {
            return fail(&err);
        }
        printf("OK SPRINT id=%s time=%" PRId64 " points=%" PRId64
               " best=%" PRId64 " runs=%d score=%" PRId64 " status=%s\n",
               result.racer.id, result.time, result.points, result.racer.best_ms,
               result.racer.runs, result.racer.score, dom_status_name(result.racer.status));
    } else if (strcmp(cmd, "PENALTY") == 0) {
        const char *allowed[] = {"id", "points"};
        char id[ID_LEN];
        int64_t points;
        Racer racer;
        if (!lex_check_keys(command, allowed, 2, &err)) return fail(&err);
        if (!lex_id(command, "id", true, id, &err)) return fail(&err);
        if (!lex_int(command, "points", 1, 50, true, 0, &points, &err)) return fail(&err);
        if (!ops_penalty(registry, journal, id, (int)points, &racer, &err)) return fail(&err);
        printf("OK PENALTY id=%s penalty=%" PRId64 " status=%s\n",
               racer.id, racer.penalty, dom_status_name(racer.status));
    } else if (strcmp(cmd, "UNDO") == 0) {
        if (!lex_check_keys(command, NULL, 0, &err)) return fail(&err);
        if (!jrn_undo(journal, registry)) {
            err_set(&err, "EMPTY_JOURNAL");
            return fail(&err);
        }
        printf("OK UNDO remaining=%d\n", jrn_depth(journal));
    } else if (strcmp(cmd, "FILTER") == 0) {
        const char *allowed[] = {"status", "car", "min_net"};
        FilterSpec spec;
        Racer rows[MAX_RACERS];
        int count;
        memset(&spec, 0, sizeof(spec));
        if (!lex_check_keys(command, allowed, 3, &err)) return fail(&err);
        if (lex_value(command, "status") != NULL) {
            spec.has_status = true;
            if (!lex_status(command, "status", true, &spec.status, &err)) return fail(&err);
        }
        if (lex_value(command, "car") != NULL) {
            spec.has_car = true;
            if (!lex_car(command, "car", true, &spec.car, &err)) return fail(&err);
        }
        if (lex_value(command, "min_net") != NULL) {
            spec.has_min_net = true;
            if (!lex_int(command, "min_net", -1000000000, 1000000000, true, 0,
                         &spec.min_net, &err)) return fail(&err);
        }
        count = srch_filter(registry, &spec, rows, MAX_RACERS);
        met_filter(rows, count);
    } else if (strcmp(cmd, "LEADERBOARD") == 0) {
        const char *allowed[] = {"metric", "k"};
        MetricKind metric;
        int64_t limit;
        LeaderRow rows[MAX_RACERS];
        int count;
        if (!lex_check_keys(command, allowed, 2, &err)) return fail(&err);
        if (!lex_metric(command, "metric", false, &metric, &err)) return fail(&err);
        if (!lex_int(command, "k", 1, 20, false, 5, &limit, &err)) return fail(&err);
        count = srch_leader(registry, metric, (int)limit, rows, MAX_RACERS);
        met_leaderboard(metric, rows, count);
    } else if (strcmp(cmd, "INSPECT") == 0) {
        const char *allowed[] = {"id"};
        char id[ID_LEN];
        Racer *racer;
        if (!lex_check_keys(command, allowed, 1, &err)) return fail(&err);
        if (!lex_id(command, "id", true, id, &err)) return fail(&err);
        racer = reg_find(registry, id);
        if (racer == NULL) {
            err_set(&err, "NOT_FOUND");
            return fail(&err);
        }
        met_inspect_line(racer);
    } else if (strcmp(cmd, "REPORT") == 0) {
        if (!lex_check_keys(command, NULL, 0, &err)) return fail(&err);
        met_report(registry);
    } else if (strcmp(cmd, "EXIT") == 0 || strcmp(cmd, "QUIT") == 0) {
        if (command->pair_count > 0) {
            err_set(&err, "BAD_ARG");
            return fail(&err);
        }
        *stop = true;
    } else {
        err_set(&err, "UNKNOWN_COMMAND");
        return fail(&err);
    }
    return 1;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[LINE_LEN];
    reg_init(&registry);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        Command command;
        Err err;
        StatusCode parsed;
        bool stop;
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[--length] = '\0';
        }
        if (strspn(line, " \t\r\n") == strlen(line)) continue;
        parsed = lex_parse_line(line, &command, &err);
        if (parsed != ST_OK) {
            fail(&err);
            continue;
        }
        if (!dispatch(&command, &registry, &journal, &stop)) continue;
        if (stop) break;
    }
    jrn_free(&journal);
    return 0;
}
