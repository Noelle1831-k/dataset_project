#include "common.h"

static const char *const INIT_KEYS[] = {"id", "fuel", "hull", "credits", "at"};
static const char *const MOVE_KEYS[] = {"id", "to"};
static const char *const SCAN_KEYS[] = {"id", "mode"};
static const char *const UPGRADE_KEYS[] = {"id", "module"};
static const char *const ROLLBACK_KEYS[] = {"n"};

static StatusCode capture(Engine *engine) {
    size_t count = 0;
    Mission *rows = reg_snapshot(engine->reg, &count);
    if (rows == NULL && count > 0) return ST_STATE;
    if (!jrn_record(engine->jrn, rows, count)) {
        free(rows);
        return ST_STATE;
    }
    return ST_OK;
}

static Mission *required(Engine *engine, const char *mid) {
    return reg_find(engine->reg, mid);
}

static void reserve_alerts(Output *output, Mission *mission) {
    if (mission->fuel <= 20) {
        ++mission->alerts;
        out_add(output, "ALERT LOW_FUEL id=%s fuel=%" PRId64, mission->mid, mission->fuel);
    }
    if (mission->hull <= 20) {
        ++mission->alerts;
        out_add(output, "ALERT LOW_HULL id=%s hull=%" PRId64, mission->mid, mission->hull);
    }
}

StatusCode ops_init(Engine *engine, const Parsed *parsed, Output *output) {
    StatusCode status = lex_allow_only(parsed, INIT_KEYS, 5);
    char mid[9];
    const char *at = NULL;
    i64 fuel = 0, hull = 0, credits = 0;
    if (status == ST_OK) status = lex_mission_id(parsed, mid);
    if (status == ST_OK) status = lex_int(parsed, "fuel", 0, 400, 0, false, &fuel);
    if (status == ST_OK) status = lex_int(parsed, "hull", 1, 100, 0, false, &hull);
    if (status == ST_OK) status = lex_int(parsed, "credits", 0, 5000, 0, false, &credits);
    if (status == ST_OK) status = lex_enum(parsed, "at", BODY_NAMES, BODY_COUNT, 10, &at);
    if (status != ST_OK) return status;
    if (reg_find(engine->reg, mid) != NULL) return ST_DUP;
    status = capture(engine);
    if (status != ST_OK) return status;
    Mission mission;
    dom_init_mission(&mission, mid, at, fuel, hull, credits);
    if (!reg_add(engine->reg, &mission)) return ST_STATE;
    out_add(output, "OK INIT id=%s at=%s fuel=%" PRId64 "/%" PRId64,
            mid, at, mission.fuel, mission.fuel_max);
    return ST_OK;
}

StatusCode ops_move(Engine *engine, const Parsed *parsed, Output *output) {
    StatusCode status = lex_allow_only(parsed, MOVE_KEYS, 2);
    char mid[9];
    const char *target = NULL;
    if (status == ST_OK) status = lex_mission_id(parsed, mid);
    if (status == ST_OK) status = lex_enum(parsed, "to", BODY_NAMES, BODY_COUNT, 10, &target);
    if (status != ST_OK) return status;
    Mission *mission = required(engine, mid);
    if (mission == NULL) return ST_NOT_FOUND;
    const i64 cost = dom_route_cost(mission->at, target);
    if (cost > mission->fuel) return ST_FUEL;
    char origin[12];
    strcpy(origin, mission->at);
    status = capture(engine);
    if (status != ST_OK) return status;
    strcpy(mission->at, target);
    mission->fuel -= cost;
    out_add(output, "OK MOVE id=%s from=%s to=%s cost=%" PRId64 " fuel=%" PRId64 "/%" PRId64,
            mid, origin, target, cost, mission->fuel, mission->fuel_max);
    reserve_alerts(output, mission);
    return ST_OK;
}

StatusCode ops_scan(Engine *engine, const Parsed *parsed, Output *output) {
    StatusCode status = lex_allow_only(parsed, SCAN_KEYS, 2);
    char mid[9];
    const char *mode = NULL;
    if (status == ST_OK) status = lex_mission_id(parsed, mid);
    if (status == ST_OK) status = lex_enum(parsed, "mode", MODE_NAMES, MODE_COUNT, 6, &mode);
    if (status != ST_OK) return status;
    Mission *mission = required(engine, mid);
    if (mission == NULL) return ST_NOT_FOUND;
    if (strcmp(mode, "DEEP") == 0 && mission->hull < 10) return ST_HULL;
    status = capture(engine);
    if (status != ST_OK) return status;
    const i64 gain = dom_scan_gain(mission->at, mode, mission->lab);
    mission->science += gain;
    ++mission->scans;
    const i64 damage = strcmp(mode, "DEEP") == 0 ? dom_deep_damage(mission->at) : 0;
    if (damage > 0) {
        mission->hull = mission->hull > damage ? mission->hull - damage : 1;
    }
    out_add(output, "OK SCAN id=%s body=%s mode=%s gain=%" PRId64 " science=%" PRId64,
            mid, mission->at, mode, gain, mission->science);
    if (damage > 0) {
        out_add(output, "ALERT HULL_DAMAGE id=%s damage=%" PRId64 " hull=%" PRId64 "/%" PRId64,
                mid, damage, mission->hull, mission->hull_max);
    }
    reserve_alerts(output, mission);
    return ST_OK;
}

StatusCode ops_upgrade(Engine *engine, const Parsed *parsed, Output *output) {
    StatusCode status = lex_allow_only(parsed, UPGRADE_KEYS, 2);
    char mid[9];
    const char *module = NULL;
    if (status == ST_OK) status = lex_mission_id(parsed, mid);
    if (status == ST_OK) status = lex_enum(parsed, "module", UPGRADE_NAMES, UPGRADE_COUNT, 5, &module);
    if (status != ST_OK) return status;
    Mission *mission = required(engine, mid);
    if (mission == NULL) return ST_NOT_FOUND;
    size_t slot = 0;
    while (slot < UPGRADE_COUNT && strcmp(UPGRADE_NAMES[slot], module) != 0) ++slot;
    const i64 cost = UPGRADE_COSTS[slot];
    if (mission->credits < cost) return ST_CREDITS;
    status = capture(engine);
    if (status != ST_OK) return status;
    mission->credits -= cost;
    i64 level = mission->lab;
    if (strcmp(module, "FUEL") == 0) {
        mission->fuel_max += 30;
        mission->fuel += 30;
        level = mission->fuel_max;
    } else if (strcmp(module, "HULL") == 0) {
        i64 gain = 150 - mission->hull_max;
        if (gain > 25) gain = 25;
        mission->hull_max += gain;
        mission->hull += gain;
        level = mission->hull_max;
    } else {
        ++mission->lab;
        level = mission->lab;
    }
    out_add(output, "OK UPGRADE id=%s module=%s level=%" PRId64 " credits=%" PRId64,
            mid, module, level, mission->credits);
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Parsed *parsed, Output *output) {
    StatusCode status = lex_allow_only(parsed, ROLLBACK_KEYS, 1);
    i64 step_value = 0;
    if (status == ST_OK) status = lex_int(parsed, "n", 1, 100, 0, false, &step_value);
    if (status != ST_OK) return status;
    const size_t steps = (size_t)step_value;
    if (!jrn_can_rollback(engine->jrn, steps)) return ST_ROLLBACK;
    if (!jrn_rollback(engine->jrn, engine->reg, steps)) return ST_STATE;
    out_add(output, "OK ROLLBACK n=%zu depth=%zu missions=%zu",
            steps, jrn_depth(engine->jrn), reg_count(engine->reg));
    return ST_OK;
}
