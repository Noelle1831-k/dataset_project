#include "common.h"

static const char *const INIT_KEYS[] = {"budget", "slots"};
static const char *const SIGN_KEYS[] = {
    "id", "name", "role", "age", "skill", "potential", "fee"
};
static const char *const TRAIN_KEYS[] = {"id", "gain"};
static const char *const RELEASE_KEYS[] = {"id"};
static const char *const ROLLBACK_KEYS[] = {"steps"};

void ops_snapshot(const Ops *ops, JournalState *state) {
    state->budget = ops->budget;
    state->count = reg_snapshot(ops->reg, state->players, TR_MAX_PLAYERS);
}

void ops_record(Ops *ops) {
    JournalState state;
    ops_snapshot(ops, &state);
    jrn_record(ops->journal, &state);
}

void ops_init(Ops *ops, const Pairs *pairs, char *out, size_t cap) {
    const char *error = lex_has_only(pairs, INIT_KEYS, 2);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    IntOut budget = lex_decode_int(pairs, "budget", 0, TR_MAX_BUDGET);
    if (!budget.ok) {
        snprintf(out, cap, "%s", budget.error);
        return;
    }
    IntOut slots = lex_decode_int(pairs, "slots", 1, TR_MAX_SLOTS);
    if (!slots.ok) {
        snprintf(out, cap, "%s", slots.error);
        return;
    }
    ops->budget = budget.value;
    ops->slots = slots.value;
    ops->initialized = true;
    reg_clear(ops->reg);
    JournalState state;
    ops_snapshot(ops, &state);
    jrn_reset(ops->journal, &state);
    snprintf(out, cap, "OK INIT budget=%" PRId64 " slots=%" PRId64,
             ops->budget, ops->slots);
}

void ops_sign(Ops *ops, const Pairs *pairs, char *out, size_t cap) {
    if (!ops->initialized) {
        snprintf(out, cap, "ERR NO_INIT");
        return;
    }
    const char *error = lex_has_only(pairs, SIGN_KEYS, 7);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    const char *id = lex_pairs_get(pairs, "id");
    const char *name = lex_pairs_get(pairs, "name");
    if (!lex_identifier_ok(id) || !lex_identifier_ok(name)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    char role[8];
    if (!dom_normalise_role(lex_pairs_get(pairs, "role"), role, sizeof(role))) {
        snprintf(out, cap, "ERR ROLE");
        return;
    }
    IntOut age = lex_decode_int(pairs, "age", TR_MIN_AGE, TR_MAX_AGE);
    if (!age.ok) {
        snprintf(out, cap, "%s", age.error);
        return;
    }
    IntOut skill = lex_decode_int(pairs, "skill", TR_MIN_RATING, TR_MAX_RATING);
    if (!skill.ok) {
        snprintf(out, cap, "%s", skill.error);
        return;
    }
    IntOut potential = lex_decode_int(pairs, "potential", TR_MIN_RATING, TR_MAX_RATING);
    if (!potential.ok) {
        snprintf(out, cap, "%s", potential.error);
        return;
    }
    IntOut fee = lex_decode_int(pairs, "fee", 0, TR_MAX_FEE);
    if (!fee.ok) {
        snprintf(out, cap, "%s", fee.error);
        return;
    }
    if (reg_find(ops->reg, id) != NULL) {
        snprintf(out, cap, "ERR DUP_ID");
        return;
    }
    if (reg_count(ops->reg) >= ops->slots) {
        snprintf(out, cap, "ERR ROSTER_FULL");
        return;
    }
    if (fee.value > ops->budget) {
        snprintf(out, cap, "ERR BUDGET");
        return;
    }
    Player player;
    dom_create_player(&player, id, name, role, age.value, skill.value,
                      potential.value, fee.value);
    reg_add(ops->reg, &player);
    ops->budget -= fee.value;
    ops_record(ops);
    snprintf(out, cap, "OK SIGN id=%s overall=%" PRId64 " budget=%" PRId64
             " roster=%d", id, player.score, ops->budget, reg_count(ops->reg));
}

void ops_train(Ops *ops, const Pairs *pairs, char *out, size_t cap) {
    if (!ops->initialized) {
        snprintf(out, cap, "ERR NO_INIT");
        return;
    }
    const char *error = lex_has_only(pairs, TRAIN_KEYS, 2);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    Player *player = reg_find(ops->reg, lex_pairs_get(pairs, "id"));
    if (player == NULL) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    IntOut gain = lex_decode_int(pairs, "gain", 1, 10);
    if (!gain.ok) {
        snprintf(out, cap, "%s", gain.error);
        return;
    }
    if (player->skill >= TR_MAX_RATING) {
        snprintf(out, cap, "ERR MAXED");
        return;
    }
    int64_t room = TR_MAX_RATING - player->skill;
    int64_t effective = gain.value < room ? gain.value : room;
    int64_t cost = effective * 250;
    if (cost > ops->budget) {
        snprintf(out, cap, "ERR BUDGET");
        return;
    }
    player->skill += effective;
    player->score = dom_overall_score(player);
    ops->budget -= cost;
    ops_record(ops);
    snprintf(out, cap, "OK TRAIN id=%s skill=%" PRId64 " cost=%" PRId64
             " budget=%" PRId64, player->id, player->skill, cost, ops->budget);
}

void ops_release(Ops *ops, const Pairs *pairs, char *out, size_t cap) {
    if (!ops->initialized) {
        snprintf(out, cap, "ERR NO_INIT");
        return;
    }
    const char *error = lex_has_only(pairs, RELEASE_KEYS, 1);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    Player removed;
    if (!reg_remove(ops->reg, lex_pairs_get(pairs, "id"), &removed)) {
        snprintf(out, cap, "ERR NOT_FOUND");
        return;
    }
    int64_t refund = removed.fee / 4;
    ops->budget += refund;
    ops_record(ops);
    snprintf(out, cap, "OK RELEASE id=%s refund=%" PRId64 " budget=%" PRId64
             " roster=%d", removed.id, refund, ops->budget, reg_count(ops->reg));
}

void ops_rollback(Ops *ops, const Pairs *pairs, char *out, size_t cap) {
    if (!ops->initialized) {
        snprintf(out, cap, "ERR NO_INIT");
        return;
    }
    const char *error = lex_has_only(pairs, ROLLBACK_KEYS, 1);
    if (error != NULL) {
        snprintf(out, cap, "%s", error);
        return;
    }
    IntOut steps = lex_decode_int(pairs, "steps", 1, TR_MAX_STEPS);
    if (!steps.ok) {
        snprintf(out, cap, "%s", steps.error);
        return;
    }
    JournalState restored;
    if (!jrn_rollback(ops->journal, (int)steps.value, &restored)) {
        snprintf(out, cap, "ERR ROLLBACK_RANGE");
        return;
    }
    ops->budget = restored.budget;
    reg_restore(ops->reg, restored.players, restored.count);
    snprintf(out, cap, "OK ROLLBACK steps=%" PRId64 " roster=%d budget=%" PRId64,
             steps.value, reg_count(ops->reg), ops->budget);
}
