#include "common.h"

static bool label_less(const PathLabel *left, const PathLabel *right) {
    if (left->primary != right->primary) return left->primary < right->primary;
    if (left->minutes != right->minutes) return left->minutes < right->minutes;
    if (left->fare != right->fare) return left->fare < right->fare;
    if (left->emission != right->emission) return left->emission < right->emission;
    if (left->hops != right->hops) return left->hops < right->hops;
    if (strcmp(left->route_path, right->route_path) != 0) {
        return strcmp(left->route_path, right->route_path) < 0;
    }
    return strcmp(left->station_path, right->station_path) < 0;
}

static int label_find(const LabelEntry *entries, size_t count, const char *station) {
    size_t index;
    for (index = 0; index < count; index++) {
        if (strcmp(entries[index].station, station) == 0) return (int)index;
    }
    return -1;
}

StatusCode eng_init(Engine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
    return jrn_init(journal, registry);
}

StatusCode ops_register(Engine *engine, const Line *line) {
    const char *entity = lex_text(line, "entity");
    StatusCode status;
    if (entity == NULL) return ST_BAD_ARG;
    if (strcmp(entity, "station") == 0) {
        Station station;
        status = dom_build_station(line, &station);
        if (status != ST_OK) return status;
        status = reg_add_station(engine->registry, &station);
        if (status != ST_OK) return status;
        status = jrn_record(engine->journal, engine->registry);
        if (status != ST_OK) return status;
        printf("OK REGISTERED type=station id=%s\n", station.id);
        return ST_OK;
    }
    if (strcmp(entity, "route") == 0) {
        Route route;
        status = dom_build_route(line, &route);
        if (status != ST_OK) return status;
        if (reg_station(engine->registry, route.from) == NULL ||
            reg_station(engine->registry, route.to) == NULL) {
            return ST_NOT_FOUND;
        }
        status = reg_add_route(engine->registry, &route);
        if (status != ST_OK) return status;
        status = jrn_record(engine->journal, engine->registry);
        if (status != ST_OK) return status;
        printf("OK REGISTERED type=route id=%s\n", route.id);
        return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode ops_update(Engine *engine, const Line *line) {
    const char *id = lex_text(line, "id");
    const Route *current;
    Route staged;
    bool changed = false;
    int64_t value;
    StatusCode status;
    if (id == NULL) return ST_NOT_FOUND;
    current = reg_route(engine->registry, id);
    if (current == NULL) return ST_NOT_FOUND;
    staged = *current;
    if (lex_has(line, "minutes")) {
        status = lex_int(line, "minutes", true, 0, &value);
        if (status != ST_OK || dom_check_int(value, 1, 1440, &staged.minutes) != ST_OK) {
            return ST_BAD_ARG;
        }
        changed = true;
    }
    if (lex_has(line, "traffic")) {
        status = lex_int(line, "traffic", true, 0, &value);
        if (status != ST_OK || dom_check_int(value, 0, 5000, &staged.traffic) != ST_OK) {
            return ST_BAD_ARG;
        }
        changed = true;
    }
    if (lex_has(line, "status")) {
        if (dom_status(lex_text(line, "status"), staged.status) != ST_OK) return ST_BAD_ARG;
        changed = true;
    }
    if (lex_has(line, "fare")) {
        status = lex_int(line, "fare", true, 0, &value);
        if (status != ST_OK || dom_check_int(value, 0, 100000, &staged.fare) != ST_OK) {
            return ST_BAD_ARG;
        }
        changed = true;
    }
    if (lex_has(line, "distance")) {
        status = lex_int(line, "distance", true, 0, &value);
        if (status != ST_OK || dom_check_int(value, 1, 100000, &staged.distance) != ST_OK) {
            return ST_BAD_ARG;
        }
        changed = true;
    }
    if (lex_has(line, "emission")) {
        status = lex_int(line, "emission", true, 0, &value);
        if (status != ST_OK || dom_check_int(value, 0, 100000, &staged.emission) != ST_OK) {
            return ST_BAD_ARG;
        }
        changed = true;
    }
    if (!changed) return ST_BAD_ARG;
    status = reg_replace_route(engine->registry, &staged);
    if (status != ST_OK) return status;
    status = jrn_record(engine->journal, engine->registry);
    if (status != ST_OK) return status;
    printf("OK UPDATED id=%s\n", staged.id);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Line *line) {
    const char *id = lex_text(line, "id");
    StatusCode status;
    if (id == NULL) return ST_NOT_FOUND;
    if (reg_route(engine->registry, id) != NULL) {
        reg_remove_route(engine->registry, id);
        status = jrn_record(engine->journal, engine->registry);
        if (status != ST_OK) return status;
        printf("OK REMOVED id=%s cascaded=0\n", id);
        return ST_OK;
    }
    if (reg_station(engine->registry, id) != NULL) {
        size_t cascaded = reg_remove_station(engine->registry, id);
        status = jrn_record(engine->journal, engine->registry);
        if (status != ST_OK) return status;
        printf("OK REMOVED id=%s cascaded=%zu\n", id, cascaded);
        return ST_OK;
    }
    return ST_NOT_FOUND;
}

StatusCode ops_plan(Engine *engine, const Line *line) {
    const char *origin = lex_text(line, "from");
    const char *target = lex_text(line, "to");
    const char *preference = lex_text(line, "preference");
    LabelEntry *entries;
    size_t capacity;
    size_t index;
    size_t label_count = 0;
    size_t settled_count = 0;
    StatusCode status = ST_OK;
    if (preference == NULL) return ST_BAD_ARG;
    if (strcmp(preference, "fast") != 0 && strcmp(preference, "cheap") != 0 &&
        strcmp(preference, "green") != 0) {
        return ST_BAD_ARG;
    }
    if (origin == NULL || target == NULL ||
        reg_station(engine->registry, origin) == NULL ||
        reg_station(engine->registry, target) == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(origin, target) == 0) {
        printf("OK PLAN mode=%s cost=0 minutes=0 fare=0 hops=0 path=%s\n", preference, origin);
        return ST_OK;
    }
    capacity = engine->registry->station_count + 2;
    entries = (LabelEntry *)calloc(capacity, sizeof(LabelEntry));
    if (entries == NULL) return ST_BAD_ARG;
    snprintf(entries[0].station, DOM_ID_CAP, "%s", origin);
    entries[0].label.primary = 0;
    entries[0].label.minutes = 0;
    entries[0].label.fare = 0;
    entries[0].label.emission = 0;
    entries[0].label.hops = 0;
    snprintf(entries[0].label.station_path, LABEL_CAP, "%s", origin);
    snprintf(entries[0].label.token_path, LABEL_CAP, "%s", origin);
    label_count = 1;
    while (settled_count < label_count) {
        int best = -1;
        const PathLabel *base;
        for (index = 0; index < label_count; index++) {
            if (entries[index].settled) continue;
            if (best < 0 || label_less(&entries[index].label, &entries[best].label)) {
                best = (int)index;
            }
        }
        if (best < 0 || strcmp(entries[best].station, target) == 0) break;
        entries[best].settled = true;
        settled_count++;
        base = &entries[best].label;
        for (index = 0; index < engine->registry->route_count; index++) {
            const Route *route = &engine->registry->routes[index];
            PathLabel candidate;
            int found;
            int64_t effective;
            int64_t primary;
            if (strcmp(route->from, entries[best].station) != 0) continue;
            if (strcmp(route->status, "open") != 0) continue;
            effective = dom_effective_minutes(route);
            primary = base->primary;
            if (strcmp(preference, "fast") == 0) primary += effective;
            else if (strcmp(preference, "cheap") == 0) primary += route->fare;
            else primary += route->emission;
            memset(&candidate, 0, sizeof(candidate));
            candidate.primary = primary;
            candidate.minutes = base->minutes + effective;
            candidate.fare = base->fare + route->fare;
            candidate.emission = base->emission + route->emission;
            candidate.hops = base->hops + 1;
            snprintf(candidate.route_path, LABEL_CAP, "%s%s%s", base->route_path,
                     base->route_path[0] == '\0' ? "" : "/", route->id);
            snprintf(candidate.station_path, LABEL_CAP, "%s|%s",
                     base->station_path, route->to);
            snprintf(candidate.token_path, LABEL_CAP, "%s|%s|%s",
                     base->token_path, route->id, route->to);
            found = label_find(entries, label_count, route->to);
            if (found < 0) {
                if (label_count >= capacity) {
                    status = ST_BAD_ARG;
                    break;
                }
                snprintf(entries[label_count].station, DOM_ID_CAP, "%s", route->to);
                entries[label_count].label = candidate;
                label_count++;
            } else if (label_less(&candidate, &entries[found].label)) {
                entries[found].label = candidate;
            }
        }
        if (status != ST_OK) break;
    }
    if (status == ST_OK) {
        int target_index = label_find(entries, label_count, target);
        if (target_index < 0) {
            status = ST_NO_ROUTE;
        } else {
            const PathLabel *final = &entries[target_index].label;
            printf("OK PLAN mode=%s cost=%" PRId64 " minutes=%" PRId64
                   " fare=%" PRId64 " hops=%" PRId64 " path=%s\n",
                   preference, final->primary, final->minutes, final->fare,
                   final->hops, final->token_path);
        }
    }
    free(entries);
    return status;
}

StatusCode ops_rollback(Engine *engine, const Line *line) {
    int64_t steps;
    StatusCode status;
    status = lex_int(line, "steps", true, 0, &steps);
    if (status != ST_OK) return status;
    if (steps < 1 || steps > 200) return ST_BAD_ARG;
    status = jrn_rollback(engine->journal, steps, engine->registry);
    if (status != ST_OK) return status;
    printf("OK ROLLBACK steps=%" PRId64 "\n", steps);
    return ST_OK;
}
