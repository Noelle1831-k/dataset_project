#include "common.h"

static bool snapshot(OperationEngine *engine) {
    return jrn_record(&engine->journal, &engine->state, &engine->registry);
}

void ops_engine_init(OperationEngine *engine) {
    memset(engine, 0, sizeof(*engine));
    jrn_init(&engine->journal);
}

Result ops_init(OperationEngine *engine, const Request *request) {
    const char *required[] = {"level", "hp", "ammo", "score"};
    Result result;
    i64 level = 0;
    i64 hp = 0;
    i64 ammo = 0;
    i64 score = 0;
    int enemy_count = 0;
    Enemy roster[MAX_ENEMIES];
    res_init(&result);
    if (!req_validate(request, required, 4, NULL, 0)) {
        res_fail(&result, ST_SYNTAX);
        return result;
    }
    if (!lex_decode_int(req_get(request, "level"), 1, 20, &level) ||
        !lex_decode_int(req_get(request, "hp"), 10, 500, &hp) ||
        !lex_decode_int(req_get(request, "ammo"), 1, 999, &ammo) ||
        !lex_decode_int(req_get(request, "score"), 0, 999999, &score)) {
        res_fail(&result, ST_RANGE);
        return result;
    }
    if (engine->state.initialized) {
        res_fail(&result, ST_ALREADY_INIT);
        return result;
    }
    dom_fresh_state(level, hp, ammo, score, &engine->state);
    dom_spawn(level, roster, &enemy_count);
    reg_replace(&engine->registry, roster, enemy_count);
    jrn_clear(&engine->journal);
    res_addf(&result, "OK INIT level=%lld enemies=%d hp=%lld ammo=%lld score=%lld pos=0,0 turn=0",
             (long long)level, engine->registry.count, (long long)hp, (long long)ammo, (long long)score);
    return result;
}

Result ops_move(OperationEngine *engine, const Request *request) {
    const char *required[] = {"dir"};
    const char *optional[] = {"steps"};
    Result result;
    char direction[20];
    const char *steps_text = NULL;
    i64 dx = 0;
    i64 dy = 0;
    i64 steps = 0;
    res_init(&result);
    if (!req_validate(request, required, 1, optional, 1)) {
        res_fail(&result, ST_SYNTAX);
        return result;
    }
    if (!engine->state.initialized) {
        res_fail(&result, ST_NOT_INIT);
        return result;
    }
    snprintf(direction, sizeof(direction), "%s", req_get(request, "dir"));
    lex_lower(direction);
    if (!dom_direction(direction, &dx, &dy)) {
        res_fail(&result, ST_RANGE);
        return result;
    }
    steps_text = req_get(request, "steps");
    if (steps_text == NULL) {
        steps_text = "1";
    }
    if (!lex_decode_int(steps_text, 1, 3, &steps)) {
        res_fail(&result, ST_RANGE);
        return result;
    }
    if (!snapshot(engine)) {
        res_fail(&result, ST_EMPTY);
        return result;
    }
    engine->state.x = dom_clamp(engine->state.x + dx * steps, 0, 7);
    engine->state.y = dom_clamp(engine->state.y + dy * steps, 0, 7);
    engine->state.turn++;
    engine->state.moves++;
    res_addf(&result, "OK MOVE dir=%s steps=%lld pos=%lld,%lld turn=%lld", direction,
             (long long)steps, (long long)engine->state.x, (long long)engine->state.y,
             (long long)engine->state.turn);
    return result;
}

Result ops_engage(OperationEngine *engine, const Request *request) {
    const char *required[] = {"target", "weapon"};
    Result result;
    char weapon[20];
    i64 target_id = 0;
    i64 base = 0;
    i64 cost = 0;
    i64 damage = 0;
    i64 actual = 0;
    Enemy *enemy = NULL;
    res_init(&result);
    if (!req_validate(request, required, 2, NULL, 0)) {
        res_fail(&result, ST_SYNTAX);
        return result;
    }
    if (!engine->state.initialized) {
        res_fail(&result, ST_NOT_INIT);
        return result;
    }
    snprintf(weapon, sizeof(weapon), "%s", req_get(request, "weapon"));
    lex_lower(weapon);
    if (!lex_decode_int(req_get(request, "target"), 1, 99, &target_id) ||
        !dom_weapon(weapon, &base, &cost)) {
        res_fail(&result, ST_RANGE);
        return result;
    }
    enemy = reg_get(&engine->registry, target_id);
    if (enemy == NULL) {
        res_fail(&result, ST_NOT_FOUND);
        return result;
    }
    if (strcmp(enemy->status, "alive") != 0) {
        res_fail(&result, ST_DEAD);
        return result;
    }
    if (engine->state.ammo < cost) {
        res_fail(&result, ST_AMMO);
        return result;
    }
    if (!snapshot(engine)) {
        res_fail(&result, ST_EMPTY);
        return result;
    }
    damage = base + engine->state.damage_level * 5;
    actual = damage < enemy->hp ? damage : enemy->hp;
    enemy->hp -= actual;
    engine->state.damage_dealt += actual;
    engine->state.ammo -= cost;
    engine->state.turn++;
    if (enemy->hp == 0) {
        snprintf(enemy->status, sizeof(enemy->status), "dead");
        engine->state.kills++;
        engine->state.score += enemy->bounty;
    }
    res_addf(&result, "OK ENGAGE target=%lld weapon=%s damage=%lld hp_left=%lld status=%s score=%lld ammo=%lld turn=%lld",
             (long long)target_id, weapon, (long long)actual, (long long)enemy->hp, enemy->status,
             (long long)engine->state.score, (long long)engine->state.ammo, (long long)engine->state.turn);
    return result;
}

Result ops_upgrade(OperationEngine *engine, const Request *request) {
    const char *required[] = {"ability"};
    Result result;
    char ability[20];
    i64 level = 0;
    i64 cost = 0;
    i64 new_level = 0;
    res_init(&result);
    if (!req_validate(request, required, 1, NULL, 0)) {
        res_fail(&result, ST_SYNTAX);
        return result;
    }
    if (!engine->state.initialized) {
        res_fail(&result, ST_NOT_INIT);
        return result;
    }
    snprintf(ability, sizeof(ability), "%s", req_get(request, "ability"));
    lex_lower(ability);
    if (!dom_is_ability(ability)) {
        res_fail(&result, ST_RANGE);
        return result;
    }
    level = dom_upgrade_level(&engine->state, ability);
    if (level >= 5) {
        res_fail(&result, ST_RANGE);
        return result;
    }
    cost = dom_upgrade_cost(ability, level);
    if (engine->state.score < cost) {
        res_fail(&result, ST_SCORE);
        return result;
    }
    if (!snapshot(engine)) {
        res_fail(&result, ST_EMPTY);
        return result;
    }
    engine->state.score -= cost;
    dom_apply_upgrade(&engine->state, ability, &new_level);
    engine->state.upgrades++;
    engine->state.turn++;
    res_addf(&result, "OK UPGRADE ability=%s level=%lld cost=%lld score=%lld ammo=%lld turn=%lld",
             ability, (long long)new_level, (long long)cost, (long long)engine->state.score,
             (long long)engine->state.ammo, (long long)engine->state.turn);
    return result;
}

Result ops_rollback(OperationEngine *engine, const Request *request) {
    Result result;
    RunState restored;
    Enemy enemies[MAX_ENEMIES];
    int enemy_count = 0;
    res_init(&result);
    if (!request->valid || request->pair_count > 0) {
        res_fail(&result, ST_SYNTAX);
        return result;
    }
    if (!engine->state.initialized) {
        res_fail(&result, ST_NOT_INIT);
        return result;
    }
    if (!jrn_undo(&engine->journal, &restored, enemies, &enemy_count)) {
        res_fail(&result, ST_EMPTY);
        return result;
    }
    engine->state = restored;
    reg_replace(&engine->registry, enemies, enemy_count);
    res_addf(&result, "OK ROLLBACK turn=%lld score=%lld depth=%zu",
             (long long)engine->state.turn, (long long)engine->state.score, engine->journal.count);
    return result;
}
