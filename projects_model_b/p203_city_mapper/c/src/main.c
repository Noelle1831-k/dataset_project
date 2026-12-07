#include "common.h"

static const char *const STATION_KEYS[] = {"entity", "id", "zone", "hub"};
static const char *const ROUTE_KEYS[] = {
    "entity", "id", "from", "to", "mode", "minutes", "distance", "fare",
    "emission", "traffic"
};
static const char *const UPDATE_KEYS[] = {
    "id", "minutes", "traffic", "status", "fare", "distance", "emission"
};
static const char *const PLAN_KEYS[] = {"from", "to", "preference"};
static const char *const FILTER_KEYS[] = {
    "id", "mode", "from", "to", "status", "min_minutes", "max_minutes",
    "min_fare", "max_fare", "sort", "order", "limit"
};
static const char *const REPORT_KEYS[] = {
    "id", "mode", "from", "to", "status", "min_minutes", "max_minutes",
    "min_fare", "max_fare", "sort", "order", "limit", "scope"
};
static const char *const REMOVE_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"steps"};
static const char *const EMPTY_KEYS[] = {NULL};

#define KEY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

static StatusCode dispatch(Engine *engine, const Line *line, bool *stop) {
    StatusCode status;
    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        status = lex_ensure_keys(line, EMPTY_KEYS, 0);
        if (status != ST_OK) return status;
        *stop = true;
        return ST_OK;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        const char *entity = lex_text(line, "entity");
        if (entity == NULL) return ST_BAD_ARG;
        if (strcmp(entity, "station") == 0) {
            status = lex_ensure_keys(line, STATION_KEYS, KEY_COUNT(STATION_KEYS));
        } else if (strcmp(entity, "route") == 0) {
            status = lex_ensure_keys(line, ROUTE_KEYS, KEY_COUNT(ROUTE_KEYS));
        } else {
            return ST_BAD_ARG;
        }
        if (status != ST_OK) return status;
        return ops_register(engine, line);
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        status = lex_ensure_keys(line, UPDATE_KEYS, KEY_COUNT(UPDATE_KEYS));
        if (status != ST_OK) return status;
        return ops_update(engine, line);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        status = lex_ensure_keys(line, REMOVE_KEYS, KEY_COUNT(REMOVE_KEYS));
        if (status != ST_OK) return status;
        return ops_remove(engine, line);
    }
    if (strcmp(line->command, "PLAN") == 0) {
        status = lex_ensure_keys(line, PLAN_KEYS, KEY_COUNT(PLAN_KEYS));
        if (status != ST_OK) return status;
        return ops_plan(engine, line);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        status = lex_ensure_keys(line, ROLLBACK_KEYS, KEY_COUNT(ROLLBACK_KEYS));
        if (status != ST_OK) return status;
        return ops_rollback(engine, line);
    }
    if (strcmp(line->command, "FILTER") == 0 || strcmp(line->command, "REPORT") == 0) {
        RouteQuery query;
        Route *selected = NULL;
        size_t selected_count = 0;
        bool is_filter = strcmp(line->command, "FILTER") == 0;
        const char *scope;
        status = lex_ensure_keys(line, is_filter ? FILTER_KEYS : REPORT_KEYS,
                                 is_filter ? KEY_COUNT(FILTER_KEYS) : KEY_COUNT(REPORT_KEYS));
        if (status != ST_OK) return status;
        scope = lex_text(line, "scope");
        if (!is_filter && scope != NULL && strcmp(scope, "network") != 0) return ST_BAD_ARG;
        status = srch_query(line, &query);
        if (status != ST_OK) return status;
        status = srch_select(engine->registry, &query, &selected, &selected_count);
        if (status != ST_OK) {
            free(selected);
            return status;
        }
        if (is_filter) {
            met_print_filter(selected, selected_count);
        } else {
            ReportStats stats = met_summarize(engine->registry, selected, selected_count);
            met_print_report(&stats);
        }
        free(selected);
        return ST_OK;
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    Engine engine;
    char line[4096];
    bool stop = false;
    reg_init(&registry);
    if (eng_init(&engine, &registry, &journal) != ST_OK) {
        fprintf(stderr, "ERR ARG\n");
        return 0;
    }
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        Line parsed;
        StatusCode status;
        int parse_result = lex_parse(line, &parsed);
        if (parse_result == 0) continue;
        if (parse_result < 0) {
            printf("ERR %s\n", status_name(ST_SYNTAX));
            continue;
        }
        status = dispatch(&engine, &parsed, &stop);
        if (status != ST_OK) printf("ERR %s\n", status_name(status));
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
