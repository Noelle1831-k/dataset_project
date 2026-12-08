/* Stateful commands, validation policy, and deterministic combat. */
#include "common.h"

static void ops_fail(Result *out, const char *code) {
    res_error(out, code);
}

static void ops_record(OpsEngine *engine) {
    jrn_record(engine->journal, engine->world, engine->registry);
}

void ops_engine_init(OpsEngine *engine, World *world, Registry *reg, Journal *journal) {
    engine->world = world;
    engine->registry = reg;
    engine->journal = journal;
}

void ops_init(OpsEngine *engine, const Parsed *parsed, Result *out) {
    const char *required[] = {"supply", "capacity"};
    long long supply = 0;
    long long capacity = 0;
    if (lex_require_keys(parsed, required, 2, NULL, 0) != NULL) {
        ops_fail(out, "SYNTAX");
        return;
    }
    if (!lex_parse_int(lex_get(parsed, "supply"), 0, 1000000, &supply) ||
        !lex_parse_int(lex_get(parsed, "capacity"), 1, 1000, &capacity)) {
        ops_fail(out, "BAD_ARG");
        return;
    }
    engine->world->initialized = 1;
    engine->world->supply = supply;
    engine->world->capacity = capacity;
    engine->world->tick = 0;
    reg_clear(engine->registry);
    jrn_clear(engine->journal);
    snprintf(out->text, sizeof out->text,
             "OK INIT supply=%lld capacity=%lld units=0 tick=0", supply, capacity);
    out->ok = 1;
}

void ops_deploy(OpsEngine *engine, const Parsed *parsed, Result *out) {
    const char *required[] = {"id", "type", "power", "upkeep", "sector"};
    char kind[16];
    long long power = 0;
    long long upkeep = 0;
    long long left = 0;
    if (!engine->world->initialized) {
        ops_fail(out, "NO_INIT");
        return;
    }
    if (lex_require_keys(parsed, required, 5, NULL, 0) != NULL) {
        ops_fail(out, "SYNTAX");
        return;
    }
    lex_lower(lex_get(parsed, "type"), kind, sizeof kind);
    if (!lex_valid_id(lex_get(parsed, "id")) ||
        !lex_valid_sector(lex_get(parsed, "sector"))) {
        ops_fail(out, "BAD_ARG");
        return;
    }
    if (!dom_type_valid(kind)) {
        ops_fail(out, "UNKNOWN_TYPE");
        return;
    }
    if (!lex_parse_int(lex_get(parsed, "power"), 1, 9999, &power) ||
        !lex_parse_int(lex_get(parsed, "upkeep"), 0, 9999, &upkeep)) {
        ops_fail(out, "BAD_ARG");
        return;
    }
    if (reg_get(engine->registry, lex_get(parsed, "id")) != NULL) {
        ops_fail(out, "DUPLICATE");
        return;
    }
    if (reg_count(engine->registry) + 1 > engine->world->capacity) {
        ops_fail(out, "CAPACITY");
        return;
    }
    if (reg_total_upkeep(engine->registry) + upkeep > engine->world->supply) {
        ops_fail(out, "SUPPLY");
        return;
    }
    ops_record(engine);
    Unit unit = dom_build_unit(lex_get(parsed, "id"), kind, power, upkeep,
                               lex_get(parsed, "sector"));
    reg_add(engine->registry, &unit);
    engine->world->tick += 1;
    left = engine->world->supply - reg_total_upkeep(engine->registry);
    snprintf(out->text, sizeof out->text,
             "OK DEPLOY id=%s type=%s power=%lld upkeep=%lld sector=%s "
             "supply_left=%lld tick=%lld",
             unit.uid, unit.kind, unit.power, unit.upkeep, unit.sector, left,
             engine->world->tick);
    out->ok = 1;
}

void ops_order(OpsEngine *engine, const Parsed *parsed, Result *out) {
    const char *required[] = {"id", "action"};
    const char *optional[] = {"sector", "target"};
    const char *actions[] = {"march", "fortify", "rally", "disband", "assault"};
    char action[16];
    Unit *unit;
    if (!engine->world->initialized) {
        ops_fail(out, "NO_INIT");
        return;
    }
    if (lex_require_keys(parsed, required, 2, optional, 2) != NULL) {
        ops_fail(out, "SYNTAX");
        return;
    }
    lex_lower(lex_get(parsed, "action"), action, sizeof action);
    if (!lex_valid_id(lex_get(parsed, "id"))) {
        ops_fail(out, "BAD_ARG");
        return;
    }
    int known = 0;
    for (int index = 0; index < 5; index += 1) {
        if (strcmp(action, actions[index]) == 0) {
            known = 1;
        }
    }
    if (!known) {
        ops_fail(out, "BAD_ARG");
        return;
    }
    unit = reg_get(engine->registry, lex_get(parsed, "id"));
    if (unit == NULL) {
        ops_fail(out, "NOT_FOUND");
        return;
    }
    if (strcmp(action, "march") == 0) {
        if (!lex_has(parsed, "sector") || lex_has(parsed, "target")) {
            ops_fail(out, "SYNTAX");
            return;
        }
        if (!lex_valid_sector(lex_get(parsed, "sector"))) {
            ops_fail(out, "BAD_ARG");
            return;
        }
        ops_record(engine);
        snprintf(unit->sector, sizeof unit->sector, "%s", lex_get(parsed, "sector"));
        unit->status = POST_MARCHING;
        engine->world->tick += 1;
        snprintf(out->text, sizeof out->text,
                 "OK ORDER id=%s action=march sector=%s status=%s tick=%lld",
                 unit->uid, unit->sector, POST_MARCHING_NAME, engine->world->tick);
        out->ok = 1;
        return;
    }
    if (strcmp(action, "fortify") == 0) {
        if (lex_has(parsed, "sector") || lex_has(parsed, "target")) {
            ops_fail(out, "SYNTAX");
            return;
        }
        ops_record(engine);
        unit->status = POST_FORTIFIED;
        engine->world->tick += 1;
        snprintf(out->text, sizeof out->text,
                 "OK ORDER id=%s action=fortify status=%s tick=%lld",
                 unit->uid, POST_FORTIFIED_NAME, engine->world->tick);
        out->ok = 1;
        return;
    }
    if (strcmp(action, "rally") == 0) {
        long long left;
        if (lex_has(parsed, "sector") || lex_has(parsed, "target")) {
            ops_fail(out, "SYNTAX");
            return;
        }
        if (reg_total_upkeep(engine->registry) + 2 > engine->world->supply) {
            ops_fail(out, "SUPPLY");
            return;
        }
        ops_record(engine);
        unit->power += 10;
        unit->upkeep += 2;
        unit->status = POST_GARRISON;
        engine->world->tick += 1;
        left = engine->world->supply - reg_total_upkeep(engine->registry);
        snprintf(out->text, sizeof out->text,
                 "OK ORDER id=%s action=rally power=%lld upkeep=%lld "
                 "supply_left=%lld tick=%lld",
                 unit->uid, unit->power, unit->upkeep, left, engine->world->tick);
        out->ok = 1;
        return;
    }
    if (strcmp(action, "disband") == 0) {
        if (lex_has(parsed, "sector") || lex_has(parsed, "target")) {
            ops_fail(out, "SYNTAX");
            return;
        }
        ops_record(engine);
        reg_remove(engine->registry, unit->uid);
        engine->world->tick += 1;
        snprintf(out->text, sizeof out->text,
                 "OK ORDER id=%s action=disband removed=1 units=%d tick=%lld",
                 lex_get(parsed, "id"), reg_count(engine->registry),
                 engine->world->tick);
        out->ok = 1;
        return;
    }
    if (!lex_has(parsed, "target") || lex_has(parsed, "sector")) {
        ops_fail(out, "SYNTAX");
        return;
    }
    if (!lex_valid_id(lex_get(parsed, "target")) ||
        strcmp(lex_get(parsed, "target"), lex_get(parsed, "id")) == 0) {
        ops_fail(out, "BAD_ARG");
        return;
    }
    Unit *target = reg_get(engine->registry, lex_get(parsed, "target"));
    if (target == NULL) {
        ops_fail(out, "NOT_FOUND");
        return;
    }
    ops_record(engine);
    Unit attacker = *unit;
    Unit defender = *target;
    int attacker_wins = dom_battle_score(&attacker, 1) >= dom_battle_score(&defender, 0);
    Unit winner = attacker_wins ? attacker : defender;
    Unit loser = attacker_wins ? defender : attacker;
    char captured[25];
    snprintf(captured, sizeof captured, "%s", defender.sector);
    reg_remove(engine->registry, loser.uid);
    dom_after_battle(&winner, &loser);
    if (attacker_wins) {
        snprintf(winner.sector, sizeof winner.sector, "%s", captured);
    }
    Unit *restored = reg_get(engine->registry, winner.uid);
    if (restored != NULL) {
        *restored = winner;
    }
    engine->world->tick += 1;
    snprintf(out->text, sizeof out->text,
             "OK ORDER id=%s action=assault winner=%s loser=%s power=%lld "
             "sector=%s tick=%lld",
             lex_get(parsed, "id"), winner.uid, loser.uid, winner.power,
             winner.sector, engine->world->tick);
    out->ok = 1;
}
