#include "app.h"

static int fail(char (*out)[LINE_LEN], const char *code) {
    fmt_line(out[0], "ERR %s", code);
    return 1;
}

int do_init(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    WordResult mode;
    ParseResult budget;
    (void)max_out;
    if (toks->count != 3) {
        return fail(out, "ARGS");
    }
    mode = parse_mode(toks->items[1]);
    if (!mode.ok) {
        return fail(out, "MODE");
    }
    budget = parse_int(toks->items[2], 1, 10000);
    if (!budget.ok) {
        return fail(out, "RANGE");
    }
    history_record(hist, st);
    store_reset(st);
    strcpy(st->mode, mode.value);
    st->budget = budget.value;
    fmt_line(out[0], "OK INIT %s %d", mode.value, budget.value);
    return 1;
}

int do_add(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    ParseResult fid;
    WordResult team;
    ParseResult hp;
    ParseResult atk;
    ParseResult armor;
    ParseResult speed;
    Fighter unit;
    (void)max_out;
    if (toks->count != 7) {
        return fail(out, "ARGS");
    }
    fid = parse_id(toks->items[1]);
    if (!fid.ok) {
        return fail(out, "RANGE");
    }
    team = parse_team(toks->items[2]);
    if (!team.ok) {
        return fail(out, "TEAM");
    }
    hp = parse_int(toks->items[3], 1, MAX_HP);
    atk = parse_int(toks->items[4], 0, 999);
    armor = parse_int(toks->items[5], 0, 999);
    speed = parse_int(toks->items[6], 1, 999);
    if (!hp.ok || !atk.ok || !armor.ok || !speed.ok) {
        return fail(out, "RANGE");
    }
    if (store_find(st, fid.value) != NULL) {
        return fail(out, "DUP_ID");
    }
    if (st->count >= CAPACITY) {
        return fail(out, "CAPACITY");
    }
    history_record(hist, st);
    unit.id = fid.value;
    strcpy(unit.team, team.value);
    unit.maxhp = hp.value;
    unit.hp = hp.value;
    unit.atk = atk.value;
    unit.armor = armor.value;
    unit.speed = speed.value;
    unit.zone = 1;
    unit.score = 0;
    unit.elims = 0;
    unit.guards = 0;
    store_append(st, &unit);
    fmt_line(out[0], "OK ADD %d", fid.value);
    return 1;
}

static int act_guard(ArenaState *st, History *hist, Fighter *unit, char (*out)[LINE_LEN]) {
    if (unit->hp <= 0) {
        return fail(out, "DEAD");
    }
    if (unit->guards != 0) {
        return fail(out, "ACTION");
    }
    history_record(hist, st);
    unit->guards = 1;
    unit->score += 5;
    fmt_line(out[0], "OK GUARD %d", unit->id);
    return 1;
}

static int act_move(ArenaState *st, History *hist, Fighter *unit, int zone, char (*out)[LINE_LEN]) {
    if (unit->hp <= 0) {
        return fail(out, "DEAD");
    }
    history_record(hist, st);
    if (unit->zone != zone) {
        unit->zone = zone;
        unit->score += 20;
    }
    fmt_line(out[0], "MOVE %d %d", unit->id, zone);
    return 1;
}

static int act_strike(ArenaState *st, History *hist, Fighter *unit, const char *target_text,
                      char (*out)[LINE_LEN]) {
    ParseResult tid;
    Fighter *target;
    int damage;
    if (unit->hp <= 0) {
        return fail(out, "DEAD");
    }
    tid = parse_id(target_text);
    if (!tid.ok) {
        return fail(out, "RANGE");
    }
    if (tid.value == unit->id) {
        return fail(out, "TARGET");
    }
    target = store_find(st, tid.value);
    if (target == NULL || target->hp <= 0) {
        return fail(out, "TARGET");
    }
    history_record(hist, st);
    damage = unit->atk + unit->speed / 4 - target->armor;
    if (damage < 1) {
        damage = 1;
    }
    if (target->guards != 0) {
        damage = damage / 2;
        if (damage < 1) {
            damage = 1;
        }
        target->guards = 0;
    }
    target->hp -= damage;
    if (target->hp < 0) {
        target->hp = 0;
    }
    st->total_dmg += damage;
    unit->score += damage;
    if (target->hp == 0) {
        unit->score += 100;
        unit->elims += 1;
    }
    fmt_line(out[0], "HIT %d %d %d %d", unit->id, target->id, damage, target->hp);
    return 1;
}

int do_act(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    ParseResult fid;
    Fighter *unit;
    char action[TOKEN_LEN];
    (void)max_out;
    if (toks->count < 3) {
        return fail(out, "ARGS");
    }
    fid = parse_id(toks->items[1]);
    if (!fid.ok) {
        return fail(out, "RANGE");
    }
    unit = store_find(st, fid.value);
    if (unit == NULL) {
        return fail(out, "NO_ID");
    }
    upper_word(action, sizeof(action), toks->items[2]);
    if (strcmp(action, "GUARD") == 0) {
        if (toks->count != 3) {
            return fail(out, "ARGS");
        }
        return act_guard(st, hist, unit, out);
    }
    if (strcmp(action, "MOVE") == 0) {
        ParseResult zone;
        if (toks->count != 4) {
            return fail(out, "ARGS");
        }
        zone = parse_int(toks->items[3], 1, FLAG_ZONE);
        if (!zone.ok) {
            return fail(out, "RANGE");
        }
        return act_move(st, hist, unit, zone.value, out);
    }
    if (strcmp(action, "STRIKE") == 0) {
        if (toks->count != 4) {
            return fail(out, "ARGS");
        }
        return act_strike(st, hist, unit, toks->items[3], out);
    }
    return fail(out, "ACTION");
}

int do_tick(ArenaState *st, History *hist, const Tokens *toks, char (*out)[LINE_LEN], int max_out) {
    int count = 1;
    int step;
    int used = 0;
    if (toks->count > 2) {
        return fail(out, "ARGS");
    }
    if (toks->count == 2) {
        ParseResult parsed = parse_int(toks->items[1], 1, 1000);
        if (!parsed.ok) {
            return fail(out, "RANGE");
        }
        count = parsed.value;
    }
    if (st->tick + count > st->budget) {
        return fail(out, "BUDGET");
    }
    history_record(hist, st);
    for (step = 0; step < count; step += 1) {
        int i;
        int holders = 0;
        int holder_id = 0;
        char holder_team[8];
        st->tick += 1;
        for (i = 0; i < st->count; i += 1) {
            Fighter *unit = &st->fighters[i];
            unit->guards = 0;
            if (unit->hp > 0 && unit->hp < unit->maxhp && st->tick % 3 == 0) {
                unit->hp += 1;
            }
        }
        st->flag = 0;
        if (strcmp(st->mode, "CTF") == 0) {
            for (i = 0; i < st->count; i += 1) {
                if (st->fighters[i].hp > 0 && st->fighters[i].zone == FLAG_ZONE) {
                    holders += 1;
                    holder_id = st->fighters[i].id;
                    strcpy(holder_team, st->fighters[i].team);
                }
            }
            if (holders == 1) {
                st->flag = holder_id;
                if (strcmp(holder_team, "RED") == 0) {
                    st->red_caps += 1;
                } else {
                    st->blue_caps += 1;
                }
                for (i = 0; i < st->count; i += 1) {
                    if (st->fighters[i].hp > 0
                        && strcmp(st->fighters[i].team, holder_team) == 0) {
                        st->fighters[i].score += 50;
                    }
                }
            }
        }
        if (used >= max_out) {
            break;
        }
        if (st->flag > 0) {
            fmt_line(out[used], "TICK %d %d %d %d", st->tick,
                     store_alive_count(st, "RED"), store_alive_count(st, "BLUE"), st->flag);
        } else {
            fmt_line(out[used], "TICK %d %d %d -", st->tick,
                     store_alive_count(st, "RED"), store_alive_count(st, "BLUE"));
        }
        used += 1;
    }
    return used;
}
