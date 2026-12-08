#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

void ops_initialize(OperationEngine *engine, char **tokens, int count,
                    char *out, size_t cap) {
    int64_t base_hp = 0;
    int64_t max_ticks = 0;
    if (count != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (lex_parse_int(tokens[1], 1, 9999, &base_hp) != ST_OK ||
        lex_parse_int(tokens[2], 1, 500, &max_ticks) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    reg_init(engine->registry, base_hp, (int)max_ticks);
    jrn_reset(engine->journal);
    snprintf(out, cap, "OK INIT base_hp=%" PRId64 " max_ticks=%" PRId64,
             base_hp, max_ticks);
}

void ops_register(OperationEngine *engine, char **tokens, int count,
                  char *out, size_t cap) {
    char ident[MAX_ID];
    char rifle[MAX_RIFLE];
    int64_t lane = 0;
    int64_t skill = 0;
    Sniper sniper;
    if (!engine->registry->inited) {
        snprintf(out, cap, "ERR NOT_INIT");
        return;
    }
    if (count != 5) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!lex_parse_id(tokens[1], ident)) {
        snprintf(out, cap, "ERR BAD_ID");
        return;
    }
    if (lex_parse_int(tokens[2], 1, 5, &lane) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (!lex_parse_rifle(tokens[3], rifle)) {
        snprintf(out, cap, "ERR BAD_RIFLE");
        return;
    }
    if (lex_parse_int(tokens[4], 1, 100, &skill) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (reg_has_id(engine->registry, ident)) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    if (engine->registry->sniper_count >= MAX_SNIPERS) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    dom_build_sniper(&sniper, ident, (int)lane, rifle, (int)skill);
    jrn_record(engine->journal, engine->registry);
    reg_add_sniper(engine->registry, &sniper);
    snprintf(out, cap,
             "OK REGISTER id=%s lane=%d rifle=%s ammo=%d damage=%" PRId64,
             sniper.ident, sniper.lane, sniper.rifle, sniper.ammo,
             sniper.damage);
}

void ops_spawn(OperationEngine *engine, char **tokens, int count,
               char *out, size_t cap) {
    char ident[MAX_ID];
    int64_t lane = 0;
    int64_t hp = 0;
    int64_t speed = 0;
    int64_t reward = 0;
    Enemy enemy;
    if (!engine->registry->inited) {
        snprintf(out, cap, "ERR NOT_INIT");
        return;
    }
    if (count != 6) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!lex_parse_id(tokens[1], ident)) {
        snprintf(out, cap, "ERR BAD_ID");
        return;
    }
    if (lex_parse_int(tokens[2], 1, 5, &lane) != ST_OK ||
        lex_parse_int(tokens[3], 1, 300, &hp) != ST_OK ||
        lex_parse_int(tokens[4], 1, 30, &speed) != ST_OK ||
        lex_parse_int(tokens[5], 1, 500, &reward) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    if (reg_has_id(engine->registry, ident)) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    if (engine->registry->enemy_count >= MAX_ENEMIES) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    dom_build_enemy(&enemy, ident, (int)lane, (int)hp, (int)speed,
                    (int)reward);
    jrn_record(engine->journal, engine->registry);
    reg_add_enemy(engine->registry, &enemy);
    snprintf(out, cap,
             "OK SPAWN id=%s lane=%d hp=%d speed=%d reward=%d",
             enemy.ident, enemy.lane, enemy.hp, enemy.speed, enemy.reward);
}

void ops_engage(OperationEngine *engine, char **tokens, int count,
                char *out, size_t cap) {
    char sniper_id[MAX_ID];
    char enemy_id[MAX_ID];
    Sniper *sniper;
    Enemy *enemy;
    HitResult hit;
    if (!engine->registry->inited) {
        snprintf(out, cap, "ERR NOT_INIT");
        return;
    }
    if (count != 3) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (!lex_parse_id(tokens[1], sniper_id) ||
        !lex_parse_id(tokens[2], enemy_id)) {
        snprintf(out, cap, "ERR BAD_ID");
        return;
    }
    sniper = reg_find_sniper(engine->registry, sniper_id);
    enemy = reg_find_enemy(engine->registry, enemy_id);
    if (sniper == NULL || enemy == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    if (!enemy->active) {
        snprintf(out, cap, "ERR TARGET_DOWN");
        return;
    }
    if (sniper->lane != enemy->lane) {
        snprintf(out, cap, "ERR LANE_MISMATCH");
        return;
    }
    if (sniper->ammo <= 0) {
        snprintf(out, cap, "ERR NO_AMMO");
        return;
    }
    if (enemy->progress > sniper->range_limit) {
        snprintf(out, cap, "ERR OUT_OF_RANGE");
        return;
    }
    jrn_record(engine->journal, engine->registry);
    sniper->ammo--;
    sniper->shots++;
    hit = dom_apply_hit(enemy, sniper->damage);
    if (hit.killed) {
        sniper->kills++;
        sniper->score += enemy->reward;
        engine->registry->eliminated++;
    }
    snprintf(out, cap,
             "OK ENGAGE sniper=%s enemy=%s damage=%" PRId64
             " hp_left=%d killed=%d score=%" PRId64 " ammo=%d",
             sniper->ident, enemy->ident, sniper->damage, hit.remaining,
             hit.killed ? 1 : 0, sniper->score, sniper->ammo);
}

void ops_step(OperationEngine *engine, char **tokens, int count,
              char *out, size_t cap) {
    int64_t tick_value = 0;
    int ticks;
    int tick;
    int index;
    int breaches = 0;
    if (!engine->registry->inited) {
        snprintf(out, cap, "ERR NOT_INIT");
        return;
    }
    if (count != 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (lex_parse_int(tokens[1], 1, 50, &tick_value) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    ticks = (int)tick_value;
    if (engine->registry->ticks + ticks > engine->registry->max_ticks) {
        snprintf(out, cap, "ERR TICK_LIMIT");
        return;
    }
    jrn_record(engine->journal, engine->registry);
    for (tick = 0; tick < ticks; tick++) {
        engine->registry->ticks++;
        for (index = 0; index < engine->registry->enemy_count; index++) {
            Enemy *enemy = &engine->registry->enemies[index];
            int64_t damage;
            if (!enemy->active) {
                continue;
            }
            enemy->progress += enemy->speed;
            if (enemy->progress < 100) {
                continue;
            }
            damage = dom_breach_damage(enemy);
            if (engine->registry->base_hp > damage) {
                engine->registry->base_hp -= damage;
            } else {
                engine->registry->base_hp = 0;
            }
            enemy->active = false;
            engine->registry->breached++;
            breaches++;
        }
    }
    snprintf(out, cap,
             "OK STEP ticks=%d breaches=%d base_hp=%" PRId64 " enemies=%d",
             engine->registry->ticks, breaches, engine->registry->base_hp,
             reg_active_count(engine->registry));
}

void ops_rollback(OperationEngine *engine, char **tokens, int count,
                  char *out, size_t cap) {
    int64_t steps_value = 0;
    int steps;
    if (!engine->registry->inited) {
        snprintf(out, cap, "ERR NOT_INIT");
        return;
    }
    if (count != 2) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (lex_parse_int(tokens[1], 1, 200, &steps_value) != ST_OK) {
        snprintf(out, cap, "ERR BAD_ARG");
        return;
    }
    steps = (int)steps_value;
    if (!jrn_rollback(engine->journal, engine->registry, steps)) {
        snprintf(out, cap, "ERR ROLLBACK_RANGE");
        return;
    }
    snprintf(out, cap,
             "OK ROLLBACK restored=%d ticks=%d snipers=%d enemies=%d",
             steps, engine->registry->ticks, engine->registry->sniper_count,
             reg_active_count(engine->registry));
}
