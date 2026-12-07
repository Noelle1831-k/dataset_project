#include "common.h"

static void fail(Mutation *result, StatusCode status, const char *error) {
    result->status = status;
    snprintf(result->error, sizeof(result->error), "%s", error);
}

static int64_t larger(int64_t left, int64_t right) {
    return left > right ? left : right;
}

void ops_initialize(Registry *registry, Journal *journal, const char *count_raw, Mutation *result) {
    memset(result, 0, sizeof(*result));
    if (registry->initialized) { fail(result, ST_BAD_ARG, "ERR STATE"); return; }
    int64_t count = 0;
    if (!lex_parse_integer(count_raw, 2, 12, &count, result->error)) {
        result->status = ST_BAD_ARG;
        return;
    }
    jrn_clear(journal);
    jrn_record(journal, "init", registry);
    reg_create_world(registry, (int)count);
    result->provinces = count;
    result->turn = 0;
}

void ops_register(Registry *registry, Journal *journal, const char *aid, const char *owner,
                  const char *strength_raw, Mutation *result) {
    memset(result, 0, sizeof(*result));
    if (!registry->initialized) { fail(result, ST_BAD_ARG, "ERR STATE"); return; }
    char aid_copy[MAX_ID];
    char owner_copy[MAX_ID];
    if (!lex_parse_identifier(aid, aid_copy, result->error) ||
        !lex_parse_identifier(owner, owner_copy, result->error) || strcmp(owner_copy, "none") == 0) {
        fail(result, ST_BAD_ARG, "ERR ARG");
        return;
    }
    int64_t strength = 0;
    if (!lex_parse_integer(strength_raw, 1, 999, &strength, result->error)) {
        result->status = ST_BAD_ARG;
        return;
    }
    if (reg_get_army(registry, aid_copy) != NULL) { fail(result, ST_BAD_ARG, "ERR EXISTS"); return; }
    if (!jrn_record(journal, "register", registry)) { fail(result, ST_BAD_ARG, "ERR RANGE"); return; }
    Army *army = reg_add_army(registry, aid_copy, owner_copy, strength);
    if (army == NULL) { fail(result, ST_BAD_ARG, "ERR RANGE"); return; }
    result->turn = registry->turn;
    snprintf(result->army, sizeof(result->army), "%s", army->aid);
    snprintf(result->owner, sizeof(result->owner), "%s", army->owner);
    result->strength = army->strength;
}

void ops_act(Registry *registry, Journal *journal, const char *aid, const char *pid, Mutation *result) {
    memset(result, 0, sizeof(*result));
    if (!registry->initialized) { fail(result, ST_BAD_ARG, "ERR STATE"); return; }
    Army *army = reg_get_army(registry, aid);
    Province *province = reg_get_province(registry, pid);
    if (army == NULL || province == NULL) { fail(result, ST_NOT_FOUND, "ERR NOTFOUND"); return; }
    if (!jrn_record(journal, "act", registry)) { fail(result, ST_BAD_ARG, "ERR RANGE"); return; }
    char aid_copy[MAX_ID];
    snprintf(aid_copy, sizeof(aid_copy), "%s", army->aid);
    snprintf(result->army, sizeof(result->army), "%s", army->aid);
    snprintf(result->target, sizeof(result->target), "%s", province->pid);
    if (strcmp(army->owner, province->owner) == 0) {
        province->garrison += army->strength;
        reg_remove_army(registry, aid_copy);
        snprintf(result->result, sizeof(result->result), "%s", "reinforced");
        result->strength = 0;
    } else {
        int64_t attack = dom_attack_power(army, province);
        int64_t defense = dom_defense_power(province);
        if (attack >= defense) {
            snprintf(province->owner, sizeof(province->owner), "%s", army->owner);
            province->garrison = 1 + (attack - defense) / 5;
            army->strength = larger(1, army->strength - defense / 7);
            snprintf(result->result, sizeof(result->result), "%s", "captured");
        } else {
            province->garrison = larger(1, province->garrison - attack / 6);
            army->strength = larger(1, army->strength - defense / 6);
            snprintf(result->result, sizeof(result->result), "%s", "repelled");
        }
        snprintf(army->location, sizeof(army->location), "%s", province->pid);
        result->strength = army->strength;
    }
    registry->turn++;
    result->turn = registry->turn;
    snprintf(result->province_owner, sizeof(result->province_owner), "%s", province->owner);
    result->garrison = province->garrison;
}
