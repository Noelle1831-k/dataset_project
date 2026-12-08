#include "common.h"

static StatusCode ops_init(OpsContext *ctx, const Parsed *parsed, char *out, size_t cap) {
    static const char *allowed[] = {"width", "height"};
    if (!lex_only(parsed, allowed, 2)) {
        return ST_SYNTAX;
    }
    int width = 0;
    int height = 0;
    StatusCode status = lex_int(parsed, "width", &width, true, 0, 1, 200);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(parsed, "height", &height, true, 0, 1, 200);
    if (status != ST_OK) {
        return status;
    }
    if (ctx->reg->initialized) {
        return ST_STATE;
    }
    reg_initialize(ctx->reg, width, height);
    jrn_reset(ctx->journal);
    snprintf(out, cap, "OK INIT width=%d height=%d", width, height);
    return ST_OK;
}

static StatusCode ops_deploy(OpsContext *ctx, const Parsed *parsed, char *out, size_t cap) {
    if (!ctx->reg->initialized) {
        return ST_STATE;
    }
    Unit unit;
    StatusCode status = dom_build_unit(parsed, &unit);
    if (status != ST_OK) {
        return status;
    }
    if (reg_get(ctx->reg, unit.id) != NULL) {
        return ST_DUP;
    }
    if (reg_full(ctx->reg)) {
        return ST_FULL;
    }
    if (unit.x < 0 || unit.x >= ctx->reg->width ||
        unit.y < 0 || unit.y >= ctx->reg->height) {
        return ST_BOUNDS;
    }
    if (reg_occupant_at(ctx->reg, unit.x, unit.y, NULL) != NULL) {
        return ST_OCCUPIED;
    }
    jrn_record(ctx->journal, ctx->reg);
    reg_add(ctx->reg, &unit);
    snprintf(out, cap, "OK DEPLOY id=%s", unit.id);
    return ST_OK;
}

static StatusCode ops_move(OpsContext *ctx, const Parsed *parsed, char *out, size_t cap) {
    static const char *allowed[] = {"id", "x", "y"};
    if (!lex_only(parsed, allowed, 3)) {
        return ST_SYNTAX;
    }
    if (!ctx->reg->initialized) {
        return ST_STATE;
    }
    const char *id = lex_get(parsed, "id");
    if (id == NULL) {
        return ST_SYNTAX;
    }
    Unit *unit = reg_get(ctx->reg, id);
    if (unit == NULL) {
        return ST_NOT_FOUND;
    }
    int x = 0;
    int y = 0;
    StatusCode status = lex_int(parsed, "x", &x, true, 0, -100000, 100000);
    if (status != ST_OK) {
        return status;
    }
    status = lex_int(parsed, "y", &y, true, 0, -100000, 100000);
    if (status != ST_OK) {
        return status;
    }
    if (strcmp(unit->status, "active") != 0) {
        return ST_BAD_ARG;
    }
    if (x < 0 || x >= ctx->reg->width || y < 0 || y >= ctx->reg->height) {
        return ST_BOUNDS;
    }
    if (dom_manhattan(unit->x, unit->y, x, y) > dom_move_limit(unit->kind)) {
        return ST_BAD_ARG;
    }
    if (reg_occupant_at(ctx->reg, x, y, unit->id) != NULL) {
        return ST_OCCUPIED;
    }
    jrn_record(ctx->journal, ctx->reg);
    unit->x = x;
    unit->y = y;
    snprintf(out, cap, "OK MOVE id=%s x=%d y=%d", unit->id, x, y);
    return ST_OK;
}

static StatusCode ops_strike(OpsContext *ctx, const Parsed *parsed, char *out, size_t cap) {
    static const char *allowed[] = {"id", "target"};
    if (!lex_only(parsed, allowed, 2)) {
        return ST_SYNTAX;
    }
    if (!ctx->reg->initialized) {
        return ST_STATE;
    }
    const char *id = lex_get(parsed, "id");
    const char *target_id = lex_get(parsed, "target");
    if (id == NULL || target_id == NULL) {
        return ST_SYNTAX;
    }
    Unit *attacker = reg_get(ctx->reg, id);
    Unit *target = reg_get(ctx->reg, target_id);
    if (attacker == NULL || target == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(attacker->status, "active") != 0 ||
        strcmp(target->status, "active") != 0 ||
        strcmp(attacker->side, target->side) == 0) {
        return ST_BAD_ARG;
    }
    int distance = dom_manhattan(attacker->x, attacker->y, target->x, target->y);
    if (distance > attacker->range) {
        return ST_BAD_ARG;
    }
    int damage = dom_damage(attacker, distance);
    jrn_record(ctx->journal, ctx->reg);
    int applied = damage < target->hp ? damage : target->hp;
    target->hp -= applied;
    int side = reg_side_index(attacker->side);
    SideTotal *totals = &ctx->reg->totals[side];
    totals->damage += applied;
    totals->score += applied;
    if (target->hp == 0) {
        strcpy(target->status, "dead");
        totals->kills += 1;
        totals->score += 25;
    }
    snprintf(out, cap, "OK STRIKE %s %s dmg=%d hp=%d status=%s",
             attacker->id, target->id, damage, target->hp, target->status);
    return ST_OK;
}

static StatusCode ops_rollback(OpsContext *ctx, const Parsed *parsed, char *out, size_t cap) {
    static const char *allowed[] = {"steps"};
    if (!lex_only(parsed, allowed, 1)) {
        return ST_SYNTAX;
    }
    if (!ctx->reg->initialized) {
        return ST_STATE;
    }
    int steps = 1;
    StatusCode status = lex_int(parsed, "steps", &steps, false, 1, 1, 100);
    if (status != ST_OK) {
        return status;
    }
    if (!jrn_rollback(ctx->journal, ctx->reg, steps)) {
        return ST_EMPTY;
    }
    snprintf(out, cap, "OK ROLLBACK steps=%d", steps);
    return ST_OK;
}

StatusCode ops_handle(OpsContext *ctx, const Parsed *parsed, char *out, size_t cap) {
    if (strcmp(parsed->command, "INIT") == 0) {
        return ops_init(ctx, parsed, out, cap);
    }
    if (strcmp(parsed->command, "DEPLOY") == 0) {
        return ops_deploy(ctx, parsed, out, cap);
    }
    if (strcmp(parsed->command, "MOVE") == 0) {
        return ops_move(ctx, parsed, out, cap);
    }
    if (strcmp(parsed->command, "STRIKE") == 0) {
        return ops_strike(ctx, parsed, out, cap);
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        return ops_rollback(ctx, parsed, out, cap);
    }
    return ST_SYNTAX;
}
