#include "common.h"

static void out_add(Outcome *out, const char *text) {
    if (out->n < OUT_MAX_LINES) {
        strncpy(out->lines[out->n], text, OUT_LINE_LEN - 1);
        out->lines[out->n][OUT_LINE_LEN - 1] = '\0';
    }
    out->n += 1;
}

static Outcome make_err(StatusCode status, const char *code) {
    Outcome out;
    memset(&out, 0, sizeof(out));
    out.status = status;
    out_add(&out, code);
    return out;
}

static Outcome make_ok(void) {
    Outcome out;
    memset(&out, 0, sizeof(out));
    out.status = ST_OK;
    return out;
}

static void push_alert(const Hero *hero, Outcome *out) {
    if (hero->hp * 10 < hero->maxhp * 4) {
        char buf[OUT_LINE_LEN];
        snprintf(buf, sizeof(buf), "ALERT id=%" PRId64 " hp=%" PRId64 " max=%" PRId64,
                 hero->hid, hero->hp, hero->maxhp);
        out_add(out, buf);
    }
}

static const char *const KEYS_INIT[] = {"depth"};
static const char *const KEYS_REGISTER[] = {"name", "class"};
static const char *const KEYS_EXPLORE[] = {"id", "rooms"};
static const char *const KEYS_FIGHT[] = {"id", "power"};
static const char *const KEYS_LOOT[] = {"id", "amount"};
static const char *const KEYS_ROLLBACK[] = {"to"};
static const char *const KEYS_STATE[] = {"mode"};
static const char *const KEYS_BOARD[] = {"mode", "k"};
static const char *const KEYS_FILTER[] = {"mode", "class", "min_gold", "limit", "sort"};

#define KEYCOUNT(arr) ((int)(sizeof(arr) / sizeof(arr[0])))

static bool allowed(const Pair *pairs, int np, const char *const *keys, int nk) {
    return lex_keys_allowed(pairs, np, keys, nk);
}

static Outcome handle_init(Engine *engine, const Pair *pairs, int np) {
    size_t total = sizeof(KEYS_INIT) / sizeof(KEYS_INIT[0]);
    (void)total;
    if (!allowed(pairs, np, KEYS_INIT, KEYCOUNT(KEYS_INIT))) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    int64_t depth = 10;
    const char *raw = lex_lookup(pairs, np, "depth");
    if (raw != NULL) {
        if (lex_int(raw, &depth) != ST_OK || !lex_in_range(depth, 1, DOM_MAX_DEPTH)) {
            return make_err(ST_BAD_ARG, "ERR ARG");
        }
    }
    reg_init(&engine->reg, depth);
    Frame frame;
    reg_export(&engine->reg, &frame);
    jrn_init(&engine->jrn, &frame);
    engine->started = true;
    Outcome out = make_ok();
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK INIT depth=%" PRId64 " seq=0", depth);
    out_add(&out, buf);
    return out;
}

static Outcome handle_register(Engine *engine, const Pair *pairs, int np) {
    if (!lex_keys_required(pairs, np, KEYS_REGISTER, KEYCOUNT(KEYS_REGISTER))
        || !allowed(pairs, np, KEYS_REGISTER, KEYCOUNT(KEYS_REGISTER))) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    const char *name = lex_lookup(pairs, np, "name");
    size_t len = strlen(name);
    if (len > 16 || len == 0 || strchr(name, '=') != NULL) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    for (size_t i = 0; i < len; ++i) {
        unsigned char ch = (unsigned char)name[i];
        if (!isalnum(ch) && ch != '_' && ch != '-' && ch != '.') {
            return make_err(ST_BAD_ARG, "ERR ARG");
        }
    }
    char klass[10];
    if (lex_enum(lex_lookup(pairs, np, "class"), klass, sizeof(klass)) != ST_OK
        || !dom_is_class(klass)) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    if (reg_is_full(&engine->reg)) {
        return make_err(ST_LIMIT, "ERR LIMIT");
    }
    Hero *hero = reg_add(&engine->reg, name, klass);
    Frame frame;
    reg_export(&engine->reg, &frame);
    int64_t seq = jrn_bump(&engine->jrn, &frame);
    Outcome out = make_ok();
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf),
             "OK REGISTER id=%" PRId64 " name=%s class=%s hp=%" PRId64 " seq=%" PRId64,
             hero->hid, hero->name, hero->klass, hero->hp, seq);
    out_add(&out, buf);
    return out;
}

static Outcome handle_explore(Engine *engine, const Pair *pairs, int np) {
    if (!lex_keys_required(pairs, np, KEYS_EXPLORE, 1)
        || !allowed(pairs, np, KEYS_EXPLORE, KEYCOUNT(KEYS_EXPLORE))) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    int64_t hid = 0;
    if (lex_int(lex_lookup(pairs, np, "id"), &hid) != ST_OK) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    int64_t rooms = 1;
    const char *rawRooms = lex_lookup(pairs, np, "rooms");
    if (rawRooms != NULL) {
        if (lex_int(rawRooms, &rooms) != ST_OK || !lex_in_range(rooms, 1, 20)) {
            return make_err(ST_BAD_ARG, "ERR ARG");
        }
    }
    Hero *hero = reg_get(&engine->reg, hid);
    if (hero == NULL) {
        return make_err(ST_NOT_FOUND, "ERR NOTFOUND");
    }
    int64_t room_yield = ((engine->reg.depth * 7) + (hid * 3) + (rooms * 5)) % 11 + 1;
    int64_t steps = rooms;
    int64_t budget = engine->reg.depth - hero->depth;
    if (steps > budget) {
        steps = budget;
    }
    if (steps < 0) {
        steps = 0;
    }
    int64_t gold = room_yield * steps;
    hero->depth += steps;
    hero->gold += gold;
    hero->score += 6 * steps;
    hero->hp = dom_clamp_hp(hero->hp - 2 * steps);
    int64_t ambush = 0;
    if (steps > 0 && (hero->depth + hid) % 3 == 0) {
        ambush = 1;
        hero->hp = dom_clamp_hp(hero->hp - (4 + hero->depth / 2));
        hero->score += 8;
    }
    Frame frame;
    reg_export(&engine->reg, &frame);
    int64_t seq = jrn_bump(&engine->jrn, &frame);
    Outcome out = make_ok();
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf),
             "OK EXPLORE id=%" PRId64 " depth=%" PRId64 " rooms=%" PRId64
             " gold=%" PRId64 " hp=%" PRId64 " ambush=%" PRId64 " seq=%" PRId64,
             hid, hero->depth, steps, gold, hero->hp, ambush, seq);
    out_add(&out, buf);
    push_alert(hero, &out);
    return out;
}

static Outcome handle_fight(Engine *engine, const Pair *pairs, int np) {
    if (!lex_keys_required(pairs, np, KEYS_FIGHT, 1)
        || !allowed(pairs, np, KEYS_FIGHT, KEYCOUNT(KEYS_FIGHT))) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    int64_t hid = 0;
    if (lex_int(lex_lookup(pairs, np, "id"), &hid) != ST_OK) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    int64_t power = 0;
    const char *rawPower = lex_lookup(pairs, np, "power");
    if (rawPower != NULL) {
        if (lex_int(rawPower, &power) != ST_OK || !lex_in_range(power, 0, 99)) {
            return make_err(ST_BAD_ARG, "ERR ARG");
        }
    }
    Hero *hero = reg_get(&engine->reg, hid);
    if (hero == NULL) {
        return make_err(ST_NOT_FOUND, "ERR NOTFOUND");
    }
    int64_t monster = dom_monster_power(hero->depth, hid);
    int64_t attack = dom_attack_value(hero, power);
    const char *result = "LOSS";
    if (attack >= monster) {
        result = "WIN";
        hero->gold += 5 + hero->depth * 2;
        hero->score += 20 + hero->depth * 3;
        hero->hp = dom_clamp_hp(hero->hp - monster / 6);
    } else {
        hero->score += 5;
        hero->hp = dom_clamp_hp(hero->hp - monster / 3);
    }
    Frame frame;
    reg_export(&engine->reg, &frame);
    int64_t seq = jrn_bump(&engine->jrn, &frame);
    Outcome out = make_ok();
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf),
             "OK FIGHT id=%" PRId64 " result=%s attack=%" PRId64 " monster=%" PRId64
             " gold=%" PRId64 " hp=%" PRId64 " seq=%" PRId64,
             hid, result, attack, monster, hero->gold, hero->hp, seq);
    out_add(&out, buf);
    push_alert(hero, &out);
    return out;
}

static Outcome handle_loot(Engine *engine, const Pair *pairs, int np) {
    if (!lex_keys_required(pairs, np, KEYS_LOOT, 1)
        || !allowed(pairs, np, KEYS_LOOT, KEYCOUNT(KEYS_LOOT))) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    int64_t hid = 0;
    if (lex_int(lex_lookup(pairs, np, "id"), &hid) != ST_OK) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    int64_t amount = 0;
    const char *rawAmount = lex_lookup(pairs, np, "amount");
    if (rawAmount != NULL) {
        if (lex_int(rawAmount, &amount) != ST_OK || !lex_in_range(amount, 0, 500)) {
            return make_err(ST_BAD_ARG, "ERR ARG");
        }
    }
    Hero *hero = reg_get(&engine->reg, hid);
    if (hero == NULL) {
        return make_err(ST_NOT_FOUND, "ERR NOTFOUND");
    }
    int64_t cap = engine->reg.depth * 10 + 5;
    int64_t award = amount <= cap ? amount : cap;
    hero->gold += award;
    hero->score += award / 2;
    Frame frame;
    reg_export(&engine->reg, &frame);
    int64_t seq = jrn_bump(&engine->jrn, &frame);
    Outcome out = make_ok();
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf),
             "OK LOOT id=%" PRId64 " amount=%" PRId64 " gold=%" PRId64 " seq=%" PRId64,
             hid, award, hero->gold, seq);
    out_add(&out, buf);
    return out;
}

static Outcome handle_rollback(Engine *engine, const Pair *pairs, int np) {
    if (!lex_keys_required(pairs, np, KEYS_ROLLBACK, 1)
        || !allowed(pairs, np, KEYS_ROLLBACK, KEYCOUNT(KEYS_ROLLBACK))) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    int64_t target = 0;
    if (lex_int(lex_lookup(pairs, np, "to"), &target) != ST_OK
        || !lex_in_range(target, 0, engine->jrn.seq)) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    Frame *frame = jrn_find(&engine->jrn, target);
    if (frame == NULL) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    reg_load(&engine->reg, frame);
    Outcome out = make_ok();
    char buf[OUT_LINE_LEN];
    snprintf(buf, sizeof(buf), "OK ROLLBACK to=%" PRId64 " seq=%" PRId64, target, target);
    out_add(&out, buf);
    return out;
}

static Outcome handle_report(Engine *engine, const Pair *pairs, int np) {
    char mode[10];
    const char *rawMode = lex_lookup(pairs, np, "mode");
    if (rawMode == NULL || lex_enum(rawMode, mode, sizeof(mode)) != ST_OK) {
        return make_err(ST_BAD_ARG, "ERR ARG");
    }
    Outcome out;
    if (strcmp(mode, "STATE") == 0 && allowed(pairs, np, KEYS_STATE, 1)) {
        met_state(&engine->reg, engine->jrn.seq, &out);
        return out;
    }
    if (strcmp(mode, "COUNT") == 0 && allowed(pairs, np, KEYS_STATE, 1)) {
        met_count(&engine->reg, engine->jrn.seq, &out);
        return out;
    }
    if (strcmp(mode, "STATS") == 0 && allowed(pairs, np, KEYS_STATE, 1)) {
        met_stats(&engine->reg, &out);
        return out;
    }
    if (strcmp(mode, "BOARD") == 0 && allowed(pairs, np, KEYS_BOARD, KEYCOUNT(KEYS_BOARD))) {
        srch_board(&engine->reg, pairs, np, &out);
        return out;
    }
    if (strcmp(mode, "FILTER") == 0
        && allowed(pairs, np, KEYS_FILTER, KEYCOUNT(KEYS_FILTER))) {
        srch_filter(&engine->reg, pairs, np, &out);
        return out;
    }
    return make_err(ST_BAD_ARG, "ERR ARG");
}

void ops_init(Engine *engine) {
    reg_init(&engine->reg, 10);
    Frame frame;
    reg_export(&engine->reg, &frame);
    jrn_init(&engine->jrn, &frame);
    engine->started = false;
}

Outcome ops_apply(Engine *engine, const char *verb, const Pair *pairs, int np) {
    if (strcmp(verb, "INIT") == 0) {
        return handle_init(engine, pairs, np);
    }
    if (!engine->started) {
        return make_err(ST_STATE, "ERR STATE");
    }
    if (strcmp(verb, "REGISTER") == 0) {
        return handle_register(engine, pairs, np);
    }
    if (strcmp(verb, "EXPLORE") == 0) {
        return handle_explore(engine, pairs, np);
    }
    if (strcmp(verb, "FIGHT") == 0) {
        return handle_fight(engine, pairs, np);
    }
    if (strcmp(verb, "LOOT") == 0) {
        return handle_loot(engine, pairs, np);
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        return handle_rollback(engine, pairs, np);
    }
    if (strcmp(verb, "REPORT") == 0) {
        return handle_report(engine, pairs, np);
    }
    return make_err(ST_SYNTAX, "ERR SYNTAX");
}
