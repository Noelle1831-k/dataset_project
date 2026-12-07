#include "common.h"

static bool ops_valid_name(const char *name) {
    size_t index;
    size_t length = strlen(name);
    if (length == 0 || length > 16) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char ch = name[index];
        if (!(ch >= 'A' && ch <= 'Z') && !(ch >= 'a' && ch <= 'z') &&
            !(ch >= '0' && ch <= '9') && ch != '_') {
            return false;
        }
    }
    return true;
}

static bool ops_fail(OpsResult *result, const char *code) {
    result->ok = false;
    snprintf(result->code, sizeof(result->code), "%s", code);
    result->line[0] = '\0';
    return false;
}

static bool ops_commit(OperationEngine *engine, OpsResult *result) {
    Player snapshot[ARENA_MAX_PLAYERS];
    int count = 0;
    reg_snapshot(engine->registry, snapshot, &count);
    if (!jrn_push(engine->journal, snapshot, count, engine->tick, "MUTATION")) {
        return ops_fail(result, "MEMORY");
    }
    engine->tick += 1;
    return true;
}

static Player *ops_living(OperationEngine *engine, int64_t id, OpsResult *result) {
    Player *player = reg_get(engine->registry, id);
    if (player == NULL) {
        ops_fail(result, "NOT_FOUND");
        return NULL;
    }
    if (!dom_is_alive(player)) {
        ops_fail(result, "STATE");
        return NULL;
    }
    return player;
}

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
    engine->tick = 0;
}

bool ops_register(OperationEngine *engine, const ParsedLine *parsed, OpsResult *result) {
    static const char *const allowed[] = {"id", "name", "team", "weapon"};
    static const char *const required[] = {"id", "name", "team", "weapon"};
    static const char *const teams[] = {"red", "blue"};
    static const char *const weapons[] = {"rifle", "shotgun", "sniper"};
    const char *name = NULL;
    char err[16];
    char team[8];
    char weapon[16];
    int64_t id;
    Player player;
    if (!lex_ensure_options(parsed, allowed, 4, required, 4, err)) {
        return ops_fail(result, err);
    }
    if (!lex_read_int(parsed, "id", 1, 999, &id, err)) {
        return ops_fail(result, err);
    }
    lex_find_option(parsed, "name", &name);
    if (!ops_valid_name(name)) {
        return ops_fail(result, "ARG");
    }
    if (!lex_read_choice(parsed, "team", teams, 2, true, team, sizeof(team), err) ||
        !lex_read_choice(parsed, "weapon", weapons, 3, true, weapon, sizeof(weapon), err)) {
        return ops_fail(result, err);
    }
    if (reg_count(engine->registry) >= ARENA_MAX_PLAYERS) {
        return ops_fail(result, "FULL");
    }
    if (reg_contains_id(engine->registry, id) || reg_contains_name(engine->registry, name)) {
        return ops_fail(result, "EXISTS");
    }
    {
        Player snapshot[ARENA_MAX_PLAYERS];
        int count = 0;
        reg_snapshot(engine->registry, snapshot, &count);
        if (!jrn_push(engine->journal, snapshot, count, engine->tick, "REGISTER")) {
            return ops_fail(result, "MEMORY");
        }
    }
    dom_build_player(id, name, team, weapon, &player);
    reg_add(engine->registry, &player);
    result->ok = true;
    snprintf(result->line, sizeof(result->line),
             "OK REGISTER id=%" PRId64 " name=%s tick=%" PRId64 " players=%d",
             id, name, engine->tick, reg_count(engine->registry));
    return true;
}

static bool ops_fire(OperationEngine *engine, Player *actor, int64_t id,
                     const ParsedLine *parsed, OpsResult *result) {
    static const char *const allowed[] = {"id", "action", "target"};
    static const char *const required[] = {"id", "action", "target"};
    char err[16];
    int64_t target_id;
    Player *target;
    int damage;
    int downed = 0;
    if (!lex_ensure_options(parsed, allowed, 3, required, 3, err)) {
        return ops_fail(result, err);
    }
    if (!lex_read_int(parsed, "target", 1, 999, &target_id, err)) {
        return ops_fail(result, err);
    }
    if (target_id == id) {
        return ops_fail(result, "TARGET");
    }
    target = reg_get(engine->registry, target_id);
    if (target == NULL) {
        return ops_fail(result, "NOT_FOUND");
    }
    if (!dom_is_alive(target)) {
        return ops_fail(result, "STATE");
    }
    damage = actor->atk - target->armor;
    if (damage < 1) {
        damage = 1;
    }
    if (!ops_commit(engine, result)) {
        return false;
    }
    target->hp -= damage;
    if (target->hp <= 0) {
        dom_mark_downed(target);
        downed = 1;
        actor->score += 300;
        actor->kills += 1;
        actor->credits += 40;
    }
    actor->score += (int64_t)damage * 10;
    actor->credits += (int64_t)damage * 2;
    result->ok = true;
    snprintf(result->line, sizeof(result->line),
             "OK ACT id=%" PRId64 " action=fire target=%" PRId64
             " damage=%d target_hp=%d downed=%d tick=%" PRId64 " score=%" PRId64,
             id, target_id, damage, target->hp, downed, engine->tick, actor->score);
    return true;
}

bool ops_act(OperationEngine *engine, const ParsedLine *parsed, OpsResult *result) {
    static const char *const allowed[] = {"id", "action", "target", "amount"};
    static const char *const required[] = {"id", "action"};
    static const char *const actions[] = {"fire", "heal", "guard"};
    static const char *const amount_allowed[] = {"id", "action", "amount"};
    static const char *const amount_required[] = {"id", "action", "amount"};
    char err[16];
    char action[16];
    int64_t id;
    int64_t raw_amount;
    int amount;
    Player *actor;
    if (!lex_ensure_options(parsed, allowed, 4, required, 2, err)) {
        return ops_fail(result, err);
    }
    if (!lex_read_int(parsed, "id", 1, 999, &id, err)) {
        return ops_fail(result, err);
    }
    if (!lex_read_choice(parsed, "action", actions, 3, true, action, sizeof(action), err)) {
        return ops_fail(result, err);
    }
    actor = ops_living(engine, id, result);
    if (actor == NULL) {
        return false;
    }
    if (strcmp(action, "fire") == 0) {
        return ops_fire(engine, actor, id, parsed, result);
    }
    if (!lex_ensure_options(parsed, amount_allowed, 3, amount_required, 3, err)) {
        return ops_fail(result, err);
    }
    if (!lex_read_int(parsed, "amount", 1, 30, &raw_amount, err)) {
        return ops_fail(result, err);
    }
    amount = (int)raw_amount;
    if (strcmp(action, "heal") == 0) {
        int available = actor->max_hp - actor->hp;
        int healed = amount < available ? amount : available;
        if (!ops_commit(engine, result)) {
            return false;
        }
        actor->hp += healed;
        result->ok = true;
        snprintf(result->line, sizeof(result->line),
                 "OK ACT id=%" PRId64 " action=heal amount=%d healed=%d"
                 " hp=%d tick=%" PRId64, id, amount, healed, actor->hp, engine->tick);
        return true;
    }
    if (amount > 10) {
        return ops_fail(result, "RANGE");
    }
    if (actor->armor + amount > ARENA_MAX_ARMOR) {
        return ops_fail(result, "LIMIT");
    }
    if (!ops_commit(engine, result)) {
        return false;
    }
    actor->armor += amount;
    result->ok = true;
    snprintf(result->line, sizeof(result->line),
             "OK ACT id=%" PRId64 " action=guard amount=%d armor=%d tick=%" PRId64,
             id, amount, actor->armor, engine->tick);
    return true;
}

bool ops_upgrade(OperationEngine *engine, const ParsedLine *parsed, OpsResult *result) {
    static const char *const allowed[] = {"id", "stat", "amount"};
    static const char *const required[] = {"id", "stat", "amount"};
    static const char *const stats[] = {"atk", "armor"};
    char err[16];
    char stat[16];
    int64_t id;
    int64_t raw_amount;
    int amount;
    int64_t cost;
    int ceiling;
    int current;
    int value;
    Player *actor;
    if (!lex_ensure_options(parsed, allowed, 3, required, 3, err)) {
        return ops_fail(result, err);
    }
    if (!lex_read_int(parsed, "id", 1, 999, &id, err) ||
        !lex_read_choice(parsed, "stat", stats, 2, true, stat, sizeof(stat), err) ||
        !lex_read_int(parsed, "amount", 1, 10, &raw_amount, err)) {
        return ops_fail(result, err);
    }
    amount = (int)raw_amount;
    actor = ops_living(engine, id, result);
    if (actor == NULL) {
        return false;
    }
    cost = (int64_t)amount * 12;
    if (actor->credits < cost) {
        return ops_fail(result, "FUNDS");
    }
    ceiling = strcmp(stat, "atk") == 0 ? ARENA_MAX_ATK : ARENA_MAX_ARMOR;
    current = strcmp(stat, "atk") == 0 ? actor->atk : actor->armor;
    if (current + amount > ceiling) {
        return ops_fail(result, "LIMIT");
    }
    if (!ops_commit(engine, result)) {
        return false;
    }
    actor->credits -= cost;
    if (strcmp(stat, "atk") == 0) {
        actor->atk += amount;
        value = actor->atk;
    } else {
        actor->armor += amount;
        value = actor->armor;
    }
    result->ok = true;
    snprintf(result->line, sizeof(result->line),
             "OK UPGRADE id=%" PRId64 " stat=%s amount=%d value=%d"
             " cost=%" PRId64 " credits=%" PRId64 " tick=%" PRId64,
             id, stat, amount, value, cost, actor->credits, engine->tick);
    return true;
}

bool ops_rollback(OperationEngine *engine, const ParsedLine *parsed, OpsResult *result) {
    static const char *const allowed[] = {"steps"};
    static const char *const required[] = {"steps"};
    char err[16];
    int64_t steps;
    StatusCode status;
    JournalFrame *frame = NULL;
    if (!lex_ensure_options(parsed, allowed, 1, required, 1, err)) {
        return ops_fail(result, err);
    }
    if (!lex_read_int(parsed, "steps", 1, 20, &steps, err)) {
        return ops_fail(result, err);
    }
    status = jrn_rollback(engine->journal, (int)steps, &frame);
    if (status == ST_EMPTY) {
        return ops_fail(result, "EMPTY");
    }
    if (status != ST_OK) {
        return ops_fail(result, "RANGE");
    }
    reg_restore(engine->registry, frame->roster, frame->nplayers);
    engine->tick = frame->tick;
    result->ok = true;
    snprintf(result->line, sizeof(result->line),
             "OK ROLLBACK steps=%" PRId64 " tick=%" PRId64 " players=%d",
             steps, engine->tick, reg_count(engine->registry));
    return true;
}
