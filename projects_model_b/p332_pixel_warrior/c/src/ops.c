#include "common.h"

void ops_init(OperationEngine *eng) {
    memset(eng, 0, sizeof(*eng));
    eng->armed = false;
    jrn_init(&eng->journal);
}

void ops_dispose(OperationEngine *eng) {
    jrn_dispose(&eng->journal);
}

void ops_init_run(OperationEngine *eng, const ParsedLine *line, Output *out) {
    static const char *required[1] = {"weapon"};
    static const char *optional[1] = {"level"};
    const char *weapon = NULL;
    int64_t level = 0;
    if (!lex_exactly(line, required, 1, optional, 1)) {
        out_error(out, "BAD_ARG");
        return;
    }
    weapon = lex_get(line, "weapon");
    if (dom_weapon_bonus(weapon) < 0) {
        out_error(out, "BAD_ARG");
        return;
    }
    if (lex_get(line, "level") != NULL && !lex_parse_int(lex_get(line, "level"), 0, 5, &level)) {
        out_error(out, "BAD_ARG");
        return;
    }
    memset(&eng->state, 0, sizeof(eng->state));
    eng->state.level = level;
    snprintf(eng->state.weapon, sizeof(eng->state.weapon), "%s", weapon);
    eng->state.score = 0;
    eng->state.kills = 0;
    eng->state.turn = 0;
    eng->state.atk = 0;
    eng->state.def = 0;
    eng->state.spd = 0;
    reg_reset(&eng->registry, level);
    jrn_clear(&eng->journal);
    eng->armed = true;
    out_add(out, "INIT level=%" PRId64 " weapon=%s enemies=%d hp_pool=%" PRId64,
            level, weapon, eng->registry.count, dom_hp_pool(level));
}

void ops_engage(OperationEngine *eng, const ParsedLine *line, Output *out) {
    static const char *required[2] = {"id", "power"};
    int64_t eid = 0;
    int64_t power = 0;
    int64_t dmg = 0;
    Enemy *enemy = NULL;
    if (!eng->armed) {
        out_error(out, "NO_RUN");
        return;
    }
    if (!lex_exactly(line, required, 2, NULL, 0)) {
        out_error(out, "BAD_ARG");
        return;
    }
    if (!lex_parse_int(lex_get(line, "id"), 1, 64, &eid) ||
        !lex_parse_int(lex_get(line, "power"), 1, 999, &power)) {
        out_error(out, "BAD_ARG");
        return;
    }
    enemy = reg_get(&eng->registry, eid);
    if (enemy == NULL) {
        out_error(out, "NOT_FOUND");
        return;
    }
    if (!enemy->alive) {
        out_error(out, "ENEMY_DOWN");
        return;
    }
    (void)jrn_record(&eng->journal, &eng->state, &eng->registry);
    dmg = dom_resolve_damage(power, eng->state.weapon, eng->state.atk, enemy->def);
    enemy->hp -= dmg;
    if (enemy->hp < 0) {
        enemy->hp = 0;
    }
    enemy->damage += dmg;
    eng->state.score += dmg;
    eng->state.turn += 1;
    out_add(out, "HIT id=%" PRId64 " dmg=%" PRId64 " hp=%" PRId64 " score=%" PRId64,
            eid, dmg, enemy->hp, eng->state.score);
    if (enemy->hp == 0) {
        int64_t bonus = dom_kill_bonus(enemy->max_hp);
        enemy->alive = false;
        eng->state.kills += 1;
        eng->state.score += bonus;
        out_add(out, "KILL id=%" PRId64 " bonus=%" PRId64 " kills=%" PRId64 " score=%" PRId64,
                eid, bonus, eng->state.kills, eng->state.score);
        if (reg_alive_count(&eng->registry) == 0) {
            eng->state.score += CLEAR_BOUNTY;
            out_add(out, "WAVE_CLEAR bonus=%d score=%" PRId64, CLEAR_BOUNTY, eng->state.score);
        }
    }
}

void ops_upgrade(OperationEngine *eng, const ParsedLine *line, Output *out) {
    static const char *required[1] = {"stat"};
    static const char *stat_names[3] = {"atk", "def", "spd"};
    const char *stat = NULL;
    int64_t *slot = NULL;
    int64_t level = 0;
    int64_t cost = 0;
    if (!eng->armed) {
        out_error(out, "NO_RUN");
        return;
    }
    if (!lex_exactly(line, required, 1, NULL, 0)) {
        out_error(out, "BAD_ARG");
        return;
    }
    stat = lex_get(line, "stat");
    if (!dom_is_stat(stat)) {
        out_error(out, "BAD_ARG");
        return;
    }
    for (int i = 0; i < 3; i += 1) {
        if (strcmp(stat, stat_names[i]) == 0) {
            slot = i == 0 ? &eng->state.atk : (i == 1 ? &eng->state.def : &eng->state.spd);
        }
    }
    level = *slot;
    if (level >= MAX_UPGRADE) {
        out_error(out, "BAD_ARG");
        return;
    }
    cost = dom_upgrade_cost(level);
    if (eng->state.score < cost) {
        out_error(out, "LOW_SCORE");
        return;
    }
    (void)jrn_record(&eng->journal, &eng->state, &eng->registry);
    eng->state.score -= cost;
    *slot = level + 1;
    eng->state.turn += 1;
    out_add(out, "UPGRADE stat=%s level=%" PRId64 " cost=%" PRId64 " score=%" PRId64,
            stat, level + 1, cost, eng->state.score);
}

void ops_rollback(OperationEngine *eng, const ParsedLine *line, Output *out) {
    static const char *required[1] = {"steps"};
    int64_t steps = 0;
    Snapshot shot;
    if (!eng->armed) {
        out_error(out, "NO_RUN");
        return;
    }
    if (!lex_exactly(line, required, 1, NULL, 0)) {
        out_error(out, "BAD_ARG");
        return;
    }
    if (!lex_parse_int(lex_get(line, "steps"), 1, 64, &steps)) {
        out_error(out, "BAD_ARG");
        return;
    }
    memset(&shot, 0, sizeof(shot));
    if (!jrn_rollback(&eng->journal, steps, &shot)) {
        out_error(out, "NO_HISTORY");
        return;
    }
    eng->state = shot.state;
    reg_load(&eng->registry, shot.items, shot.count);
    out_add(out, "ROLLBACK steps=%" PRId64 " score=%" PRId64 " kills=%" PRId64
            " turn=%" PRId64 " alive=%d",
            steps, eng->state.score, eng->state.kills, eng->state.turn,
            reg_alive_count(&eng->registry));
}
