#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "hp", "atk", "def", "spd", "style"};
static const char *DUEL_KEYS[] = {"a", "b"};
static const char *ACT_KEYS[] = {"id", "move"};
static const char *ROLLBACK_KEYS[] = {"n"};

int64_t ops_damage(const Ninja *actor, const Ninja *target, MoveId move, int64_t tick) {
    int64_t defended = move == MOVE_SHURIKEN ? target->dfn / 2 : target->dfn;
    int64_t raw = actor->atk * 100 / (100 + defended);
    if (dom_style_beats(actor->style, target->style)) {
        raw = raw * 125 / 100;
    }
    if (target->guard == 1 && move != MOVE_FEINT) {
        raw = raw * 70 / 100;
    }
    if (tick >= FATIGUE_TICK) {
        raw = raw * 110 / 100;
    }
    int64_t factor = move == MOVE_STRIKE ? 100 : (move == MOVE_SHURIKEN ? 90 : 50);
    int64_t damage = raw * factor / 100;
    return damage >= 1 ? damage : 1;
}

const char *ops_register(Registry *registry, Journal *journal, const Pairs *pairs, OutLines *out) {
    const char *error = lex_require(pairs, REGISTER_KEYS, 6, REGISTER_KEYS, 6);
    if (error != NULL) {
        return error;
    }
    char id[ID_LEN];
    int64_t hp = 0;
    int64_t atk = 0;
    int64_t dfn = 0;
    int64_t spd = 0;
    error = lex_id(lex_value(pairs, "id"), id);
    if (error == NULL) error = lex_int(lex_value(pairs, "hp"), 1, 9999, &hp);
    if (error == NULL) error = lex_int(lex_value(pairs, "atk"), 1, 999, &atk);
    if (error == NULL) error = lex_int(lex_value(pairs, "def"), 0, 999, &dfn);
    if (error == NULL) error = lex_int(lex_value(pairs, "spd"), 0, 999, &spd);
    if (error != NULL) {
        return error;
    }
    int style = dom_style_from_name(lex_value(pairs, "style"));
    if (style < 0) {
        return "ARG";
    }
    if (reg_get(registry, id) != NULL) {
        return "DUPLICATE";
    }
    if (registry->ninja_count >= MAX_NINJAS) {
        return "LIMIT";
    }
    jrn_push(journal, "REGISTER", registry);
    Ninja ninja;
    memset(&ninja, 0, sizeof(ninja));
    memcpy(ninja.id, id, strlen(id) + 1);
    ninja.max_hp = hp;
    ninja.hp = hp;
    ninja.atk = atk;
    ninja.dfn = dfn;
    ninja.spd = spd;
    ninja.style = (StyleId)style;
    ninja.status = STATUS_READY;
    reg_add(registry, &ninja);
    char *slot = out_next(out);
    if (slot != NULL) {
        snprintf(slot, OUT_LEN, "OK REGISTER id=%s hp=%" PRId64 " atk=%" PRId64 " def=%" PRId64
                 " spd=%" PRId64 " style=%s", id, hp, atk, dfn, spd, dom_style_name((StyleId)style));
        out->count += 1;
    }
    return NULL;
}

const char *ops_duel(Registry *registry, Journal *journal, const Pairs *pairs, OutLines *out) {
    const char *error = lex_require(pairs, DUEL_KEYS, 2, DUEL_KEYS, 2);
    if (error != NULL) {
        return error;
    }
    char left_id[ID_LEN];
    char right_id[ID_LEN];
    error = lex_id(lex_value(pairs, "a"), left_id);
    if (error == NULL) error = lex_id(lex_value(pairs, "b"), right_id);
    if (error != NULL) {
        return error;
    }
    Ninja *left = reg_get(registry, left_id);
    Ninja *right = reg_get(registry, right_id);
    if (left == NULL || right == NULL) {
        return "NOT_FOUND";
    }
    if (strcmp(left->id, right->id) == 0) {
        return "ARG";
    }
    if (left->status != STATUS_READY || right->status != STATUS_READY) {
        return "STATE";
    }
    if (registry->duel_count >= MAX_DUELS) {
        return "LIMIT";
    }
    jrn_push(journal, "DUEL", registry);
    left->status = STATUS_DUELING;
    right->status = STATUS_DUELING;
    left->guard = 0;
    right->guard = 0;
    Duel *duel = &registry->duels[registry->duel_count];
    memcpy(duel->a, left->id, strlen(left->id) + 1);
    memcpy(duel->b, right->id, strlen(right->id) + 1);
    duel->tick = 0;
    registry->duel_count += 1;
    char *slot = out_next(out);
    if (slot != NULL) {
        snprintf(slot, OUT_LEN, "OK DUEL a=%s b=%s tick=0", left->id, right->id);
        out->count += 1;
    }
    return NULL;
}

const char *ops_act(Registry *registry, Journal *journal, const Pairs *pairs, OutLines *out) {
    const char *error = lex_require(pairs, ACT_KEYS, 2, ACT_KEYS, 2);
    if (error != NULL) {
        return error;
    }
    char id[ID_LEN];
    error = lex_id(lex_value(pairs, "id"), id);
    if (error != NULL) {
        return error;
    }
    Ninja *actor = reg_get(registry, id);
    if (actor == NULL) {
        return "NOT_FOUND";
    }
    int move = dom_move_from_name(lex_value(pairs, "move"));
    if (move < 0) {
        return "ARG";
    }
    if (actor->status != STATUS_DUELING) {
        return "STATE";
    }
    Duel *duel = reg_find_duel(registry, actor->id);
    if (duel == NULL) {
        return "STATE";
    }
    if (move == MOVE_SHURIKEN && actor->style != STYLE_SHURIKEN) {
        return "MOVE";
    }
    Ninja *target = reg_get(registry, strcmp(duel->a, actor->id) == 0 ? duel->b : duel->a);
    if (target == NULL) {
        return "STATE";
    }
    jrn_push(journal, "ACT", registry);
    duel->tick += 1;
    int64_t tick = duel->tick;
    if (move == MOVE_GUARD) {
        actor->guard = 1;
        char *slot = out_next(out);
        if (slot != NULL) {
            snprintf(slot, OUT_LEN, "OK ACT id=%s move=guard tick=%" PRId64 " target=%s",
                     actor->id, tick, target->id);
            out->count += 1;
        }
        return NULL;
    }
    int64_t damage = ops_damage(actor, target, (MoveId)move, tick);
    actor->guard = 0;
    if (move == MOVE_FEINT) {
        target->guard = 0;
    }
    target->hp -= damage;
    if (target->hp < 0) {
        target->hp = 0;
    }
    char *slot = out_next(out);
    if (slot != NULL) {
        snprintf(slot, OUT_LEN, "HIT id=%s target=%s dmg=%" PRId64 " hp=%" PRId64 " tick=%" PRId64,
                 actor->id, target->id, damage, target->hp, tick);
        out->count += 1;
    }
    if (damage >= HEAVY_HIT) {
        slot = out_next(out);
        if (slot != NULL) {
            snprintf(slot, OUT_LEN, "ALERT heavy_hit id=%s target=%s dmg=%" PRId64,
                     actor->id, target->id, damage);
            out->count += 1;
        }
    }
    if (target->hp == 0) {
        target->status = STATUS_DEFEATED;
        actor->status = STATUS_READY;
        actor->wins += 1;
        reg_close_duel(registry, actor->id);
        slot = out_next(out);
        if (slot != NULL) {
            snprintf(slot, OUT_LEN, "WINNER id=%s loser=%s rounds=%" PRId64,
                     actor->id, target->id, tick);
            out->count += 1;
        }
    } else if (dom_pct_hp(target) <= LOW_HP_PCT) {
        slot = out_next(out);
        if (slot != NULL) {
            snprintf(slot, OUT_LEN, "ALERT low_hp id=%s hp=%" PRId64 " pct=%" PRId64,
                     target->id, target->hp, dom_pct_hp(target));
            out->count += 1;
        }
    }
    return NULL;
}

const char *ops_rollback(Registry *registry, Journal *journal, const Pairs *pairs, OutLines *out) {
    const char *error = lex_require(pairs, ROLLBACK_KEYS, 1, ROLLBACK_KEYS, 1);
    if (error != NULL) {
        return error;
    }
    int64_t count = 0;
    error = lex_int(lex_value(pairs, "n"), 1, 1000000, &count);
    if (error != NULL) {
        return error;
    }
    int64_t depth = 0;
    error = jrn_rollback(registry, journal, count, &depth);
    if (error != NULL) {
        return error;
    }
    char *slot = out_next(out);
    if (slot != NULL) {
        snprintf(slot, OUT_LEN, "OK ROLLBACK n=%" PRId64 " seq=%" PRId64, count, depth);
        out->count += 1;
    }
    return NULL;
}
