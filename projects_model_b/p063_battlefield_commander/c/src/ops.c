#include "common.h"

static OpData ok_data(void) {
    OpData data;
    memset(&data, 0, sizeof(data));
    data.status = ST_OK;
    return data;
}

static OpData error_data(StatusCode status) {
    OpData data;
    memset(&data, 0, sizeof(data));
    data.status = status;
    return data;
}

static void ops_record(OperationEngine *engine, const char *kind) {
    jrn_record(engine->journal, kind, engine->state, engine->registry);
}

void ops_init(OperationEngine *engine, GameState *state, Registry *registry, JournalLog *journal) {
    engine->state = state;
    engine->registry = registry;
    engine->journal = journal;
}

OpData ops_initialize(OperationEngine *engine, const char *terrain, int64_t supplies, int64_t morale) {
    dom_reset_state(engine->state, terrain, supplies, morale);
    reg_clear(engine->registry);
    jrn_clear(engine->journal);
    return ok_data();
}

OpData ops_register(OperationEngine *engine, const char *id, const char *unit,
                    int64_t strength, int sector, const char *stance) {
    OpData data;
    Squad squad;
    if (reg_find(engine->registry, id) != NULL) return error_data(ST_DUPLICATE);
    ops_record(engine, "REGISTER");
    memset(&squad, 0, sizeof(squad));
    strncpy(squad.id, id, ID_MAX - 1);
    strncpy(squad.unit, unit, BF_NAME_MAX - 1);
    strncpy(squad.stance, stance, BF_NAME_MAX - 1);
    squad.strength = strength;
    squad.sector = sector;
    reg_add(engine->registry, &squad);
    data = ok_data();
    strncpy(data.id, id, ID_MAX - 1);
    strncpy(data.unit, unit, BF_NAME_MAX - 1);
    strncpy(data.stance, stance, BF_NAME_MAX - 1);
    data.strength = strength;
    data.sector = sector;
    data.total = (int64_t)reg_total(engine->registry);
    return data;
}

OpData ops_update(OperationEngine *engine, const char *id, bool has_strength, int64_t strength,
                  bool has_sector, int sector, bool has_stance, const char *stance) {
    OpData data;
    Squad *squad = reg_find(engine->registry, id);
    if (squad == NULL) return error_data(ST_NOT_FOUND);
    ops_record(engine, "UPDATE");
    if (has_strength) squad->strength = strength;
    if (has_sector) squad->sector = sector;
    if (has_stance) {
        strncpy(squad->stance, stance, BF_NAME_MAX - 1);
        squad->stance[BF_NAME_MAX - 1] = '\0';
    }
    data = ok_data();
    strncpy(data.id, squad->id, ID_MAX - 1);
    strncpy(data.stance, squad->stance, BF_NAME_MAX - 1);
    data.strength = squad->strength;
    data.sector = squad->sector;
    data.total = (int64_t)reg_total(engine->registry);
    return data;
}

OpData ops_engage(OperationEngine *engine, int sector, int64_t enemy) {
    OpData data;
    SquadList engaged = reg_collect_sector(engine->registry, sector);
    int64_t stance_sum = 0;
    int64_t force;
    int64_t power;
    int64_t rate;
    int64_t casualties = 0;
    int64_t routed = 0;
    int64_t cost;
    size_t idx;
    const char *result;
    if (engaged.len == 0) {
        squad_list_free(&engaged);
        return error_data(ST_EMPTY);
    }
    cost = (int64_t)engaged.len * 5 + enemy / 100;
    if (cost > engine->state->supplies) {
        squad_list_free(&engaged);
        return error_data(ST_SUPPLIES);
    }
    ops_record(engine, "ENGAGE");
    for (idx = 0; idx < engaged.len; idx++) {
        stance_sum += engaged.items[idx].strength * dom_stance_factor(engaged.items[idx].stance);
    }
    force = stance_sum * dom_terrain_factor(engine->state->terrain) / 100000000;
    force += engine->state->morale * 3 + engine->state->supplies / 20;
    power = enemy * 10;
    if (force > power) {
        result = "victory";
        int64_t denominator = force > 1 ? force : 1;
        rate = 1500 + power * 4000 / denominator;
    } else if (force < power) {
        result = "defeat";
        rate = 5000 + force * 3000 / power;
    } else {
        result = "draw";
        rate = 2500;
    }
    for (idx = 0; idx < engaged.len; idx++) {
        Squad *squad = reg_find(engine->registry, engaged.items[idx].id);
        int64_t loss;
        if (squad == NULL) continue;
        loss = squad->strength * rate / 10000;
        if (squad->strength > 0 && loss == 0) loss = 1;
        if (loss > squad->strength) loss = squad->strength;
        squad->strength -= loss;
        casualties += loss;
        if (squad->strength == 0) routed++;
        squad->battles++;
        if (strcmp(result, "victory") == 0) squad->wins++;
        else if (strcmp(result, "defeat") == 0) squad->losses++;
    }
    engine->state->supplies -= cost;
    engine->state->battles++;
    if (strcmp(result, "victory") == 0) {
        engine->state->wins++;
        engine->state->morale = dom_clamp(engine->state->morale + 4, 0, 100);
    } else if (strcmp(result, "defeat") == 0) {
        engine->state->losses++;
        engine->state->morale = dom_clamp(engine->state->morale - 6, 0, 100);
    }
    data = ok_data();
    data.sector = sector;
    data.enemy = enemy;
    strncpy(data.result, result, BF_NAME_MAX - 1);
    data.force = force;
    data.enemy_power = power;
    data.casualties = casualties;
    data.routed = routed;
    data.supplies = engine->state->supplies;
    data.morale = engine->state->morale;
    data.battles = engine->state->battles;
    squad_list_free(&engaged);
    return data;
}

OpData ops_rollback(OperationEngine *engine, int steps) {
    OpData data;
    JournalEntry entry;
    if (!jrn_replay(engine->journal, steps, &entry)) return error_data(ST_RANGE);
    *engine->state = entry.state;
    reg_restore(engine->registry, &entry.squads);
    squad_list_free(&entry.squads);
    data = ok_data();
    data.steps = steps;
    data.depth = (int64_t)jrn_depth(engine->journal);
    data.total = (int64_t)reg_total(engine->registry);
    data.supplies = engine->state->supplies;
    data.morale = engine->state->morale;
    return data;
}
