#include "common.h"

StatusCode ops_init(Engine *engine, const char *first, const char *second, char *line, size_t size) {
    reg_clear(&engine->registry);
    jrn_clear(&engine->journal);
    engine->ready = true;
    snprintf(engine->team_a, sizeof(engine->team_a), "%s", first);
    snprintf(engine->team_b, sizeof(engine->team_b), "%s", second);
    engine->tick = 0;
    snprintf(line, size, "OK INIT a=%s b=%s tick=0", first, second);
    return ST_OK;
}

StatusCode ops_register(Engine *engine, const char *uid, char side, const char *role,
                        int64_t hp, int64_t atk, int64_t defense, int64_t spd, char *line, size_t size) {
    if (!engine->ready) return ST_STATE;
    Unit unit = dom_make_unit(uid, side, role, hp, atk, defense, spd);
    StatusCode status = reg_add(&engine->registry, &unit);
    if (status != ST_OK) return status;
    snprintf(line, size, "OK REGISTER id=%s side=%c role=%s hp=%" PRId64, uid, side, role, hp);
    return ST_OK;
}

StatusCode ops_act(Engine *engine, const char *actor_id, const char *target_id, const char *skill, char *line, size_t size) {
    if (!engine->ready) return ST_STATE;
    Unit *actor = reg_get(&engine->registry, actor_id);
    Unit *target = reg_get(&engine->registry, target_id);
    if (actor == NULL || target == NULL) return ST_NOT_FOUND;
    if (actor->hp <= 0) return ST_POLICY;
    int64_t damage = 0, healed = 0;
    if (strcmp(skill, "guard") == 0) {
        if (strcmp(actor_id, target_id) != 0) return ST_TARGET;
        actor->guard = 1;
    } else if (strcmp(skill, "heal") == 0) {
        if (target->hp <= 0 || target->side != actor->side) return ST_POLICY;
        int64_t amount = actor->atk * (100 + dom_role_bonus(actor)) / 100 * 140 / 100;
        if (amount < 1) amount = 1;
        healed = dom_heal(target, amount);
    } else {
        if (target->hp <= 0) return ST_TARGET;
        if (strcmp(skill, "heavy") == 0 && actor->energy < 40) return ST_POLICY;
        damage = dom_damage(target, dom_power(actor, skill));
    }
    if (strcmp(skill, "heavy") == 0) actor->energy = actor->energy > 40 ? actor->energy - 40 : 0;
    else {
        int64_t gain = strcmp(skill, "strike") == 0 ? 20 : (strcmp(skill, "guard") == 0 ? 30 : 25);
        actor->energy = actor->energy + gain < 100 ? actor->energy + gain : 100;
    }
    jrn_record(&engine->journal, engine->tick, &engine->registry);
    engine->tick += 1;
    snprintf(line, size, "OK ACT tick=%" PRId64 " actor=%s target=%s skill=%s damage=%" PRId64
             " heal=%" PRId64 " hp=%" PRId64 " status=%s winner=%s",
             engine->tick, actor_id, target_id, skill, damage, healed, target->hp, dom_label(target), ops_winner(engine));
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, char *line, size_t size) {
    if (jrn_empty(&engine->journal)) return ST_EMPTY;
    Snapshot frame;
    if (!jrn_undo(&engine->journal, &frame)) return ST_EMPTY;
    engine->tick = frame.tick;
    reg_restore(&engine->registry, &frame);
    snprintf(line, size, "OK UNDO tick=%" PRId64, engine->tick);
    return ST_OK;
}

const char *ops_winner(const Engine *engine) {
    int alive_a = reg_active(&engine->registry, 'A');
    int alive_b = reg_active(&engine->registry, 'B');
    if (alive_a > 0 && alive_b > 0) return "NONE";
    if (alive_a > 0) return "A";
    if (alive_b > 0) return "B";
    return "DRAW";
}

StatusCode ops_status(Engine *engine, Output *out) {
    char line[LINE_LEN];
    snprintf(line, sizeof(line), "STATE tick=%" PRId64 " units=%d activeA=%d activeB=%d winner=%s journal=%d",
             engine->tick, reg_count(&engine->registry), reg_active(&engine->registry, 'A'),
             reg_active(&engine->registry, 'B'), ops_winner(engine), jrn_depth(&engine->journal));
    out_add(out, line);
    return ST_OK;
}

StatusCode ops_units(Engine *engine, Output *out) {
    Unit rows[MAX_UNITS];
    int count = 0;
    char line[LINE_LEN];
    reg_all(&engine->registry, rows, &count);
    for (int i = 0; i < count; ++i) {
        Unit *unit = &rows[i];
        snprintf(line, sizeof(line), "UNIT id=%s side=%c role=%s hp=%" PRId64 "/%" PRId64
                 " energy=%" PRId64 " guard=%" PRId64 " status=%s", unit->uid, unit->side, unit->role,
                 unit->hp, unit->max_hp, unit->energy, unit->guard, dom_label(unit));
        out_add(out, line);
    }
    return ST_OK;
}
