#include "common.h"

const char *ops_register(Registry *reg, Journal *journal,
                         const char *const *args, int nargs, char *out,
                         size_t out_cap) {
    if (nargs != 4) {
        return "SYNTAX";
    }
    const char *err = NULL;
    char uid[WF_MAX_ID + 1];
    char kind[12];
    int64_t strength = 0;
    int64_t supply = 0;
    if (!lex_id(args[0], uid, sizeof uid, &err)) {
        return err;
    }
    if (!lex_kind(args[1], kind, sizeof kind, &err)) {
        return err;
    }
    if (!lex_uint(args[2], 0, WF_MAX_STAT, &strength, &err)) {
        return err;
    }
    if (!lex_uint(args[3], 0, WF_MAX_STAT, &supply, &err)) {
        return err;
    }
    if (reg_find(reg, uid) != NULL) {
        return "DUP_ID";
    }
    if (!jrn_record(journal, reg)) {
        return "CAPACITY";
    }
    Unit unit = dom_build(uid, kind, strength, supply);
    if (!reg_add(reg, &unit)) {
        return "CAPACITY";
    }
    snprintf(out, out_cap, "OK REGISTER %s %" PRId64, uid, dom_power(&unit));
    return NULL;
}

const char *ops_mobilize(Registry *reg, Journal *journal,
                         const char *const *args, int nargs, char *out,
                         size_t out_cap) {
    if (nargs != 2) {
        return "SYNTAX";
    }
    const char *err = NULL;
    char uid[WF_MAX_ID + 1];
    char front[8];
    if (!lex_id(args[0], uid, sizeof uid, &err)) {
        return err;
    }
    if (!lex_front(args[1], front, sizeof front, &err)) {
        return err;
    }
    Unit *unit = reg_find(reg, uid);
    if (unit == NULL) {
        return "NOT_FOUND";
    }
    if (strcmp(unit->status, DOM_DESTROYED) == 0) {
        return "DESTROYED";
    }
    int64_t cost = dom_move_cost(unit->kind);
    if (unit->supply < cost) {
        return "SUPPLY_LOW";
    }
    if (!jrn_record(journal, reg)) {
        return "CAPACITY";
    }
    unit->supply -= cost;
    snprintf(unit->front, sizeof unit->front, "%s", front);
    snprintf(unit->status, sizeof unit->status, "%s", DOM_DEPLOYED);
    snprintf(out, out_cap, "OK MOBILIZE %s %s %" PRId64, uid, front,
             unit->supply);
    return NULL;
}

static int collect_front(Registry *reg, const char *front, Unit **targets) {
    int found = 0;
    for (int64_t i = 0; i < reg->count; i++) {
        Unit *unit = &reg->units[i];
        if (strcmp(unit->front, front) == 0 &&
            strcmp(unit->status, DOM_DEPLOYED) == 0 && dom_is_live(unit)) {
            targets[found] = unit;
            found++;
        }
    }
    return found;
}

const char *ops_engage(Registry *reg, Journal *journal,
                       const char *const *args, int nargs, char *out,
                       size_t out_cap) {
    if (nargs != 2) {
        return "SYNTAX";
    }
    const char *err = NULL;
    char front[8];
    int64_t intensity = 0;
    if (!lex_front(args[0], front, sizeof front, &err)) {
        return err;
    }
    if (!lex_uint(args[1], 1, 500, &intensity, &err)) {
        return err;
    }
    Unit **targets = (Unit **)malloc((size_t)WF_MAX_UNITS * sizeof(Unit *));
    if (targets == NULL) {
        return "CAPACITY";
    }
    int found = collect_front(reg, front, targets);
    if (found == 0) {
        free(targets);
        return "EMPTY_FRONT";
    }
    int64_t attack = 0;
    for (int i = 0; i < found; i++) {
        attack += dom_power(targets[i]);
    }
    int64_t defense = intensity * 100;
    bool victory = attack >= defense;
    int64_t damage = victory ? intensity / 3 : intensity / 2 + 1;
    int64_t drain = intensity / 4 + 1;
    if (!jrn_record(journal, reg)) {
        free(targets);
        return "CAPACITY";
    }
    for (int i = 0; i < found; i++) {
        Unit *unit = targets[i];
        bool was_live = dom_is_live(unit);
        dom_damage(unit, damage, drain);
        if (was_live && strcmp(unit->status, DOM_DESTROYED) == 0) {
            reg_note_destroyed(reg);
        }
    }
    snprintf(out, out_cap, "OK ENGAGE %s %s %" PRId64 " %" PRId64 " %" PRId64,
             front, victory ? "WIN" : "LOSS", attack, defense, damage);
    free(targets);
    return NULL;
}
