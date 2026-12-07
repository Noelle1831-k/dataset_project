#include "app.h"

static const char *const RIFLES[] = {"M24", "AWM", "SR25"};
static const char *const APPROACHES[] = {"STEALTH", "ASSAULT"};

void mutations_cmd_init(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out) {
    if (count != 4) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    if (!parser_is_mission(toks[1])) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    int diff = 0;
    int limit = 0;
    bool ok_diff = parser_parse_range(toks[2], 1, 5, &diff);
    bool ok_limit = parser_parse_range(toks[3], 1, 10000, &limit);
    if (!ok_diff || !ok_limit) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    store_new_state(state);
    snprintf(state->mission, sizeof(state->mission), "%s", toks[1]);
    state->difficulty = diff;
    state->tick_limit = limit;
    snprintf(state->status, sizeof(state->status), "%s", "ACTIVE");
    char line[OUT_LINE];
    snprintf(line, sizeof(line), "OK INIT %s %d %d", toks[1], diff, limit);
    out_add(out, line);
}

void mutations_cmd_recruit(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out) {
    if (strcmp(state->status, "IDLE") == 0) {
        out_add(out, "ERR STATE");
        return;
    }
    if (count != 6) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    if (!parser_is_ident(toks[1]) || !parser_in_set(toks[3], RIFLES, 3)) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    int skill = 0;
    int px = 0;
    int py = 0;
    bool ok_skill = parser_parse_range(toks[2], 1, 100, &skill);
    bool ok_x = parser_parse_range(toks[4], 0, 999, &px);
    bool ok_y = parser_parse_range(toks[5], 0, 999, &py);
    if (!ok_skill || !ok_x || !ok_y) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    if (store_find_sniper(state, toks[1]) != NULL) {
        out_add(out, "ERR DUP");
        return;
    }
    Sniper rec;
    store_make_sniper(&rec, toks[1], skill, toks[3], px, py);
    if (!store_add_sniper(state, &rec)) {
        out_add(out, "ERR LIMIT");
        return;
    }
    char line[OUT_LINE];
    snprintf(line, sizeof(line), "OK RECRUIT %s %s", toks[1], toks[3]);
    out_add(out, line);
}

void mutations_cmd_target(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out) {
    if (strcmp(state->status, "IDLE") == 0) {
        out_add(out, "ERR STATE");
        return;
    }
    if (count != 6) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    if (!parser_is_ident(toks[1])) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    int px = 0;
    int py = 0;
    int value = 0;
    int armor = 0;
    bool ok_x = parser_parse_range(toks[2], 0, 999, &px);
    bool ok_y = parser_parse_range(toks[3], 0, 999, &py);
    bool ok_v = parser_parse_range(toks[4], 1, 10000, &value);
    bool ok_a = parser_parse_range(toks[5], 0, 100, &armor);
    if (!ok_x || !ok_y || !ok_v || !ok_a) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    if (store_find_target(state, toks[1]) != NULL) {
        out_add(out, "ERR DUP");
        return;
    }
    Target rec;
    store_make_target(&rec, toks[1], px, py, value, armor);
    if (!store_add_target(state, &rec)) {
        out_add(out, "ERR LIMIT");
        return;
    }
    char line[OUT_LINE];
    snprintf(line, sizeof(line), "OK TARGET %s", toks[1]);
    out_add(out, line);
}

int mutations_distance(const Sniper *sniper, const Target *target) {
    int dx = sniper->x - target->x;
    if (dx < 0) {
        dx = -dx;
    }
    int dy = sniper->y - target->y;
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

int mutations_prep(const Sniper *sniper, const Target *target, const char *approach) {
    int prep = store_rifle_prep(sniper->rifle);
    if (strcmp(approach, "STEALTH") == 0) {
        prep += 1;
    }
    prep += mutations_distance(sniper, target) / 200;
    if (prep > 9) {
        prep = 9;
    }
    return prep;
}

void mutations_cmd_plan(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out) {
    if (strcmp(state->status, "ACTIVE") != 0) {
        out_add(out, "ERR STATE");
        return;
    }
    if (count != 4) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    if (!parser_in_set(toks[3], APPROACHES, 2)) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    Sniper *sniper = store_find_sniper(state, toks[1]);
    Target *target = store_find_target(state, toks[2]);
    if (sniper == NULL || target == NULL) {
        out_add(out, "ERR NOTFOUND");
        return;
    }
    if (strcmp(target->state, "ACTIVE") != 0 || strcmp(sniper->status, "READY") != 0) {
        out_add(out, "ERR STATE");
        return;
    }
    if (sniper->ammo <= 0) {
        out_add(out, "ERR NO_AMMO");
        return;
    }
    int prep = mutations_prep(sniper, target, toks[3]);
    sniper->planned = true;
    snprintf(sniper->target, sizeof(sniper->target), "%s", target->id);
    snprintf(sniper->approach, sizeof(sniper->approach), "%s", toks[3]);
    sniper->prep = prep;
    sniper->prep0 = prep;
    char line[OUT_LINE];
    snprintf(line, sizeof(line), "OK PLAN %s %s %d", sniper->id, target->id, prep);
    out_add(out, line);
}

void mutations_clear_plans(State *state) {
    int i = 0;
    while (i < state->sniper_count) {
        Sniper *s = &state->snipers[i];
        s->planned = false;
        snprintf(s->target, sizeof(s->target), "%s", "");
        snprintf(s->approach, sizeof(s->approach), "%s", "");
        s->prep = 0;
        s->prep0 = 0;
        i += 1;
    }
}

static void fail_mission(State *state, Out *out) {
    snprintf(state->status, sizeof(state->status), "%s", "FAILED");
    mutations_clear_plans(state);
    int i = 0;
    while (i < state->target_count) {
        if (strcmp(state->targets[i].state, "ACTIVE") == 0) {
            snprintf(state->targets[i].state, sizeof(state->targets[i].state), "%s", "ESCAPED");
        }
        i += 1;
    }
    out_add(out, "STATUS FAILED");
}

static void resolve_shot(State *state, Sniper *sniper, Out *out) {
    Target *target = store_find_target(state, sniper->target);
    if (target == NULL || strcmp(target->state, "ACTIVE") != 0) {
        sniper->planned = false;
        return;
    }
    int dist = mutations_distance(sniper, target);
    int bonus = strcmp(sniper->approach, "STEALTH") == 0 ? 12 : -8;
    int acc = sniper->skill * 3 + store_rifle_acc(sniper->rifle) + bonus;
    acc = acc - dist / 40 - target->armor;
    int need = 120 + state->difficulty * 8;
    sniper->ammo -= 1;
    char line[OUT_LINE];
    if (acc >= need) {
        int points = target->value;
        if (strcmp(sniper->approach, "STEALTH") == 0) {
            points += target->value / 4;
        }
        if (sniper->prep0 <= 2) {
            points += 50;
        }
        sniper->kills += 1;
        sniper->score += points;
        snprintf(target->state, sizeof(target->state), "%s", "ELIMINATED");
        sniper->planned = false;
        snprintf(line, sizeof(line), "SHOT %s %s HIT %d", sniper->id, target->id, points);
        out_add(out, line);
        return;
    }
    sniper->misses += 1;
    sniper->planned = false;
    snprintf(line, sizeof(line), "SHOT %s %s MISS %d %d", sniper->id, target->id, acc, need);
    out_add(out, line);
    int gain = strcmp(sniper->approach, "ASSAULT") == 0 ? 3 : 1;
    state->alert += gain;
    snprintf(line, sizeof(line), "ALERT %d", state->alert);
    out_add(out, line);
    if (state->alert >= ALERT_LIMIT) {
        fail_mission(state, out);
    }
}

static void check_mission(State *state, Out *out) {
    if (strcmp(state->status, "ACTIVE") != 0) {
        return;
    }
    if (store_count_targets(state, "ACTIVE") == 0) {
        snprintf(state->status, sizeof(state->status), "%s", "CLEARED");
        mutations_clear_plans(state);
        out_add(out, "STATUS CLEARED");
        return;
    }
    if (state->tick >= state->tick_limit) {
        snprintf(state->status, sizeof(state->status), "%s", "TIMEOUT");
        mutations_clear_plans(state);
        int i = 0;
        while (i < state->target_count) {
            if (strcmp(state->targets[i].state, "ACTIVE") == 0) {
                snprintf(state->targets[i].state, sizeof(state->targets[i].state), "%s", "ESCAPED");
            }
            i += 1;
        }
        out_add(out, "STATUS TIMEOUT");
    }
}

void mutations_cmd_step(State *state, char toks[MAX_TOKENS][TOKEN_MAX], int count, Out *out) {
    if (strcmp(state->status, "IDLE") == 0) {
        out_add(out, "ERR STATE");
        return;
    }
    if (count != 2) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int ticks = 0;
    if (!parser_parse_range(toks[1], 1, 100, &ticks)) {
        out_add(out, "ERR DOMAIN");
        return;
    }
    if (strcmp(state->status, "ACTIVE") != 0) {
        out_add(out, "ERR STATE");
        return;
    }
    int i = 0;
    while (i < ticks && strcmp(state->status, "ACTIVE") == 0) {
        state->tick += 1;
        int j = 0;
        while (j < state->sniper_count) {
            Sniper *s = &state->snipers[j];
            j += 1;
            if (!s->planned || strcmp(s->status, "READY") != 0) {
                continue;
            }
            s->prep -= 1;
            if (s->prep > 0) {
                continue;
            }
            resolve_shot(state, s, out);
        }
        check_mission(state, out);
        i += 1;
    }
    char line[OUT_LINE];
    snprintf(line, sizeof(line), "OK STEP %d tick %d", ticks, state->tick);
    out_add(out, line);
}
