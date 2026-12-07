#include "common.h"

static OperationResult ops_error(const char *code)
{
    OperationResult result;
    result.ok = false;
    snprintf(result.message, sizeof(result.message), "ERR %s", code);
    return result;
}

static void ops_save(Engine *engine)
{
    jrn_push(&engine->journal, &engine->registry, &engine->counters);
}

void ops_default(Engine *engine)
{
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    memset(&engine->counters, 0, sizeof(engine->counters));
    snprintf(engine->mode, sizeof(engine->mode), "%s", "team");
    engine->limit = 8;
}

OperationResult ops_init(Engine *engine, const char *mode, int limit)
{
    OperationResult result;
    result.ok = true;
    snprintf(engine->mode, sizeof(engine->mode), "%s", mode);
    engine->limit = strcmp(mode, "duel") == 0 ? 2 : limit;
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
    memset(&engine->counters, 0, sizeof(engine->counters));
    snprintf(result.message, sizeof(result.message),
             "OK INIT mode=%s limit=%d", mode, engine->limit);
    return result;
}

OperationResult ops_register(Engine *engine, const char *pid,
                             const char *hero, const char *team, int attack,
                             int defense)
{
    OperationResult result;
    DomPlayer player;

    if (engine->registry.count >= (size_t)engine->limit) {
        return ops_error("ARENA_FULL");
    }
    if (reg_find(&engine->registry, pid) != NULL) {
        return ops_error("DUPLICATE");
    }
    ops_save(engine);
    dom_build_player(&player, pid, hero, team, attack, defense);
    reg_add(&engine->registry, &player);
    engine->counters.total_registered++;
    jrn_record(&engine->journal);
    result.ok = true;
    snprintf(result.message, sizeof(result.message),
             "OK REGISTER id=%s hp=%d", pid, player.max_hp);
    return result;
}

OperationResult ops_strike(Engine *engine, const char *attacker,
                           const char *target, int power)
{
    OperationResult result;
    DomPlayer *source = reg_find(&engine->registry, attacker);
    DomPlayer *victim = reg_find(&engine->registry, target);
    int damage;

    if (source == NULL || victim == NULL) {
        return ops_error("NOT_FOUND");
    }
    if (strcmp(source->pid, victim->pid) == 0) {
        return ops_error("SELF_TARGET");
    }
    if (source->status != DOM_ACTIVE) {
        return ops_error("ATTACKER_DOWN");
    }
    if (victim->status != DOM_ACTIVE) {
        return ops_error("TARGET_DOWN");
    }
    if (strcmp(source->team, victim->team) == 0) {
        return ops_error("FRIENDLY_FIRE");
    }
    ops_save(engine);
    damage = source->attack + power - victim->defense;
    if (damage < 1) {
        damage = 1;
    }
    if (damage > AD_MAX_DAMAGE) {
        damage = AD_MAX_DAMAGE;
    }
    victim->hp -= damage;
    if (victim->hp < 0) {
        victim->hp = 0;
    }
    source->damage += damage;
    engine->counters.total_strikes++;
    engine->counters.total_damage += damage;
    if (victim->hp == 0) {
        victim->status = DOM_DOWN;
        source->wins++;
        victim->losses++;
        engine->counters.knockouts++;
    }
    jrn_record(&engine->journal);
    result.ok = true;
    snprintf(result.message, sizeof(result.message),
             "OK STRIKE attacker=%s target=%s damage=%d hp=%d status=%s",
             attacker, target, damage, victim->hp,
             dom_status_label(victim->status));
    return result;
}

OperationResult ops_remove(Engine *engine, const char *pid)
{
    OperationResult result;

    if (reg_find(&engine->registry, pid) == NULL) {
        return ops_error("NOT_FOUND");
    }
    ops_save(engine);
    reg_remove(&engine->registry, pid);
    engine->counters.total_removed++;
    jrn_record(&engine->journal);
    result.ok = true;
    snprintf(result.message, sizeof(result.message),
             "OK REMOVE id=%s roster=%zu", pid, engine->registry.count);
    return result;
}

OperationResult ops_rollback(Engine *engine, int steps)
{
    OperationResult result;
    JournalSnapshot *snapshot = NULL;

    if (!jrn_rewind(&engine->journal, steps, &snapshot)) {
        return ops_error("ROLLBACK_RANGE");
    }
    reg_restore(&engine->registry, snapshot->players, snapshot->player_count);
    engine->counters = snapshot->counters;
    result.ok = true;
    snprintf(result.message, sizeof(result.message),
             "OK ROLLBACK steps=%d roster=%zu journal=%zu", steps,
             engine->registry.count, jrn_history_size(&engine->journal));
    return result;
}
