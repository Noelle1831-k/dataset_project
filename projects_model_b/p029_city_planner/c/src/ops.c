#include "common.h"

static StatusCode require_active(OperationEngine *engine) {
    return reg_active(engine->registry) ? ST_OK : ST_STATE;
}

StatusCode ops_initialize(OperationEngine *engine, const ParsedRequest *request,
                          char *output, size_t capacity) {
    int64_t budget = 0;
    StatusCode status = lex_parse_int(request, "budget", 1000, 0, 1000000, &budget);
    if (status != ST_OK) return status;
    reg_reset(engine->registry, budget);
    jrn_clear(engine->journal);
    snprintf(output, capacity,
             "OK INIT treasury=%" PRId64 " tick=0 buildings=0", budget);
    return ST_OK;
}

StatusCode ops_build(OperationEngine *engine, const ParsedRequest *request,
                     char *output, size_t capacity) {
    StatusCode status = require_active(engine);
    if (status != ST_OK) return status;
    char ident[CITY_MAX_ID];
    char kind_text[CITY_MAX_ID];
    char district[CITY_MAX_ID];
    status = lex_parse_ident(request, "id", true, ident, sizeof(ident));
    if (status != ST_OK) return status;
    status = lex_parse_ident(request, "kind", true, kind_text, sizeof(kind_text));
    if (status != ST_OK) return status;
    status = lex_parse_ident(request, "district", true, district, sizeof(district));
    if (status != ST_OK) return status;
    if (reg_count(engine->registry) >= CITY_MAX_BUILDINGS) return ST_LIMIT;
    if (reg_get(engine->registry, ident) != NULL) return ST_EXISTS;
    Building building;
    status = dom_make_building(ident, kind_text, district, &building);
    if (status != ST_OK) return status;
    int64_t cost = dom_profile(building.kind)->cost;
    if (engine->registry->state.treasury < cost) return ST_FUNDS;
    CityState snapshot;
    reg_snapshot(engine->registry, &snapshot);
    jrn_record(engine->journal, &snapshot, "BUILD");
    engine->registry->state.treasury -= cost;
    status = reg_add(engine->registry, &building);
    if (status != ST_OK) return status;
    snprintf(output, capacity,
             "OK BUILD id=%s kind=%s district=%s level=1 cost=%" PRId64
             " treasury=%" PRId64,
             ident, dom_kind_name(building.kind), building.district, cost,
             engine->registry->state.treasury);
    return ST_OK;
}

StatusCode ops_upgrade(OperationEngine *engine, const ParsedRequest *request,
                       char *output, size_t capacity) {
    StatusCode status = require_active(engine);
    if (status != ST_OK) return status;
    char ident[CITY_MAX_ID];
    status = lex_parse_ident(request, "id", true, ident, sizeof(ident));
    if (status != ST_OK) return status;
    Building *building = reg_get_mut(engine->registry, ident);
    if (building == NULL) return ST_NOT_FOUND;
    if (building->level >= CITY_MAX_LEVEL) return ST_LIMIT;
    int64_t cost = dom_profile(building->kind)->upgrade * building->level;
    if (engine->registry->state.treasury < cost) return ST_FUNDS;
    CityState snapshot;
    reg_snapshot(engine->registry, &snapshot);
    jrn_record(engine->journal, &snapshot, "UPGRADE");
    engine->registry->state.treasury -= cost;
    building->level += 1;
    snprintf(output, capacity,
             "OK UPGRADE id=%s level=%d cost=%" PRId64 " treasury=%" PRId64,
             ident, building->level, cost, engine->registry->state.treasury);
    return ST_OK;
}

StatusCode ops_demolish(OperationEngine *engine, const ParsedRequest *request,
                        char *output, size_t capacity) {
    StatusCode status = require_active(engine);
    if (status != ST_OK) return status;
    char ident[CITY_MAX_ID];
    status = lex_parse_ident(request, "id", true, ident, sizeof(ident));
    if (status != ST_OK) return status;
    Building *building = reg_get_mut(engine->registry, ident);
    if (building == NULL) return ST_NOT_FOUND;
    int64_t refund = dom_profile(building->kind)->cost * building->level / 4;
    CityState snapshot;
    reg_snapshot(engine->registry, &snapshot);
    jrn_record(engine->journal, &snapshot, "DEMOLISH");
    reg_remove(engine->registry, ident);
    engine->registry->state.treasury += refund;
    snprintf(output, capacity,
             "OK DEMOLISH id=%s refund=%" PRId64 " treasury=%" PRId64
             " buildings=%d",
             ident, refund, engine->registry->state.treasury,
             reg_count(engine->registry));
    return ST_OK;
}

StatusCode ops_step(OperationEngine *engine, const ParsedRequest *request,
                    char *output, size_t capacity) {
    StatusCode status = require_active(engine);
    if (status != ST_OK) return status;
    int64_t requested = 0;
    status = lex_parse_int(request, "n", 1, 1, 20, &requested);
    if (status != ST_OK) return status;
    int ticks = (int)requested;
    CityState snapshot;
    reg_snapshot(engine->registry, &snapshot);
    jrn_record(engine->journal, &snapshot, "STEP");
    int64_t revenue = 0;
    int64_t upkeep = 0;
    for (int index = 0; index < ticks; ++index) {
        Totals totals = reg_totals(engine->registry);
        revenue = totals.tax;
        upkeep = totals.upkeep;
        CityState *state = &engine->registry->state;
        state->treasury += revenue - upkeep;
        state->population = dom_move_population(
            state->population,
            dom_target_population(totals.capacity, totals.jobs));
        state->happiness = dom_move_happiness(
            state->happiness,
            dom_happiness_target(state->population, totals.capacity, totals.jobs));
        state->tick += 1;
    }
    CityState *state = &engine->registry->state;
    snprintf(output, capacity,
             "OK STEP ticks=%d tick=%" PRId64 " treasury=%" PRId64
             " population=%" PRId64 " happiness=%" PRId64
             " revenue=%" PRId64 " upkeep=%" PRId64,
             ticks, state->tick, state->treasury, state->population,
             state->happiness, revenue, upkeep);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const ParsedRequest *request,
                        char *output, size_t capacity) {
    StatusCode status = require_active(engine);
    if (status != ST_OK) return status;
    int64_t requested = 0;
    status = lex_parse_int(request, "n", 1, 1, 10, &requested);
    if (status != ST_OK) return status;
    int amount = (int)requested;
    if (!jrn_can_rollback(engine->journal, amount)) return ST_EMPTY;
    for (int index = 0; index < amount; ++index) {
        CityState snapshot;
        if (!jrn_pop(engine->journal, &snapshot)) return ST_EMPTY;
        reg_restore(engine->registry, &snapshot);
    }
    CityState *state = &engine->registry->state;
    snprintf(output, capacity,
             "OK ROLLBACK steps=%d tick=%" PRId64 " treasury=%" PRId64
             " buildings=%d",
             amount, state->tick, state->treasury, reg_count(engine->registry));
    return ST_OK;
}
