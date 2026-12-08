#include "common.h"

static void fail(const char *code) {
    printf("ERR %s\n", code);
}

static bool field_int(const ParsedLine *parsed, const char *key, int64_t *value) {
    const char *text = lex_get(parsed, key);
    return text != NULL && lex_int(text, value);
}

void ops_init(OpsEngine *eng, const ParsedLine *parsed) {
    static const char *required[] = {"power", "hull", "shield"};
    const char *bad = lex_require(parsed, required, 3, NULL, 0);
    int64_t power = 0, hull = 0, shield = 0;
    if (bad != NULL) {
        fail(bad);
        return;
    }
    if (!field_int(parsed, "power", &power) || !field_int(parsed, "hull", &hull) ||
        !field_int(parsed, "shield", &shield)) {
        fail("TYPE");
        return;
    }
    if (power < 1 || power > 100 || hull < 1 || hull > 100 || shield < 0 || shield > 100) {
        fail("RANGE");
        return;
    }
    jrn_clear(eng->jrn);
    Ship ship = dom_build_ship(power, hull, shield);
    reg_reset(eng->reg, &ship);
    printf("OK INIT power=%lld hull=%lld shield=%lld fuel=100\n",
           (long long)power, (long long)hull, (long long)shield);
}

void ops_spawn(OpsEngine *eng, const ParsedLine *parsed) {
    static const char *required[] = {"id", "type", "x", "y", "hp"};
    const char *bad = lex_require(parsed, required, 5, NULL, 0);
    char ident[MAX_NAME];
    char kind[MAX_KIND];
    int64_t x = 0, y = 0, hp = 0;
    if (bad != NULL) {
        fail(bad);
        return;
    }
    const char *raw_kind = lex_get(parsed, "type");
    snprintf(kind, sizeof(kind), "%s", raw_kind);
    lex_lower(kind);
    if (!lex_word(lex_get(parsed, "id"), ident, sizeof(ident)) ||
        !field_int(parsed, "x", &x) || !field_int(parsed, "y", &y) ||
        !field_int(parsed, "hp", &hp) || !dom_valid_kind(kind)) {
        fail("TYPE");
        return;
    }
    if (x < 0 || x > 1000 || y < 0 || y > 1000 || hp < 1 || hp > 500) {
        fail("RANGE");
        return;
    }
    if (reg_find(eng->reg, ident) != NULL) {
        fail("EXISTS");
        return;
    }
    jrn_record(eng->jrn, eng->reg);
    Enemy enemy = dom_build_enemy(ident, kind, x, y, hp);
    reg_add(eng->reg, &enemy);
    printf("OK SPAWN id=%s type=%s active=%d\n", ident, kind, reg_active_count(eng->reg));
}

void ops_fire(OpsEngine *eng, const ParsedLine *parsed) {
    static const char *required[] = {"id", "damage"};
    const char *bad = lex_require(parsed, required, 2, NULL, 0);
    char ident[MAX_NAME];
    int64_t damage = 0;
    if (bad != NULL) {
        fail(bad);
        return;
    }
    if (!lex_word(lex_get(parsed, "id"), ident, sizeof(ident)) ||
        !field_int(parsed, "damage", &damage)) {
        fail("TYPE");
        return;
    }
    if (damage < 1 || damage > 100) {
        fail("RANGE");
        return;
    }
    Enemy *enemy = reg_find(eng->reg, ident);
    if (enemy == NULL) {
        fail("NOT_FOUND");
        return;
    }
    if (strcmp(enemy->status, "active") != 0) {
        fail("EMPTY");
        return;
    }
    if (damage > eng->reg->ship.power) {
        fail("POWER");
        return;
    }
    jrn_record(eng->jrn, eng->reg);
    enemy->hp = enemy->hp - damage;
    if (enemy->hp < 0) {
        enemy->hp = 0;
    }
    const char *outcome = "active";
    if (enemy->hp == 0) {
        snprintf(enemy->status, sizeof(enemy->status), "destroyed");
        int64_t points = 0, credits = 0;
        dom_kill_reward(enemy, &points, &credits);
        eng->reg->ship.score += points;
        eng->reg->ship.credits += credits;
        eng->reg->ship.kills += 1;
        outcome = "destroyed";
    }
    printf("OK FIRE id=%s damage=%lld hp=%lld status=%s\n", ident,
           (long long)damage, (long long)enemy->hp, outcome);
}

void ops_move(OpsEngine *eng, const ParsedLine *parsed) {
    static const char *required[] = {"dx", "dy"};
    const char *bad = lex_require(parsed, required, 2, NULL, 0);
    int64_t dx = 0, dy = 0;
    if (bad != NULL) {
        fail(bad);
        return;
    }
    if (!field_int(parsed, "dx", &dx) || !field_int(parsed, "dy", &dy)) {
        fail("TYPE");
        return;
    }
    if (dx < -100 || dx > 100 || dy < -100 || dy > 100) {
        fail("RANGE");
        return;
    }
    int64_t nx = eng->reg->ship.x + dx;
    int64_t ny = eng->reg->ship.y + dy;
    if (nx < 0 || nx > 1000 || ny < 0 || ny > 1000) {
        fail("BOUNDS");
        return;
    }
    int64_t ax = dx < 0 ? -dx : dx;
    int64_t ay = dy < 0 ? -dy : dy;
    int64_t cost = (ax + ay + 9) / 10;
    if (cost > eng->reg->ship.fuel) {
        fail("FUEL");
        return;
    }
    jrn_record(eng->jrn, eng->reg);
    eng->reg->ship.x = nx;
    eng->reg->ship.y = ny;
    eng->reg->ship.fuel -= cost;
    printf("OK MOVE x=%lld y=%lld fuel=%lld cost=%lld\n", (long long)nx, (long long)ny,
           (long long)eng->reg->ship.fuel, (long long)cost);
}

void ops_upgrade(OpsEngine *eng, const ParsedLine *parsed) {
    static const char *required[] = {"stat", "amount"};
    const char *bad = lex_require(parsed, required, 2, NULL, 0);
    char stat[MAX_KIND];
    int64_t amount = 0;
    if (bad != NULL) {
        fail(bad);
        return;
    }
    snprintf(stat, sizeof(stat), "%s", lex_get(parsed, "stat"));
    lex_lower(stat);
    if (!field_int(parsed, "amount", &amount) ||
        (strcmp(stat, "power") != 0 && strcmp(stat, "hull") != 0 &&
         strcmp(stat, "shield") != 0)) {
        fail("TYPE");
        return;
    }
    if (amount < 1 || amount > 10) {
        fail("RANGE");
        return;
    }
    int64_t *current = &eng->reg->ship.power;
    if (strcmp(stat, "hull") == 0) {
        current = &eng->reg->ship.hull;
    }
    if (strcmp(stat, "shield") == 0) {
        current = &eng->reg->ship.shield;
    }
    if (*current + amount > 100) {
        fail("CAP");
        return;
    }
    int64_t cost = amount * 8;
    if (eng->reg->ship.credits < cost) {
        fail("CREDITS");
        return;
    }
    jrn_record(eng->jrn, eng->reg);
    *current += amount;
    eng->reg->ship.credits -= cost;
    printf("OK UPGRADE stat=%s value=%lld cost=%lld credits=%lld\n", stat,
           (long long)*current, (long long)cost, (long long)eng->reg->ship.credits);
}

void ops_rollback(OpsEngine *eng, const ParsedLine *parsed) {
    static const char *required[] = {"steps"};
    const char *bad = lex_require(parsed, required, 1, NULL, 0);
    int64_t steps = 0;
    if (bad != NULL) {
        fail(bad);
        return;
    }
    if (!field_int(parsed, "steps", &steps)) {
        fail("TYPE");
        return;
    }
    if (steps < 1 || steps > 20) {
        fail("RANGE");
        return;
    }
    if (!jrn_rollback(eng->jrn, eng->reg, steps)) {
        fail("EMPTY");
        return;
    }
    printf("OK ROLLBACK steps=%lld\n", (long long)steps);
}
