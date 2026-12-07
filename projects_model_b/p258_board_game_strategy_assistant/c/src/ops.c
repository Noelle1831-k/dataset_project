#include "common.h"

static int fail(char *err, const char *code)
{
    lex_fail(err, code);
    return ST_BAD_ARG;
}

static bool has_fields(const LexLine *line, const char *const *keys, int count)
{
    for (int i = 0; i < count; i++) {
        if (lex_get(line, keys[i]) == NULL) {
            return false;
        }
    }
    return true;
}

static int64_t manhattan(const Unit *left, const Unit *right)
{
    int64_t dx = left->x >= right->x ? left->x - right->x : right->x - left->x;
    int64_t dy = left->y >= right->y ? left->y - right->y : right->y - left->y;
    return dx + dy;
}

StatusCode ops_init(Registry *reg, JournalLog *journal, const LexLine *line,
                    char *out, size_t cap, char *err)
{
    const char *required[] = {"name", "target"};
    char name[NAME_LEN];
    int64_t target;
    char text[256];
    if (!has_fields(line, required, 2)) {
        return fail(err, "BAD_ARG");
    }
    if (lex_required_token(line, "name", name, sizeof(name), err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (lex_required_int(line, "target", 1, 10000, &target, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_reset(reg, name, target) != ST_OK) {
        return fail(err, "BAD_ARG");
    }
    jrn_clear(journal);
    snprintf(text, sizeof(text), "OK INIT name=%s target=%" PRId64 " units=0",
             name, target);
    if (out_append(out, cap, text) != 0) {
        return fail(err, "INTERNAL");
    }
    return ST_OK;
}

StatusCode ops_deploy(Registry *reg, JournalLog *journal, const LexLine *line,
                      char *out, size_t cap, char *err)
{
    const char *required[] = {"id", "faction", "x", "y", "power", "supply"};
    char id[ID_LEN];
    const char *faction;
    int64_t x, y, power, supply;
    Snapshot image;
    Unit unit;
    char text[256];
    if (!has_fields(line, required, 6)) {
        return fail(err, "BAD_ARG");
    }
    if (!reg->current.initialized) {
        return fail(err, "NOT_INITIALIZED");
    }
    if (lex_required_id(line, "id", id, sizeof(id), err) != ST_OK) {
        return ST_BAD_ARG;
    }
    faction = lex_require(line, "faction", err);
    if (faction == NULL || !lex_faction_ok(faction)) {
        return fail(err, "BAD_ARG");
    }
    if (lex_required_int(line, "x", 0, 100, &x, err) != ST_OK ||
        lex_required_int(line, "y", 0, 100, &y, err) != ST_OK ||
        lex_required_int(line, "power", 1, 1000, &power, err) != ST_OK ||
        lex_required_int(line, "supply", 0, 1000, &supply, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (reg_exists(reg, id)) {
        return fail(err, "DUPLICATE_ID");
    }
    unit = dom_make_unit(id, faction[0], x, y, power, supply);
    reg_snapshot(reg, &image);
    jrn_record(journal, "DEPLOY", &image);
    if (reg_add(reg, &unit) != ST_OK) {
        return fail(err, "BAD_ARG");
    }
    snprintf(text, sizeof(text),
             "OK DEPLOY id=%s faction=%c x=%" PRId64 " y=%" PRId64
             " power=%" PRId64 " supply=%" PRId64,
             id, faction[0], x, y, power, supply);
    if (out_append(out, cap, text) != 0) {
        return fail(err, "INTERNAL");
    }
    return ST_OK;
}

StatusCode ops_move(Registry *reg, JournalLog *journal, const LexLine *line,
                    char *out, size_t cap, char *err)
{
    const char *required[] = {"id", "dx", "dy", "cost"};
    char id[ID_LEN];
    int64_t dx, dy, cost, nx, ny;
    Unit *unit;
    Snapshot image;
    char text[256];
    if (!has_fields(line, required, 4)) {
        return fail(err, "BAD_ARG");
    }
    if (lex_required_id(line, "id", id, sizeof(id), err) != ST_OK) {
        return ST_BAD_ARG;
    }
    unit = reg_find(reg, id);
    if (unit == NULL) {
        return fail(err, "NOT_FOUND");
    }
    if (!dom_can_act(unit)) {
        return fail(err, "UNIT_ROUTED");
    }
    if (lex_required_int(line, "dx", -50, 50, &dx, err) != ST_OK ||
        lex_required_int(line, "dy", -50, 50, &dy, err) != ST_OK ||
        lex_required_int(line, "cost", 0, 1000, &cost, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    nx = unit->x + dx;
    ny = unit->y + dy;
    if (nx < 0 || nx > 100 || ny < 0 || ny > 100) {
        return fail(err, "BOUNDS");
    }
    if (cost > unit->supply) {
        return fail(err, "INSUFFICIENT_SUPPLY");
    }
    reg_snapshot(reg, &image);
    jrn_record(journal, "MOVE", &image);
    unit->x = nx;
    unit->y = ny;
    unit->supply -= cost;
    reg->current.mutations++;
    snprintf(text, sizeof(text),
             "OK MOVE id=%s x=%" PRId64 " y=%" PRId64 " supply=%" PRId64,
             id, nx, ny, unit->supply);
    if (out_append(out, cap, text) != 0) {
        return fail(err, "INTERNAL");
    }
    if (unit->supply <= 10) {
        snprintf(text, sizeof(text),
                 "\nALERT type=LOW_SUPPLY id=%s supply=%" PRId64,
                 id, unit->supply);
        if (out_append(out, cap, text) != 0) {
            return fail(err, "INTERNAL");
        }
    }
    return ST_OK;
}

StatusCode ops_engage(Registry *reg, JournalLog *journal, const LexLine *line,
                      char *out, size_t cap, char *err)
{
    const char *required[] = {"attacker", "defender"};
    char attacker_id[ID_LEN];
    char defender_id[ID_LEN];
    Unit *attacker;
    Unit *defender;
    Snapshot image;
    int64_t distance, damage, supply_cost;
    char text[256];
    if (!has_fields(line, required, 2)) {
        return fail(err, "BAD_ARG");
    }
    if (lex_required_id(line, "attacker", attacker_id, sizeof(attacker_id), err)
            != ST_OK ||
        lex_required_id(line, "defender", defender_id, sizeof(defender_id), err)
            != ST_OK) {
        return ST_BAD_ARG;
    }
    if (strcmp(attacker_id, defender_id) == 0) {
        return fail(err, "BAD_ARG");
    }
    attacker = reg_find(reg, attacker_id);
    defender = reg_find(reg, defender_id);
    if (attacker == NULL || defender == NULL) {
        return fail(err, "NOT_FOUND");
    }
    if (!dom_can_act(attacker) || !dom_can_act(defender)) {
        return fail(err, "UNIT_ROUTED");
    }
    distance = manhattan(attacker, defender);
    damage = (attacker->power * 100) / (100 + distance) +
             attacker->supply / 25;
    if (damage < 1) {
        damage = 1;
    }
    supply_cost = 10 + attacker->power / 20;
    if (supply_cost > attacker->supply) {
        supply_cost = attacker->supply;
    }
    reg_snapshot(reg, &image);
    jrn_record(journal, "ENGAGE", &image);
    attacker->supply -= supply_cost;
    defender->power -= damage;
    if (defender->power < 0) {
        defender->power = 0;
    }
    defender->status = dom_status_for_power(defender->power);
    reg->current.mutations++;
    snprintf(text, sizeof(text),
             "OK ENGAGE attacker=%s defender=%s damage=%" PRId64
             " defender_power=%" PRId64 " defender_status=%s"
             " attacker_supply=%" PRId64,
             attacker_id, defender_id, damage, defender->power,
             dom_status_name(defender->status), attacker->supply);
    if (out_append(out, cap, text) != 0) {
        return fail(err, "INTERNAL");
    }
    if (defender->status != US_ACTIVE) {
        snprintf(text, sizeof(text), "\nALERT type=ROUTED id=%s", defender_id);
        if (out_append(out, cap, text) != 0) {
            return fail(err, "INTERNAL");
        }
    }
    return ST_OK;
}

StatusCode ops_rollback(Registry *reg, JournalLog *journal, const LexLine *line,
                        char *out, size_t cap, char *err)
{
    const char *required[] = {"steps"};
    Snapshot restored;
    int64_t steps;
    char text[256];
    if (!has_fields(line, required, 1)) {
        return fail(err, "BAD_ARG");
    }
    if (lex_required_int(line, "steps", 1, 100, &steps, err) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (!jrn_rewind(journal, (int)steps, &restored)) {
        return fail(err, "NOT_ENOUGH_HISTORY");
    }
    reg_restore(reg, &restored);
    snprintf(text, sizeof(text), "OK ROLLBACK steps=%" PRId64 " units=%d",
             steps, reg_count(reg));
    if (out_append(out, cap, text) != 0) {
        return fail(err, "INTERNAL");
    }
    return ST_OK;
}
