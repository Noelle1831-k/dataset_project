#include "common.h"

static int64_t zone_gap(int64_t left, int64_t right) {
    int64_t delta = left - right;
    return delta < 0 ? -delta : delta;
}

static bool board_ready(const OpsContext *ctx) {
    return reg_initialized(ctx->board);
}

ErrorCode ops_init(OpsContext *ctx, const FieldList *fields, LineBuf *out) {
    const char *zones_text = lex_field(fields, "zones");
    if (zones_text == NULL) {
        return ERR_SYNTAX;
    }
    ErrorCode err = ERR_NONE;
    int zones = (int)lex_int(zones_text, 1, MAX_ZONES, &err);
    if (err != ERR_NONE) {
        return err;
    }
    reg_reset(ctx->board, zones);
    jrn_clear(ctx->journal);
    out_push(out, "OK INIT zones=%d tick=0", zones);
    return ERR_NONE;
}

ErrorCode ops_deploy(OpsContext *ctx, const FieldList *fields, LineBuf *out) {
    if (!board_ready(ctx)) {
        return ERR_STATE;
    }
    Unit unit;
    ErrorCode err = dom_build_unit(ctx->board->next_seq, fields, &unit);
    if (err != ERR_NONE) {
        return err;
    }
    if (unit.zone > ctx->board->zones) {
        return ERR_RANGE;
    }
    if (ctx->board->count >= MAX_UNITS) {
        return ERR_LIMIT;
    }
    jrn_record(ctx->journal, ctx->board);
    reg_append(ctx->board, &unit);
    out_push(out, "OK DEPLOY id=%s side=%s cls=%s str=%" PRId64 " morale=%" PRId64
             " zone=%d tick=%" PRId64, unit.uid, dom_side_name(unit.side),
             dom_class_name(unit.cls), unit.strength, unit.morale, unit.zone,
             ctx->board->tick);
    return ERR_NONE;
}

ErrorCode ops_move(OpsContext *ctx, const FieldList *fields, LineBuf *out) {
    if (!board_ready(ctx)) {
        return ERR_STATE;
    }
    const char *zone_text = lex_field(fields, "zone");
    if (zone_text == NULL) {
        return ERR_SYNTAX;
    }
    ErrorCode err = ERR_NONE;
    int target = (int)lex_int(zone_text, 1, ctx->board->zones, &err);
    if (err != ERR_NONE) {
        return err;
    }
    const char *id = lex_field(fields, "id");
    if (id == NULL) {
        return ERR_SYNTAX;
    }
    Unit *unit = NULL;
    ErrorCode found = reg_require(ctx->board, id, &unit);
    if (found != ERR_NONE) {
        return found;
    }
    int64_t cost = zone_gap(unit->zone, target) * 2;
    if (unit->morale < cost) {
        return ERR_MORALE;
    }
    jrn_record(ctx->journal, ctx->board);
    int origin = unit->zone;
    unit->zone = target;
    unit->morale = dom_clamp(unit->morale - cost, 0, MORALE_MAX);
    out_push(out, "OK MOVE id=%s from=%d zone=%d cost=%" PRId64 " morale=%" PRId64,
             unit->uid, origin, target, cost, unit->morale);
    return ERR_NONE;
}

ErrorCode ops_strike(OpsContext *ctx, const FieldList *fields, LineBuf *out) {
    if (!board_ready(ctx)) {
        return ERR_STATE;
    }
    const char *atk_id = lex_field(fields, "atk");
    const char *def_id = lex_field(fields, "def");
    if (atk_id == NULL || def_id == NULL) {
        return ERR_SYNTAX;
    }
    Unit *attacker = NULL;
    Unit *defender = NULL;
    ErrorCode err = reg_require(ctx->board, atk_id, &attacker);
    if (err != ERR_NONE) {
        return err;
    }
    err = reg_require(ctx->board, def_id, &defender);
    if (err != ERR_NONE) {
        return err;
    }
    if (attacker->side == defender->side) {
        return ERR_SIDE;
    }
    if (zone_gap(attacker->zone, defender->zone) > 1) {
        return ERR_RANGE;
    }
    if (attacker->morale < MOVE_MORALE_FLOOR) {
        return ERR_MORALE;
    }
    jrn_record(ctx->journal, ctx->board);
    int64_t multiplier = dom_matchup(attacker->cls, defender->cls);
    int64_t damage = (attacker->strength * multiplier) / 100 + attacker->morale / 10;
    int64_t counter = damage / COUNTER_DIVISOR;
    defender->strength = dom_clamp(defender->strength - damage, 0, STR_MAX);
    attacker->strength = dom_clamp(attacker->strength - counter, 0, STR_MAX);
    defender->morale = dom_clamp(defender->morale - 8, 0, MORALE_MAX);
    if (damage >= 25) {
        attacker->morale = dom_clamp(attacker->morale + 3, 0, MORALE_MAX);
    } else {
        attacker->morale = dom_clamp(attacker->morale - 3, 0, MORALE_MAX);
    }
    int killed = 0;
    if (defender->strength == 0) {
        defender->active = false;
        killed++;
    }
    if (attacker->strength == 0) {
        attacker->active = false;
        killed++;
    }
    out_push(out, "OK STRIKE atk=%s def=%s dmg=%" PRId64 " ctr=%" PRId64
             " dstr=%" PRId64 " astr=%" PRId64 " killed=%d",
             attacker->uid, defender->uid, damage, counter,
             defender->strength, attacker->strength, killed);
    return ERR_NONE;
}

ErrorCode ops_advance(OpsContext *ctx, const FieldList *fields, LineBuf *out) {
    if (!board_ready(ctx)) {
        return ERR_STATE;
    }
    if (fields->count > 0) {
        return ERR_SYNTAX;
    }
    jrn_record(ctx->journal, ctx->board);
    ctx->board->tick++;
    for (int i = 0; i < ctx->board->count; i++) {
        Unit *unit = &ctx->board->units[i];
        if (!unit->active) {
            continue;
        }
        if (unit->strength < ADVANCE_LOW_STR) {
            unit->morale = dom_clamp(unit->morale - 1, 0, MORALE_MAX);
        } else {
            unit->morale = dom_clamp(unit->morale + 2, 0, MORALE_MAX);
        }
    }
    out_push(out, "OK ADVANCE tick=%" PRId64 " active=%d", ctx->board->tick,
             reg_active_count(ctx->board));
    return ERR_NONE;
}

ErrorCode ops_undo(OpsContext *ctx, const FieldList *fields, LineBuf *out) {
    if (!board_ready(ctx)) {
        return ERR_STATE;
    }
    if (fields->count > 0) {
        return ERR_SYNTAX;
    }
    Board snap;
    if (jrn_pop(ctx->journal, &snap) != ST_OK) {
        return ERR_EMPTY;
    }
    reg_restore(ctx->board, &snap);
    out_push(out, "OK UNDO revision=%d tick=%" PRId64, jrn_depth(ctx->journal),
             ctx->board->tick);
    return ERR_NONE;
}
