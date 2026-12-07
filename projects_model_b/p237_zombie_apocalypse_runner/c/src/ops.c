#include "common.h"

static void advance_runner(Runner *runner, int64_t tick_no) {
    const ClassProfile *profile = dom_profile(runner->archetype);
    int64_t cost = 1 + (runner->pace >= 7 ? 1 : 0);
    int64_t gain;
    int64_t evade;
    int64_t pressure;
    if (profile == NULL) {
        return;
    }
    if (runner->stamina > 0) {
        runner->stamina -= cost;
        if (runner->stamina < 0) {
            runner->stamina = 0;
        }
    }
    gain = runner->pace + profile->pace;
    if (runner->stamina <= 0) {
        gain /= 2;
    }
    runner->distance += gain;
    evade = profile->evade + (runner->stamina > 0 ? 1 : 0);
    pressure = runner->distance / 60 + tick_no / 3 + 1;
    if (pressure > evade) {
        runner->health -= (pressure - evade) * 2;
    }
    if (strcmp(runner->archetype, "MEDIC") == 0 && tick_no % 5 == 0 &&
        runner->health < HEALTH_CAP) {
        runner->health += 3;
        if (runner->health > HEALTH_CAP) {
            runner->health = HEALTH_CAP;
        }
    }
    if (strcmp(runner->archetype, "SCAV") == 0 && tick_no % 3 == 0) {
        runner->supplies += 2;
        if (runner->supplies > SUPPLY_CAP) {
            runner->supplies = SUPPLY_CAP;
        }
    }
    if (tick_no % 4 == 0) {
        runner->supplies += 1;
        if (runner->supplies > SUPPLY_CAP) {
            runner->supplies = SUPPLY_CAP;
        }
    }
    dom_refresh(runner);
}

StatusCode ops_deploy(OpsContext *ctx, const char *rid, const char *archetype,
                      int64_t pace, int64_t health, char *out, size_t cap) {
    Runner runner;
    if (reg_get(ctx->registry, rid) != NULL) {
        return ST_DUPLICATE;
    }
    Snapshot snap = reg_snapshot(ctx->registry);
    jrn_record(ctx->journal, "DEPLOY", &snap);
    runner = dom_build(rid, archetype, pace, health);
    if (reg_add(ctx->registry, &runner) != ST_OK) {
        return ST_EMPTY;
    }
    snprintf(out, cap, "DEPLOY runner=%s class=%s pace=%" PRId64 " health=%" PRId64
             " score=%" PRId64, runner.rid, runner.archetype, runner.pace,
             runner.health, runner.score);
    return ST_OK;
}

StatusCode ops_tick(OpsContext *ctx, int64_t n, char *out, size_t cap) {
    Snapshot snap = reg_snapshot(ctx->registry);
    StatusCounts counts;
    jrn_record(ctx->journal, "TICK", &snap);
    for (int64_t step = 0; step < n; ++step) {
        ctx->registry->tick += 1;
        for (int index = 0; index < ctx->registry->count; ++index) {
            Runner *runner = &ctx->registry->items[index];
            if (strcmp(runner->status, "ACTIVE") != 0) {
                continue;
            }
            advance_runner(runner, ctx->registry->tick);
        }
    }
    counts = reg_counts(ctx->registry);
    snprintf(out, cap, "TICK tick=%" PRId64 " active=%d downed=%d extracted=%d",
             ctx->registry->tick, counts.active, counts.downed, counts.extracted);
    return ST_OK;
}

StatusCode ops_restock(OpsContext *ctx, const char *rid, int64_t units,
                       char *out, size_t cap) {
    Runner *runner = reg_get(ctx->registry, rid);
    Snapshot snap;
    if (runner == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(runner->status, "ACTIVE") != 0) {
        return ST_NOT_ACTIVE;
    }
    snap = reg_snapshot(ctx->registry);
    jrn_record(ctx->journal, "RESTOCK", &snap);
    runner->supplies += units;
    if (runner->supplies > SUPPLY_CAP) {
        runner->supplies = SUPPLY_CAP;
    }
    dom_refresh(runner);
    snprintf(out, cap, "RESTOCK runner=%s supplies=%" PRId64 " score=%" PRId64,
             runner->rid, runner->supplies, runner->score);
    return ST_OK;
}

StatusCode ops_engage(OpsContext *ctx, const char *rid, int64_t zombies,
                      char *out, size_t cap) {
    Runner *runner = reg_get(ctx->registry, rid);
    const ClassProfile *profile;
    Snapshot snap;
    int64_t attack;
    int64_t killed;
    int64_t damage;
    if (runner == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(runner->status, "ACTIVE") != 0) {
        return ST_NOT_ACTIVE;
    }
    if (runner->supplies < 1) {
        return ST_NO_SUPPLIES;
    }
    snap = reg_snapshot(ctx->registry);
    jrn_record(ctx->journal, "ENGAGE", &snap);
    runner->supplies -= 1;
    profile = dom_profile(runner->archetype);
    attack = 4 + (profile != NULL ? profile->weapon : 0) + runner->pace +
             runner->stamina / 6;
    killed = zombies < attack ? zombies : attack;
    damage = (zombies - killed) * 3;
    runner->kills += killed;
    runner->health -= damage;
    dom_refresh(runner);
    snprintf(out, cap, "ENGAGE runner=%s kills=%" PRId64 " damage=%" PRId64
             " health=%" PRId64 " status=%s score=%" PRId64,
             runner->rid, killed, damage, runner->health, runner->status, runner->score);
    return ST_OK;
}

StatusCode ops_rollback(OpsContext *ctx, int64_t steps, char *out, size_t cap) {
    Snapshot state;
    memset(&state, 0, sizeof(state));
    if (!jrn_can_rollback(ctx->journal, steps)) {
        return ST_ROLLBACK_RANGE;
    }
    if (!jrn_rollback(ctx->journal, steps, &state)) {
        return ST_ROLLBACK_RANGE;
    }
    reg_restore(ctx->registry, &state);
    snprintf(out, cap, "ROLLBACK steps=%" PRId64 " tick=%" PRId64 " runners=%d",
             steps, ctx->registry->tick, ctx->registry->count);
    return ST_OK;
}
