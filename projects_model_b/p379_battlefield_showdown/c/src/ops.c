#include "common.h"

const char *status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_DUPLICATE: return "ERR DUPLICATE";
        case ST_INACTIVE: return "ERR INACTIVE";
        case ST_SELF_TARGET: return "ERR SELF_TARGET";
        case ST_SAME_TEAM: return "ERR SAME_TEAM";
        case ST_ROLLBACK: return "ERR ROLLBACK";
    }
    return "ERR ARG";
}

void ll_add(LineList *list, const char *line) {
    if (list->line_count >= LINE_MAX_COUNT) {
        return;
    }
    strncpy(list->lines[list->line_count], line, LINE_CAP - 1);
    list->lines[list->line_count][LINE_CAP - 1] = '\0';
    list->line_count += 1;
}

static void result_ok(OpResult *result, const char *line) {
    result->status = ST_OK;
    result->line_count = 1;
    strncpy(result->lines[0], line, LINE_CAP - 1);
    result->lines[0][LINE_CAP - 1] = '\0';
}

static void result_fail(OpResult *result, StatusCode status) {
    result->status = status;
    result->line_count = 0;
}

void ops_bind(OperationEngine *engine, Registry *registry,
              JournalLog *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

void ops_initialize(OperationEngine *engine, const char *callsign, Team team,
                    Weapon weapon, int64_t hp, int64_t armor,
                    OpResult *result) {
    if (reg_get(engine->registry, callsign) != NULL) {
        result_fail(result, ST_DUPLICATE);
        return;
    }
    Unit unit = dom_create_unit(callsign, team, weapon, hp, armor);
    jrn_capture(engine->journal, engine->registry, "INIT");
    reg_add(engine->registry, &unit);
    char line[LINE_CAP];
    snprintf(line, sizeof(line),
             "OK INIT unit=%s team=%s weapon=%s hp=%" PRId64
             " armor=%" PRId64 " tick=%" PRId64,
             unit.callsign, dom_team_name(unit.team),
             dom_weapon_name(unit.weapon), unit.hp, unit.armor,
             engine->registry->tick);
    result_ok(result, line);
}

void ops_engage(OperationEngine *engine, const char *attacker_id,
                const char *target_id, Tactic tactic, OpResult *result) {
    if (reg_size(engine->registry) == 0) {
        result_fail(result, ST_EMPTY);
        return;
    }
    Unit *attacker = reg_get(engine->registry, attacker_id);
    Unit *target = reg_get(engine->registry, target_id);
    if (attacker == NULL || target == NULL) {
        result_fail(result, ST_NOT_FOUND);
        return;
    }
    if (strcmp(attacker->callsign, target->callsign) == 0) {
        result_fail(result, ST_SELF_TARGET);
        return;
    }
    if (attacker->status != UNIT_ACTIVE || target->status != UNIT_ACTIVE) {
        result_fail(result, ST_INACTIVE);
        return;
    }
    if (attacker->team == target->team) {
        result_fail(result, ST_SAME_TEAM);
        return;
    }
    int64_t base = dom_weapon_base(attacker->weapon);
    int64_t modifier = dom_tactic_bps(tactic);
    int64_t armor_bps = 10000 - target->armor * 100;
    int64_t raw = base * modifier / 10000;
    raw = raw * armor_bps / 10000;
    int64_t damage = raw > 1 ? raw : 1;
    if (damage > target->hp) {
        damage = target->hp;
    }
    jrn_capture(engine->journal, engine->registry, "ENGAGE");
    target->hp -= damage;
    attacker->damage += damage;
    if (target->hp == 0) {
        target->status = UNIT_DOWN;
        attacker->kills += 1;
    }
    reg_bump_tick(engine->registry);
    char line[LINE_CAP];
    snprintf(line, sizeof(line),
             "HIT attacker=%s target=%s tactic=%s damage=%" PRId64
             " hp_left=%" PRId64 " status=%s tick=%" PRId64,
             attacker->callsign, target->callsign, dom_tactic_name(tactic),
             damage, target->hp, dom_status_name(target->status),
             engine->registry->tick);
    result_ok(result, line);
}

void ops_secure(OperationEngine *engine, const char *callsign,
                const char *zone_name, OpResult *result) {
    if (reg_size(engine->registry) == 0) {
        result_fail(result, ST_EMPTY);
        return;
    }
    Unit *unit = reg_get(engine->registry, callsign);
    if (unit == NULL) {
        result_fail(result, ST_NOT_FOUND);
        return;
    }
    if (unit->status != UNIT_ACTIVE) {
        result_fail(result, ST_INACTIVE);
        return;
    }
    Zone *zone = reg_zone(engine->registry, zone_name);
    if (zone == NULL) {
        result_fail(result, ST_BAD_ARG);
        return;
    }
    int64_t rate = dom_weapon_rate(unit->weapon);
    jrn_capture(engine->journal, engine->registry, "SECURE");
    int64_t direction = unit->team == TEAM_ALPHA ? rate : -rate;
    int64_t pressure = zone->pressure + direction;
    if (pressure > 100) {
        pressure = 100;
    }
    if (pressure < -100) {
        pressure = -100;
    }
    zone->pressure = pressure;
    strncpy(zone->holder, dom_zone_holder(pressure), sizeof(zone->holder) - 1);
    strncpy(unit->last_zone, zone_name, sizeof(unit->last_zone) - 1);
    reg_bump_tick(engine->registry);
    char line[LINE_CAP];
    snprintf(line, sizeof(line),
             "SECURE unit=%s zone=%s team=%s pressure=%" PRId64
             " holder=%s tick=%" PRId64,
             unit->callsign, zone_name, dom_team_name(unit->team),
             pressure, zone->holder, engine->registry->tick);
    result_ok(result, line);
}

void ops_rollback(OperationEngine *engine, int64_t steps, OpResult *result) {
    Snapshot snapshot;
    if (!jrn_replay(engine->journal, steps, &snapshot)) {
        result_fail(result, ST_ROLLBACK);
        return;
    }
    reg_restore(engine->registry, &snapshot);
    char line[LINE_CAP];
    snprintf(line, sizeof(line),
             "OK ROLLBACK steps=%" PRId64 " tick=%" PRId64
             " units=%d", steps, engine->registry->tick,
             engine->registry->count);
    result_ok(result, line);
}

void ops_status(const OperationEngine *engine, char *buffer, size_t capacity) {
    int zones_alpha = 0;
    int zones_beta = 0;
    for (int i = 0; i < 3; ++i) {
        if (strcmp(engine->registry->zones[i].holder, "ALPHA") == 0) {
            zones_alpha += 1;
        } else if (strcmp(engine->registry->zones[i].holder, "BETA") == 0) {
            zones_beta += 1;
        }
    }
    snprintf(buffer, capacity,
             "STATE tick=%" PRId64 " units=%d active=%d zones_alpha=%d"
             " zones_beta=%d history=%d",
             engine->registry->tick, engine->registry->count,
             reg_active_count(engine->registry), zones_alpha, zones_beta,
             jrn_count(engine->journal));
}
