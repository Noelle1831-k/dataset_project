#include "common.h"

static const char *RECRUIT_KEYS[] = {"id", "name", "role", "power", "stamina", "cost"};
static const char *UPDATE_KEYS[] = {"id", "power", "stamina", "cost"};
static const char *ID_KEYS[] = {"id"};
static const char *WAVE_KEYS[] = {"wave"};
static const char *STEP_KEYS[] = {"steps"};

StatusCode ops_init(OperationEngine *engine) {
    memset(engine, 0, sizeof(*engine));
    engine->journal = (Journal *)malloc(sizeof(Journal));
    if (engine->journal == NULL) {
        return ST_FULL;
    }
    StatusCode status = jrn_init(engine->journal, engine->registry.units, 0, &engine->battle);
    if (status != ST_OK) {
        free(engine->journal);
        engine->journal = NULL;
    }
    return status;
}

void ops_destroy(OperationEngine *engine) {
    jrn_free(engine->journal);
    free(engine->journal);
    engine->journal = NULL;
}

StatusCode ops_recruit(OperationEngine *engine, const Fields *fields) {
    StatusCode status = lex_require_keys(fields, RECRUIT_KEYS, 6);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_ID];
    char name[MAX_NAME];
    int role = 0;
    int64_t power = 0;
    int64_t stamina = 0;
    int64_t cost = 0;
    int present = 0;
    if ((status = lex_id(fields, id, sizeof(id))) != ST_OK) return status;
    if ((status = lex_text(fields, "name", 24, name, sizeof(name))) != ST_OK) return status;
    if ((status = lex_role(fields, &role)) != ST_OK) return status;
    if ((status = lex_int(fields, "power", 0, 999, 1, &power, &present)) != ST_OK) return status;
    if ((status = lex_int(fields, "stamina", 0, 999, 1, &stamina, &present)) != ST_OK) return status;
    if ((status = lex_int(fields, "cost", 1, 99, 1, &cost, &present)) != ST_OK) return status;
    if (reg_find(&engine->registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    Unit unit;
    dom_build(&unit, id, name, role, power, stamina, cost);
    if (reg_add(&engine->registry, &unit) != ST_OK) {
        return ST_FULL;
    }
    jrn_commit(engine->journal, engine->registry.units, engine->registry.count, &engine->battle);
    engine->tick++;
    printf("OK RECRUIT %s units=%d\n", id, reg_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Fields *fields) {
    StatusCode status = lex_require_keys(fields, UPDATE_KEYS, 4);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_ID];
    int64_t power = 0;
    int64_t stamina = 0;
    int64_t cost = 0;
    int has_power = 0;
    int has_stamina = 0;
    int has_cost = 0;
    int present = 0;
    if ((status = lex_id(fields, id, sizeof(id))) != ST_OK) return status;
    if ((status = lex_int(fields, "power", 0, 999, 0, &power, &present)) != ST_OK) return status;
    has_power = present;
    if ((status = lex_int(fields, "stamina", 0, 999, 0, &stamina, &present)) != ST_OK) return status;
    has_stamina = present;
    if ((status = lex_int(fields, "cost", 1, 99, 0, &cost, &present)) != ST_OK) return status;
    has_cost = present;
    if (!has_power && !has_stamina && !has_cost) {
        return ST_MISSING;
    }
    Unit changed;
    status = reg_update(&engine->registry, id, has_power, power, has_stamina, stamina,
                        has_cost, cost, &changed);
    if (status != ST_OK) {
        return status;
    }
    jrn_commit(engine->journal, engine->registry.units, engine->registry.count, &engine->battle);
    engine->tick++;
    printf("OK UPDATE %s power=%" PRId64 " stamina=%" PRId64 " cost=%" PRId64 "\n",
           id, changed.power, changed.stamina, changed.cost);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Fields *fields) {
    StatusCode status = lex_require_keys(fields, ID_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_ID];
    if ((status = lex_id(fields, id, sizeof(id))) != ST_OK) return status;
    Unit removed;
    if (!reg_remove(&engine->registry, id, &removed)) {
        return ST_NOT_FOUND;
    }
    jrn_commit(engine->journal, engine->registry.units, engine->registry.count, &engine->battle);
    engine->tick++;
    printf("OK REMOVE %s units=%d\n", id, reg_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_drill(OperationEngine *engine, const Fields *fields) {
    StatusCode status = lex_require_keys(fields, WAVE_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t wave = 1;
    int present = 0;
    if ((status = lex_int(fields, "wave", 1, 20, 0, &wave, &present)) != ST_OK) return status;
    int active = reg_active_count(&engine->registry);
    if (active == 0) {
        return ST_EMPTY;
    }
    int64_t attack = 0;
    int64_t defense = 0;
    for (int i = 0; i < engine->registry.count; i++) {
        const Unit *unit = &engine->registry.units[i];
        if (unit->active == 1) {
            attack += dom_adjusted_power(unit);
            defense += unit->stamina;
        }
    }
    attack += 7 * (int64_t)active + wave * 3;
    defense += 5 * (int64_t)active;
    int64_t enemy_attack = 50 + wave * 17;
    int64_t enemy_defense = 70 + wave * 12;
    int64_t team_edge = attack + defense / 2;
    int64_t enemy_edge = enemy_attack + enemy_defense / 2;
    int64_t margin = team_edge - enemy_edge;
    int won = team_edge >= enemy_edge;
    int64_t score = 0;
    if (won) {
        score = 500 + margin * 3 + (int64_t)active * 10;
        engine->battle.wins++;
    } else {
        score = 200 + margin * 2;
        if (score < 0) {
            score = 0;
        }
        engine->battle.losses++;
    }
    engine->battle.total_score += score;
    if (score > engine->battle.best_score) {
        engine->battle.best_score = score;
    }
    engine->battle.last_wave = wave;
    jrn_commit(engine->journal, engine->registry.units, engine->registry.count, &engine->battle);
    engine->tick++;
    printf("OK DRILL result=%s wave=%" PRId64 " score=%" PRId64 " attack=%" PRId64
           " defense=%" PRId64 " enemy=%" PRId64 " wins=%" PRId64 " losses=%" PRId64 "\n",
           won ? "WIN" : "LOSS", wave, score, attack, defense, enemy_edge,
           engine->battle.wins, engine->battle.losses);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Fields *fields) {
    StatusCode status = lex_require_keys(fields, STEP_KEYS, 1);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 1;
    int present = 0;
    if ((status = lex_int(fields, "steps", 1, 16, 0, &steps, &present)) != ST_OK) return status;
    Unit restored[MAX_UNITS];
    int restored_count = 0;
    Battle restored_battle;
    status = jrn_rollback(engine->journal, (int)steps, restored, &restored_count, &restored_battle);
    if (status != ST_OK) {
        return status;
    }
    memcpy(engine->registry.units, restored, sizeof(Unit) * (size_t)restored_count);
    engine->registry.count = restored_count;
    engine->battle = restored_battle;
    engine->tick++;
    printf("OK ROLLBACK steps=%" PRId64 " units=%d wins=%" PRId64 " losses=%" PRId64 "\n",
           steps, reg_count(&engine->registry), engine->battle.wins, engine->battle.losses);
    return ST_OK;
}
