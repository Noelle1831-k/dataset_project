#include "common.h"

static int64_t ops_commit(Registry *reg, Journal *journal) {
    int64_t step = jrn_current_step(journal) + 1;
    if (!jrn_record(journal, step, reg)) {
        return step;
    }
    return step;
}

static bool arg_int(const Pair *args, int count, const char *key, int64_t *value) {
    int at = lex_find(args, count, key);
    return at >= 0 && lex_parse_int(args[at].value, value);
}

static const char *arg_text(const Pair *args, int count, const char *key) {
    int at = lex_find(args, count, key);
    return at < 0 ? NULL : args[at].value;
}

void ops_init_realm(Registry *reg, Journal *journal, const Pair *args,
                    int nargs, char *out, size_t cap) {
    static const char *const fields[] = {"realm", "gold", "food", "troops", "terrain"};
    if (!lex_accept(args, nargs, fields, 5, fields, 5)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    int64_t gold = 0;
    int64_t food = 0;
    int64_t garrison = 0;
    const char *name = arg_text(args, nargs, "realm");
    const char *terrain = arg_text(args, nargs, "terrain");
    if (!lex_name(name) || !arg_int(args, nargs, "gold", &gold) ||
        !arg_int(args, nargs, "food", &food) ||
        !arg_int(args, nargs, "troops", &garrison) || !lex_terrain(terrain)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (reg_find_realm(reg, name) != NULL) {
        snprintf(out, cap, "ERR DUP_REALM");
        return;
    }
    if (reg->realm_count >= MAX_REALMS) {
        snprintf(out, cap, "ERR LIMIT");
        return;
    }
    reg->realms[reg->realm_count] = dom_build_realm(name, gold, food, garrison, terrain);
    ++reg->realm_count;
    snprintf(out, cap, "OK INIT realm=%s step=%lld", name,
             (long long)ops_commit(reg, journal));
}

void ops_recruit(Registry *reg, Journal *journal, const Pair *args,
                 int nargs, char *out, size_t cap) {
    static const char *const fields[] = {"realm", "army", "troops", "terrain"};
    if (!lex_accept(args, nargs, fields, 4, fields, 4)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    int64_t troops = 0;
    const char *name = arg_text(args, nargs, "realm");
    const char *ident = arg_text(args, nargs, "army");
    const char *terrain = arg_text(args, nargs, "terrain");
    if (!lex_name(name) || !lex_name(ident) ||
        !arg_int(args, nargs, "troops", &troops) || !lex_terrain(terrain) ||
        troops < 1 || troops > MAX_RECRUIT) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    Realm *realm = reg_find_realm(reg, name);
    if (realm == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    if (strcmp(realm->status, "active") != 0) {
        snprintf(out, cap, "ERR INACTIVE");
        return;
    }
    if (reg_find_army(reg, ident) != NULL) {
        snprintf(out, cap, "ERR DUP_ARMY");
        return;
    }
    if (reg_count_armies(reg, name) >= MAX_ARMIES_PER_REALM) {
        snprintf(out, cap, "ERR LIMIT");
        return;
    }
    int64_t cost_gold = troops * 2;
    int64_t cost_food = troops;
    if (realm->gold < cost_gold || realm->food < cost_food) {
        snprintf(out, cap, "ERR RESOURCE");
        return;
    }
    realm->gold -= cost_gold;
    realm->food -= cost_food;
    reg->armies[reg->army_count] = dom_build_army(ident, name, troops, terrain);
    ++reg->army_count;
    snprintf(out, cap,
             "OK RECRUIT army=%s realm=%s troops=%lld cost_gold=%lld cost_food=%lld step=%lld",
             ident, name, (long long)troops, (long long)cost_gold,
             (long long)cost_food, (long long)ops_commit(reg, journal));
}

void ops_march(Registry *reg, Journal *journal, const Pair *args,
               int nargs, char *out, size_t cap) {
    static const char *const fields[] = {"army", "target"};
    if (!lex_accept(args, nargs, fields, 2, fields, 2)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    const char *ident = arg_text(args, nargs, "army");
    const char *target_name = arg_text(args, nargs, "target");
    if (!lex_name(ident) || !lex_name(target_name)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    Army *army = reg_find_army(reg, ident);
    Realm *target = reg_find_realm(reg, target_name);
    if (army == NULL || target == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    if (strcmp(army->status, "destroyed") == 0) {
        snprintf(out, cap, "ERR DESTROYED");
        return;
    }
    Realm *attacker = reg_find_realm(reg, army->realm);
    if (attacker == NULL || strcmp(attacker->status, "active") != 0) {
        snprintf(out, cap, "ERR INACTIVE");
        return;
    }
    if (strcmp(target_name, army->realm) == 0) {
        snprintf(out, cap, "ERR OWN_TARGET");
        return;
    }
    if (strcmp(target->status, "active") != 0) {
        snprintf(out, cap, "ERR CONQUERED");
        return;
    }
    Battle battle = dom_resolve_battle(army, target);
    army->troops = battle.survivors;
    if (battle.survivors == 0) {
        snprintf(army->status, STATUS_CAP, "%s", "destroyed");
    }
    if (battle.victory) {
        ++attacker->conquered;
        attacker->gold += battle.loot_gold;
        attacker->food += battle.loot_food;
        target->gold -= battle.loot_gold;
        target->food -= battle.loot_food;
        target->garrison = 0;
        snprintf(target->status, STATUS_CAP, "%s", "conquered");
    } else {
        target->garrison -= battle.defender_losses;
    }
    snprintf(out, cap,
             "OK MARCH army=%s result=%s attack=%lld defense=%lld losses=%lld "
             "survivors=%lld target=%s step=%lld",
             ident, battle.victory ? "VICTORY" : "DEFEAT",
             (long long)battle.attack, (long long)battle.defense,
             (long long)battle.losses, (long long)battle.survivors,
             target_name, (long long)ops_commit(reg, journal));
}

void ops_rollback(Registry *reg, Journal *journal, const Pair *args,
                  int nargs, char *out, size_t cap) {
    static const char *const fields[] = {"step"};
    if (!lex_accept(args, nargs, fields, 1, fields, 1)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    int64_t step = 0;
    if (!arg_int(args, nargs, "step", &step)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (step > jrn_current_step(journal)) {
        snprintf(out, cap, "ERR STEP_RANGE");
        return;
    }
    Registry restored;
    if (jrn_restore(journal, step, &restored) != ST_OK) {
        snprintf(out, cap, "ERR STEP_RANGE");
        return;
    }
    *reg = restored;
    snprintf(out, cap, "OK ROLLBACK step=%lld realms=%d armies=%d",
             (long long)step, reg->realm_count, reg->army_count);
}
