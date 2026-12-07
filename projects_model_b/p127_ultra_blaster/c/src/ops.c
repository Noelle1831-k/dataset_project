#include "common.h"

static StatusCode bad_arg(char *out, size_t cap, const char *key) {
    snprintf(out, cap, "ERR ARG %s", key);
    return ST_BAD_ARG;
}

static StatusCode fixed(char *out, size_t cap, const char *message) {
    snprintf(out, cap, "%s", message);
    return ST_STATE;
}

static int missing_extra(const LexLine *line, const char *const *allowed, int count,
                         char *out, size_t cap) {
    const char *key = lex_extra_key(line, allowed, count);
    if (key != NULL) {
        bad_arg(out, cap, key);
        return 1;
    }
    return 0;
}

void ops_init_engine(Engine *engine) {
    memset(engine, 0, sizeof(*engine));
    engine->active = false;
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_init(Engine *engine, const LexLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"callsign", "weapon", "hull", "shield",
                                          "energy", "credits"};
    static const char *const weapons[] = {"mk1", "mk2", "mk3"};
    char callsign[16];
    char weapon[8];
    int64_t hull;
    int64_t shield;
    int64_t energy;
    int64_t credits;
    if (missing_extra(line, allowed, 6, out, cap)) {
        return ST_BAD_ARG;
    }
    if (lex_string_arg(line, "callsign", "ACE", callsign, sizeof(callsign)) != 0
        || !dom_valid_id(callsign)) {
        return bad_arg(out, cap, "callsign");
    }
    if (lex_choice_arg(line, "weapon", "mk1", weapons, 3, weapon) != 0) {
        return bad_arg(out, cap, "weapon");
    }
    if (lex_int_arg(line, "hull", 100, 1, 200, &hull) != 0) {
        return bad_arg(out, cap, "hull");
    }
    if (lex_int_arg(line, "shield", 100, 0, 300, &shield) != 0) {
        return bad_arg(out, cap, "shield");
    }
    if (lex_int_arg(line, "energy", 100, 0, 300, &energy) != 0) {
        return bad_arg(out, cap, "energy");
    }
    if (lex_int_arg(line, "credits", 100, 0, 1000, &credits) != 0) {
        return bad_arg(out, cap, "credits");
    }
    engine->world = dom_build_world(callsign, weapon, hull, shield, energy, credits);
    reg_init(&engine->registry);
    jrn_clear(&engine->journal);
    engine->active = true;
    snprintf(out, cap,
             "OK INIT callsign=%s weapon=%s hull=%" PRId64 " shield=%" PRId64
             " energy=%" PRId64 " credits=%" PRId64 " total=0",
             callsign, weapon, hull, shield, energy, credits);
    return ST_OK;
}

StatusCode ops_deploy(Engine *engine, const LexLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"id", "hull", "threat", "bounty"};
    char id[16];
    int64_t hull;
    int64_t threat;
    int64_t bounty;
    if (!engine->active) {
        return fixed(out, cap, "ERR STATE");
    }
    if (missing_extra(line, allowed, 4, out, cap)) {
        return ST_BAD_ARG;
    }
    if (lex_string_arg(line, "id", "E1", id, sizeof(id)) != 0 || !dom_valid_id(id)) {
        return bad_arg(out, cap, "id");
    }
    if (lex_int_arg(line, "hull", 40, 1, 1000, &hull) != 0) {
        return bad_arg(out, cap, "hull");
    }
    if (lex_int_arg(line, "threat", 1, 0, 5, &threat) != 0) {
        return bad_arg(out, cap, "threat");
    }
    if (lex_int_arg(line, "bounty", 10, 0, 500, &bounty) != 0) {
        return bad_arg(out, cap, "bounty");
    }
    if (reg_contains(&engine->registry, id)) {
        return fixed(out, cap, "ERR EXISTS");
    }
    if (!jrn_record(&engine->journal, &engine->world, &engine->registry)) {
        return fixed(out, cap, "ERR STATE");
    }
    DomEnemy enemy = dom_build_enemy(id, hull, threat, bounty);
    reg_add(&engine->registry, &enemy);
    snprintf(out, cap,
             "OK DEPLOY id=%s hull=%" PRId64 " threat=%" PRId64 " bounty=%" PRId64
             " total=%" PRId64,
             id, hull, threat, bounty, reg_size(&engine->registry));
    return ST_OK;
}

StatusCode ops_fire(Engine *engine, const LexLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"target", "power"};
    char target[16];
    int64_t power;
    int64_t cost;
    int64_t damage;
    int64_t before;
    int64_t destroyed;
    DomEnemy *enemy;
    if (!engine->active || engine->world.gameover) {
        return fixed(out, cap, "ERR STATE");
    }
    if (missing_extra(line, allowed, 2, out, cap)) {
        return ST_BAD_ARG;
    }
    if (lex_string_arg(line, "target", "", target, sizeof(target)) != 0
        || !dom_valid_id(target)) {
        return bad_arg(out, cap, "target");
    }
    if (lex_int_arg(line, "power", 1, 1, 9, &power) != 0) {
        return bad_arg(out, cap, "power");
    }
    enemy = reg_get(&engine->registry, target);
    if (enemy == NULL) {
        return fixed(out, cap, "ERR NOTFOUND");
    }
    if (enemy->hull <= 0) {
        return fixed(out, cap, "ERR TARGET");
    }
    cost = power * 4;
    if (engine->world.energy < cost) {
        return fixed(out, cap, "ERR ENERGY");
    }
    damage = power * dom_weapon_factor(engine->world.weapon);
    if (!jrn_record(&engine->journal, &engine->world, &engine->registry)) {
        return fixed(out, cap, "ERR STATE");
    }
    before = enemy->hull;
    enemy->hull = before - damage;
    if (enemy->hull < 0) {
        enemy->hull = 0;
    }
    destroyed = before > 0 && enemy->hull == 0 ? 1 : 0;
    if (destroyed == 1) {
        engine->world.score += enemy->bounty + enemy->threat * 5;
        engine->world.credits += enemy->bounty;
    }
    engine->world.energy -= cost;
    snprintf(out, cap,
             "OK FIRE id=%s damage=%" PRId64 " hull=%" PRId64 " destroyed=%" PRId64
             " score=%" PRId64 " energy=%" PRId64 " credits=%" PRId64,
             target, damage, enemy->hull, destroyed, engine->world.score,
             engine->world.energy, engine->world.credits);
    return ST_OK;
}

StatusCode ops_boost(Engine *engine, const LexLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"kind", "amount"};
    static const char *const kinds[] = {"shield", "energy", "hull"};
    char kind[8];
    int64_t amount;
    int64_t cost;
    int64_t cap_value;
    int64_t current;
    if (!engine->active || engine->world.gameover) {
        return fixed(out, cap, "ERR STATE");
    }
    if (missing_extra(line, allowed, 2, out, cap)) {
        return ST_BAD_ARG;
    }
    if (lex_choice_arg(line, "kind", "shield", kinds, 3, kind) != 0) {
        return bad_arg(out, cap, "kind");
    }
    if (lex_int_arg(line, "amount", 10, 1, 100, &amount) != 0) {
        return bad_arg(out, cap, "amount");
    }
    cost = strcmp(kind, "hull") == 0 ? amount * 2 : amount;
    cap_value = strcmp(kind, "hull") == 0 ? 200 : 300;
    current = strcmp(kind, "hull") == 0 ? engine->world.hull
        : (strcmp(kind, "shield") == 0 ? engine->world.shield : engine->world.energy);
    if (current + amount > cap_value) {
        return fixed(out, cap, "ERR CAP");
    }
    if (engine->world.credits < cost) {
        return fixed(out, cap, "ERR CREDITS");
    }
    if (!jrn_record(&engine->journal, &engine->world, &engine->registry)) {
        return fixed(out, cap, "ERR STATE");
    }
    if (strcmp(kind, "hull") == 0) {
        engine->world.hull += amount;
    } else if (strcmp(kind, "shield") == 0) {
        engine->world.shield += amount;
    } else {
        engine->world.energy += amount;
    }
    engine->world.credits -= cost;
    snprintf(out, cap,
             "OK BOOST kind=%s hull=%" PRId64 " shield=%" PRId64
             " energy=%" PRId64 " credits=%" PRId64,
             kind, engine->world.hull, engine->world.shield,
             engine->world.energy, engine->world.credits);
    return ST_OK;
}

StatusCode ops_step(Engine *engine, const LexLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"ticks"};
    DomEnemy enemies[REG_MAX];
    int enemy_count;
    int index;
    int64_t ticks;
    int64_t turn;
    int64_t raw;
    int64_t total_damage = 0;
    if (!engine->active || engine->world.gameover) {
        return fixed(out, cap, "ERR STATE");
    }
    if (missing_extra(line, allowed, 1, out, cap)) {
        return ST_BAD_ARG;
    }
    if (lex_int_arg(line, "ticks", 1, 1, 20, &ticks) != 0) {
        return bad_arg(out, cap, "ticks");
    }
    if (!jrn_record(&engine->journal, &engine->world, &engine->registry)) {
        return fixed(out, cap, "ERR STATE");
    }
    enemy_count = reg_ordered(&engine->registry, enemies);
    for (turn = 0; turn < ticks; turn += 1) {
        engine->world.tick += 1;
        engine->world.energy += 2;
        if (engine->world.energy > 300) {
            engine->world.energy = 300;
        }
        for (index = 0; index < enemy_count; index += 1) {
            if (enemies[index].hull <= 0) {
                continue;
            }
            raw = enemies[index].threat * 2;
            total_damage += raw;
            dom_absorb(engine->world.shield, engine->world.hull, raw,
                       &engine->world.shield, &engine->world.hull);
        }
        if (engine->world.hull <= 0) {
            engine->world.gameover = true;
        }
    }
    snprintf(out, cap,
             "OK STEP ticks=%" PRId64 " tick=%" PRId64 " damage=%" PRId64
             " hull=%" PRId64 " shield=%" PRId64 " energy=%" PRId64
             " credits=%" PRId64 " gameover=%d",
             ticks, engine->world.tick, total_damage, engine->world.hull,
             engine->world.shield, engine->world.energy, engine->world.credits,
             engine->world.gameover ? 1 : 0);
    return ST_OK;
}

StatusCode ops_undo(Engine *engine, const LexLine *line, char *out, size_t cap) {
    static const char *const allowed[] = {"count"};
    World restored;
    DomEnemy *restored_enemies = NULL;
    int restored_count = 0;
    int64_t count;
    if (!engine->active) {
        return fixed(out, cap, "ERR STATE");
    }
    if (missing_extra(line, allowed, 1, out, cap)) {
        return ST_BAD_ARG;
    }
    if (lex_int_arg(line, "count", 1, 1, 10, &count) != 0) {
        return bad_arg(out, cap, "count");
    }
    if (!jrn_rollback(&engine->journal, count, &restored,
                      &restored_enemies, &restored_count)) {
        return fixed(out, cap, "ERR UNDO");
    }
    engine->world = restored;
    reg_restore(&engine->registry, restored_enemies, restored_count);
    free(restored_enemies);
    snprintf(out, cap,
             "OK UNDO count=%" PRId64 " tick=%" PRId64 " total=%" PRId64
             " score=%" PRId64,
             count, engine->world.tick, reg_size(&engine->registry),
             engine->world.score);
    return ST_OK;
}
