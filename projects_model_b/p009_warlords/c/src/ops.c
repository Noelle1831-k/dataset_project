#include "common.h"
#include <stdarg.h>

static StatusCode fail(OpResult *result, StatusCode status) {
    result->status = status;
    result->line[0] = '\0';
    return status;
}

static StatusCode succeed(OpResult *result, const char *format, ...) {
    va_list arguments;
    va_start(arguments, format);
    vsnprintf(result->line, sizeof(result->line), format, arguments);
    va_end(arguments);
    result->status = ST_OK;
    return ST_OK;
}

static bool read_int(const char *token, int64_t low, int64_t high,
                     int64_t *value, StatusCode *error) {
    if (!lex_parse_i64(token, value)) {
        *error = ST_BAD_ARG;
        return false;
    }
    if (!lex_in_range(*value, low, high)) {
        *error = ST_BAD_RANGE;
        return false;
    }
    return true;
}

StatusCode ops_register(Registry *reg, Journal *jrn, const TokenList *args,
                        OpResult *result) {
    if (args->count != 5) {
        return fail(result, ST_BAD_ARG);
    }
    int64_t ident = 0;
    StatusCode error = ST_OK;
    if (!read_int(args->tokens[0], 1, WR_MAX_ID, &ident, &error)) {
        return fail(result, error);
    }
    if (!lex_valid_name(args->tokens[1])) {
        return fail(result, ST_BAD_NAME);
    }
    Terrain terrain;
    if (!lex_parse_terrain(args->tokens[2], &terrain)) {
        return fail(result, ST_BAD_TERRAIN);
    }
    int64_t gold = 0;
    if (!read_int(args->tokens[3], 0, WR_MAX_GOLD, &gold, &error)) {
        return fail(result, error);
    }
    int64_t troops = 0;
    if (!read_int(args->tokens[4], 0, WR_MAX_TROOPS, &troops, &error)) {
        return fail(result, error);
    }
    if (reg_find(reg, ident) != NULL) {
        return fail(result, ST_EXISTS);
    }
    if (!reg_has_capacity(reg)) {
        return fail(result, ST_CAPACITY);
    }
    jrn_record_register(jrn, ident);
    Warlord entity;
    dom_make_warlord(&entity, ident, args->tokens[1], terrain, gold, troops);
    reg_add(reg, &entity);
    return succeed(result,
                   "OK REGISTERED id=%" PRId64 " name=%s terrain=%s power=%" PRId64,
                   ident, args->tokens[1], lex_terrain_name(terrain),
                   dom_power(&entity));
}

StatusCode ops_recruit(Registry *reg, Journal *jrn, const TokenList *args,
                       OpResult *result) {
    if (args->count != 2) {
        return fail(result, ST_BAD_ARG);
    }
    int64_t ident = 0;
    int64_t units = 0;
    StatusCode error = ST_OK;
    if (!read_int(args->tokens[0], 1, WR_MAX_ID, &ident, &error)) {
        return fail(result, error);
    }
    if (!read_int(args->tokens[1], 1, WR_MAX_TROOPS, &units, &error)) {
        return fail(result, error);
    }
    Warlord *entity = reg_find(reg, ident);
    if (entity == NULL) {
        return fail(result, ST_NOT_FOUND);
    }
    if (!entity->active) {
        return fail(result, ST_STATE);
    }
    int64_t cost = units * 5;
    if (entity->gold < cost) {
        return fail(result, ST_FUNDS);
    }
    if (entity->troops + units > dom_capacity(entity->level)) {
        return fail(result, ST_LIMIT);
    }
    jrn_record_single(jrn, entity);
    entity->gold -= cost;
    entity->troops += units;
    return succeed(result,
                   "OK RECRUITED id=%" PRId64 " units=%" PRId64
                   " gold=%" PRId64 " troops=%" PRId64 " power=%" PRId64,
                   ident, units, entity->gold, entity->troops,
                   dom_power(entity));
}

StatusCode ops_upgrade(Registry *reg, Journal *jrn, const TokenList *args,
                       OpResult *result) {
    if (args->count != 1) {
        return fail(result, ST_BAD_ARG);
    }
    int64_t ident = 0;
    StatusCode error = ST_OK;
    if (!read_int(args->tokens[0], 1, WR_MAX_ID, &ident, &error)) {
        return fail(result, error);
    }
    Warlord *entity = reg_find(reg, ident);
    if (entity == NULL) {
        return fail(result, ST_NOT_FOUND);
    }
    if (!entity->active) {
        return fail(result, ST_STATE);
    }
    if (entity->level >= WR_MAX_LEVEL) {
        return fail(result, ST_LIMIT);
    }
    int64_t cost = entity->level * 200;
    if (entity->gold < cost) {
        return fail(result, ST_FUNDS);
    }
    jrn_record_single(jrn, entity);
    entity->gold -= cost;
    entity->level++;
    return succeed(result,
                   "OK UPGRADED id=%" PRId64 " level=%" PRId64
                   " gold=%" PRId64 " power=%" PRId64,
                   ident, entity->level, entity->gold, dom_power(entity));
}

StatusCode ops_march(Registry *reg, Journal *jrn, const TokenList *args,
                     OpResult *result) {
    if (args->count != 3) {
        return fail(result, ST_BAD_ARG);
    }
    int64_t attacker_id = 0;
    int64_t target_id = 0;
    int64_t sent = 0;
    StatusCode error = ST_OK;
    if (!read_int(args->tokens[0], 1, WR_MAX_ID, &attacker_id, &error)) {
        return fail(result, error);
    }
    if (!read_int(args->tokens[1], 1, WR_MAX_ID, &target_id, &error)) {
        return fail(result, error);
    }
    if (!read_int(args->tokens[2], 1, 9999, &sent, &error)) {
        return fail(result, error);
    }
    if (attacker_id == target_id) {
        return fail(result, ST_BAD_ARG);
    }
    Warlord *attacker = reg_find(reg, attacker_id);
    Warlord *target = reg_find(reg, target_id);
    if (attacker == NULL || target == NULL) {
        return fail(result, ST_NOT_FOUND);
    }
    if (!attacker->active || !target->active) {
        return fail(result, ST_STATE);
    }
    if (sent > attacker->troops) {
        return fail(result, ST_TROOPS);
    }
    int64_t attack = sent * attacker->level * dom_attack_mod(attacker->terrain);
    int64_t defense = target->troops * target->level
        * dom_defense_mod(target->terrain);
    jrn_record_pair(jrn, attacker, target);
    if (attack > defense) {
        int64_t spoil = target->gold / 2;
        attacker->gold += spoil;
        attacker->troops -= sent;
        attacker->territory += target->territory;
        attacker->wins++;
        target->gold -= spoil;
        target->troops = 0;
        target->territory = 0;
        target->losses++;
        target->active = false;
        return succeed(result,
                       "OK MARCH winner=%" PRId64 " loser=%" PRId64
                       " spoil=%" PRId64 " attack=%" PRId64
                       " defense=%" PRId64 " winner_power=%" PRId64,
                       attacker_id, target_id, spoil, attack, defense,
                       dom_power(attacker));
    }
    int64_t formula = (sent * attacker->level) / 4;
    int64_t casualties = target->troops < formula ? target->troops : formula;
    attacker->troops -= sent;
    attacker->losses++;
    target->troops -= casualties;
    target->wins++;
    return succeed(result,
                   "OK MARCH winner=%" PRId64 " loser=%" PRId64
                   " casualties=%" PRId64 " attack=%" PRId64
                   " defense=%" PRId64 " winner_power=%" PRId64,
                   target_id, attacker_id, casualties, attack, defense,
                   dom_power(target));
}

StatusCode ops_rollback(Registry *reg, Journal *jrn, const TokenList *args,
                        OpResult *result) {
    if (args->count != 1) {
        return fail(result, ST_BAD_ARG);
    }
    int64_t steps = 0;
    StatusCode error = ST_OK;
    if (!read_int(args->tokens[0], 1, WR_JOURNAL_LIMIT, &steps, &error)) {
        return fail(result, error);
    }
    if (steps > jrn_size(jrn)) {
        return fail(result, ST_EMPTY);
    }
    jrn_replay(reg, jrn, (int)steps);
    return succeed(result,
                   "OK ROLLBACK steps=%" PRId64 " remaining=%d total=%d",
                   steps, jrn_size(jrn), reg_count(reg));
}
