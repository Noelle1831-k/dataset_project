#include "common.h"

static const char *apply_action(Hero *hero, const char *action, int64_t power) {
    if (strcmp(action, "attack") == 0) {
        int64_t threat = hero->floor * 8 + 20;
        int64_t strike = hero->atk + power;
        if (strike >= threat) {
            hero->kills += 1;
            hero->gold += 8 + hero->floor;
            return "win";
        }
        int64_t damage = (threat - strike) / 2 + 1;
        hero->hp -= damage;
        hero->gold -= damage / 2;
        if (hero->gold < 0) {
            hero->gold = 0;
        }
        return hero->hp == 0 ? "down" : "hurt";
    }
    if (strcmp(action, "guard") == 0) {
        int64_t healed = hero->hp + hero->def + power / 2 + 2;
        hero->hp = healed < hero->max_hp ? healed : hero->max_hp;
        return "guard";
    }
    if (strcmp(action, "search") == 0) {
        hero->gold += power * 3 + hero->floor * 2 + 5;
        int64_t trap = power < 8 ? 0 : (power - 8) / 2 + 1;
        hero->hp -= trap;
        if (hero->hp == 0) {
            return "down";
        }
        return trap == 0 ? "loot" : "trap";
    }
    {
        int64_t rested = hero->hp + 4 + power;
        hero->hp = rested < hero->max_hp ? rested : hero->max_hp;
        return "rest";
    }
}

void ops_register(Registry *reg, Journal *journal, const PairMap *pairs,
                  const char *id, char *out, size_t cap) {
    (void)journal;
    if (!dom_valid_id(id) || lex_get(pairs, "class") == NULL) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    char cls[10];
    lex_normalized(lex_get(pairs, "class"), cls, sizeof(cls));
    int class_ok = 0;
    for (int i = 0; i < DOM_CLASS_COUNT; i += 1) {
        if (strcmp(cls, DOM_CLASSES[i]) == 0) {
            class_ok = 1;
        }
    }
    if (!class_ok) {
        snprintf(out, cap, "ERR CLASS");
        return;
    }
    int64_t values[DOM_LIMIT_COUNT];
    for (int i = 0; i < DOM_LIMIT_COUNT; i += 1) {
        const char *text = lex_get(pairs, DOM_LIMITS[i].key);
        if (text == NULL || !lex_to_int(text, DOM_LIMITS[i].low,
                                        DOM_LIMITS[i].high, &values[i])) {
            snprintf(out, cap, "ERR ARGS");
            return;
        }
    }
    Hero built = dom_make(id, cls, values[0], values[1], values[2], values[3], values[4]);
    if (reg_add(reg, &built) != ST_OK) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    snprintf(out, cap, "OK REGISTER id=%s score=%" PRId64, id, built.score);
}

void ops_act(Registry *reg, Journal *journal, const PairMap *pairs,
             const char *id, char *out, size_t cap) {
    char action[10];
    lex_normalized(lex_get(pairs, "action"), action, sizeof(action));
    int action_ok = 0;
    for (int i = 0; i < DOM_ACTION_COUNT; i += 1) {
        if (strcmp(action, DOM_ACTIONS[i]) == 0) {
            action_ok = 1;
        }
    }
    int64_t power = 0;
    int power_ok = lex_to_int(lex_get(pairs, "power"), 0, 99, &power);
    if (!action_ok) {
        snprintf(out, cap, "ERR ACTION");
        return;
    }
    if (!power_ok) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Hero *hero = NULL;
    if (reg_find(reg, id, &hero) != ST_OK) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    if (hero->status == LIFE_FALLEN) {
        snprintf(out, cap, "ERR DEAD");
        return;
    }
    jrn_record(journal, hero);
    hero->turns += 1;
    const char *result = apply_action(hero, action, power);
    dom_refresh(hero);
    reg_note_action(reg);
    snprintf(out, cap,
             "OK ACT id=%s action=%s result=%s hp=%" PRId64 " gold=%" PRId64
             " score=%" PRId64,
             id, action, result, hero->hp, hero->gold, hero->score);
}

void ops_rollback(Registry *reg, Journal *journal, const char *id,
                  int steps_ok, int64_t steps, char *out, size_t cap) {
    if (!steps_ok) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    Hero *hero = NULL;
    if (reg_find(reg, id, &hero) != ST_OK) {
        snprintf(out, cap, "ERR NOTFOUND");
        return;
    }
    Hero snapshot;
    if (jrn_replay(journal, id, steps, &snapshot) != ST_OK) {
        snprintf(out, cap, "ERR HISTORY");
        return;
    }
    reg_replace(reg, &snapshot);
    reg_note_rollback(reg);
    reg_find(reg, id, &hero);
    snprintf(out, cap,
             "OK ROLLBACK id=%s steps=%" PRId64 " score=%" PRId64 " turns=%" PRId64,
             id, steps, hero->score, hero->turns);
}
