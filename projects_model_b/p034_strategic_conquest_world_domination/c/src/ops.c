#include "common.h"

void op_set_ok(OpResult *out, const char *line)
{
    out->status = ST_OK;
    out->code[0] = '\0';
    snprintf(out->lines[0], OUT_CAP, "%s", line);
    out->nlines = 1;
}

void op_set_err(OpResult *out, const char *code)
{
    out->status = strcmp(code, "NOT_FOUND") == 0 ? ST_NOT_FOUND : ST_BAD_ARG;
    snprintf(out->code, sizeof out->code, "%s", code);
    out->nlines = 0;
}

void ops_init(GameState *state, Journal *journal, const Command *cmd, OpResult *out)
{
    const char *raw = lex_get(cmd, "name");
    char name[24];
    char line[OUT_CAP];
    size_t length;
    size_t index;
    int slot;
    if (state->initialized) {
        op_set_err(out, "ALREADY_INIT");
        return;
    }
    if (raw == NULL) {
        op_set_err(out, "MISSING_ARG");
        return;
    }
    length = strlen(raw);
    if (length < 1 || length > 16) {
        op_set_err(out, "BAD_ARG");
        return;
    }
    for (index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)raw[index];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            op_set_err(out, "BAD_ARG");
            return;
        }
    }
    lex_upper(raw, name, sizeof name);
    jrn_push(journal, "INIT", state);
    dom_build_world(&state->registry);
    for (slot = 0; slot < state->registry.count; ++slot) {
        if (!dom_valid(&state->registry.items[slot])) {
            op_set_err(out, "CORRUPT");
            return;
        }
    }
    snprintf(state->faction, sizeof state->faction, "%s", name);
    state->gold = 40;
    state->turn = 0;
    state->initialized = true;
    snprintf(line, sizeof line,
             "OK INIT faction=%s territories=%d gold=%" PRId64,
             name, state->registry.count, state->gold);
    op_set_ok(out, line);
}

void ops_recruit(GameState *state, Journal *journal, const Command *cmd, OpResult *out)
{
    int64_t troops = 0;
    int64_t cost;
    char code[32];
    char line[OUT_CAP];
    Territory *capital;
    if (!state->initialized) {
        op_set_err(out, "NOT_INIT");
        return;
    }
    if (!lex_int(cmd, "troops", 1, 60, &troops, code, sizeof code)) {
        op_set_err(out, code);
        return;
    }
    capital = reg_find(&state->registry, "T1");
    if (capital == NULL || strcmp(capital->owner, "PLAYER") != 0) {
        op_set_err(out, "NOT_OWNED");
        return;
    }
    if (capital->troops + troops > dom_capacity(capital)) {
        op_set_err(out, "CAPACITY");
        return;
    }
    cost = troops * 2;
    if (state->gold < cost) {
        op_set_err(out, "NO_GOLD");
        return;
    }
    jrn_push(journal, "RECRUIT", state);
    state->gold -= cost;
    capital->troops += troops;
    snprintf(line, sizeof line,
             "OK RECRUIT troops=%" PRId64 " gold=%" PRId64 " capital_troops=%" PRId64,
             troops, state->gold, capital->troops);
    op_set_ok(out, line);
}

void ops_fortify(GameState *state, Journal *journal, const Command *cmd, OpResult *out)
{
    char code[32];
    char tid[8];
    char line[OUT_CAP];
    int64_t points = 0;
    int64_t cost;
    Territory *target;
    if (!state->initialized) {
        op_set_err(out, "NOT_INIT");
        return;
    }
    if (lex_id(cmd, "territory", tid, sizeof tid, code, sizeof code) == NULL) {
        op_set_err(out, code);
        return;
    }
    if (!lex_int(cmd, "points", 1, 10, &points, code, sizeof code)) {
        op_set_err(out, code);
        return;
    }
    target = reg_find(&state->registry, tid);
    if (target == NULL) {
        op_set_err(out, "NOT_FOUND");
        return;
    }
    if (strcmp(target->owner, "PLAYER") != 0) {
        op_set_err(out, "NOT_OWNED");
        return;
    }
    if (target->fort + points > 10) {
        op_set_err(out, "MAX_FORT");
        return;
    }
    cost = points * 3;
    if (state->gold < cost) {
        op_set_err(out, "NO_GOLD");
        return;
    }
    jrn_push(journal, "FORTIFY", state);
    state->gold -= cost;
    target->fort += points;
    snprintf(line, sizeof line,
             "OK FORTIFY territory=%s fort=%" PRId64 " gold=%" PRId64,
             tid, target->fort, state->gold);
    op_set_ok(out, line);
}

void ops_march(GameState *state, Journal *journal, const Command *cmd, OpResult *out)
{
    char code[32];
    char src_id[8];
    char dst_id[8];
    char line[OUT_CAP];
    int64_t troops = 0;
    int64_t attack;
    int64_t defense;
    int64_t losses;
    int64_t survivors;
    Territory *src;
    Territory *dst;
    if (!state->initialized) {
        op_set_err(out, "NOT_INIT");
        return;
    }
    if (lex_id(cmd, "from", src_id, sizeof src_id, code, sizeof code) == NULL) {
        op_set_err(out, code);
        return;
    }
    if (lex_id(cmd, "to", dst_id, sizeof dst_id, code, sizeof code) == NULL) {
        op_set_err(out, code);
        return;
    }
    if (!lex_int(cmd, "troops", 1, 400, &troops, code, sizeof code)) {
        op_set_err(out, code);
        return;
    }
    if (strcmp(src_id, dst_id) == 0) {
        op_set_err(out, "SAME_TERR");
        return;
    }
    src = reg_find(&state->registry, src_id);
    dst = reg_find(&state->registry, dst_id);
    if (src == NULL || dst == NULL) {
        op_set_err(out, "NOT_FOUND");
        return;
    }
    if (strcmp(src->owner, "PLAYER") != 0) {
        op_set_err(out, "NOT_OWNED");
        return;
    }
    if (src->troops < troops) {
        op_set_err(out, "NO_TROOPS");
        return;
    }
    jrn_push(journal, "MARCH", state);
    src->troops -= troops;
    if (strcmp(dst->owner, "PLAYER") == 0) {
        dst->troops += troops;
        snprintf(line, sizeof line,
                 "OK MARCH result=MOVE from=%s to=%s committed=%" PRId64
                 " source_troops=%" PRId64 " target_troops=%" PRId64,
                 src_id, dst_id, troops, src->troops, dst->troops);
        op_set_ok(out, line);
        return;
    }
    defense = dst->troops * dom_terrain_def(dst->terrain) / 100 + dst->fort * 25;
    attack = troops * 100;
    if (attack >= defense) {
        losses = defense / 100;
        if (losses >= troops) losses = troops - 1;
        survivors = troops - losses;
        snprintf(dst->owner, sizeof dst->owner, "%s", "PLAYER");
        dst->troops = survivors;
        dst->fort = 0;
        snprintf(line, sizeof line,
                 "OK MARCH result=WIN from=%s to=%s committed=%" PRId64
                 " losses=%" PRId64 " survivors=%" PRId64 " owner=PLAYER fort=0",
                 src_id, dst_id, troops, losses, survivors);
        op_set_ok(out, line);
        return;
    }
    survivors = troops / 2;
    losses = troops - survivors;
    src->troops += survivors;
    dst->troops -= attack / 300;
    if (dst->troops < 0) dst->troops = 0;
    snprintf(line, sizeof line,
             "OK MARCH result=LOSS from=%s to=%s committed=%" PRId64
             " losses=%" PRId64 " survivors=%" PRId64 " defender_troops=%" PRId64,
             src_id, dst_id, troops, losses, survivors, dst->troops);
    op_set_ok(out, line);
}

void ops_tick(GameState *state, Journal *journal, const Command *cmd, OpResult *out)
{
    char code[32];
    char line[OUT_CAP];
    int64_t turns = 0;
    int64_t income = 0;
    int64_t step;
    int index;
    if (!state->initialized) {
        op_set_err(out, "NOT_INIT");
        return;
    }
    if (!lex_int(cmd, "turns", 1, 20, &turns, code, sizeof code)) {
        op_set_err(out, code);
        return;
    }
    jrn_push(journal, "TICK", state);
    for (step = 0; step < turns; ++step) {
        for (index = 0; index < state->registry.count; ++index) {
            Territory *territory = &state->registry.items[index];
            int64_t gain;
            if (strcmp(territory->owner, "PLAYER") != 0) continue;
            gain = territory->resource * 2;
            income += gain;
            state->gold += gain;
            territory->troops += 1;
            if (territory->troops > dom_capacity(territory)) {
                territory->troops = dom_capacity(territory);
            }
        }
        state->turn += 1;
    }
    snprintf(line, sizeof line,
             "OK TICK turns=%" PRId64 " income=%" PRId64 " gold=%" PRId64
             " turn=%" PRId64 " troops=%" PRId64,
             turns, income, state->gold, state->turn,
             reg_total_troops(&state->registry));
    op_set_ok(out, line);
}

void ops_rollback(GameState *state, Journal *journal, const Command *cmd, OpResult *out)
{
    char code[32];
    char line[OUT_CAP];
    int64_t steps = 0;
    GameState snapshot;
    if (!state->initialized) {
        op_set_err(out, "NOT_INIT");
        return;
    }
    if (!lex_int(cmd, "steps", 1, 64, &steps, code, sizeof code)) {
        op_set_err(out, code);
        return;
    }
    if (!jrn_rollback(journal, steps, &snapshot)) {
        op_set_err(out, "NO_HISTORY");
        return;
    }
    *state = snapshot;
    snprintf(line, sizeof line,
             "OK ROLLBACK steps=%" PRId64 " turn=%" PRId64 " gold=%" PRId64
             " journal=%d",
             steps, state->turn, state->gold, journal->count);
    op_set_ok(out, line);
}

void ops_inspect(GameState *state, Journal *journal, const Command *cmd, OpResult *out)
{
    char code[32];
    char tid[8];
    char line[OUT_CAP];
    const Territory *target;
    (void)journal;
    if (!state->initialized) {
        op_set_err(out, "NOT_INIT");
        return;
    }
    if (lex_id(cmd, "territory", tid, sizeof tid, code, sizeof code) == NULL) {
        op_set_err(out, code);
        return;
    }
    target = reg_find_const(&state->registry, tid);
    if (target == NULL) {
        op_set_err(out, "NOT_FOUND");
        return;
    }
    met_render_territory(target, line, sizeof line);
    op_set_ok(out, line);
}
