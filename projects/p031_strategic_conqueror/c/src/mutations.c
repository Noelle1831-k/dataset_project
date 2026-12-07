#include "app.h"

void do_init(World *w, History *h, Tokens *t, char *out) {
    if (t->n == 1) {
        history_push(h, "RESET", w);
        w_reset(w);
        strcpy(out, "OK RESET");
        return;
    }
    if (t->n != 6) {
        strcpy(out, "ERR ARGS");
        return;
    }
    ParseInt troops = parse_nonneg(t->tok[4]);
    ParseInt gold = parse_nonneg(t->tok[5]);
    if (!troops.ok || !gold.ok) {
        strcpy(out, "ERR RANGE");
        return;
    }
    if (!is_terrain(t->tok[3])) {
        strcpy(out, "ERR TERRAIN");
        return;
    }
    if (w_find(w, t->tok[1]) != NULL) {
        strcpy(out, "ERR DUP_ID");
        return;
    }
    if (w->count >= MAX_TERRITORIES) {
        strcpy(out, "ERR CAPACITY");
        return;
    }
    history_push(h, "INIT", w);
    w->turn += 1;
    Territory rec = make_record(t->tok[2], t->tok[3], troops.value, gold.value, w->turn);
    strncpy(rec.id, t->tok[1], NAME_LEN - 1);
    w_put(w, &rec);
    snprintf(out, OUT_LEN, "OK INIT %s", t->tok[1]);
}

void do_recruit(World *w, History *h, Tokens *t, char *out) {
    if (t->n != 3) {
        strcpy(out, "ERR ARGS");
        return;
    }
    ParseInt count = parse_nonneg(t->tok[2]);
    if (!count.ok || count.value <= 0) {
        strcpy(out, "ERR RANGE");
        return;
    }
    Territory *rec = w_find(w, t->tok[1]);
    if (rec == NULL) {
        strcpy(out, "ERR NO_ID");
        return;
    }
    int cost = count.value * 2;
    if (rec->gold < cost) {
        strcpy(out, "ERR GOLD");
        return;
    }
    history_push(h, "RECRUIT", w);
    w->turn += 1;
    rec->gold -= cost;
    rec->troops += count.value;
    recompute_power(rec);
    rec->turn = w->turn;
    snprintf(out, OUT_LEN, "OK RECRUIT %s %d", t->tok[1], rec->troops);
}

void do_move(World *w, History *h, Tokens *t, char *out) {
    if (t->n != 4) {
        strcpy(out, "ERR ARGS");
        return;
    }
    ParseInt count = parse_nonneg(t->tok[3]);
    if (!count.ok || count.value <= 0) {
        strcpy(out, "ERR RANGE");
        return;
    }
    if (strcmp(t->tok[1], t->tok[2]) == 0) {
        strcpy(out, "ERR SAME");
        return;
    }
    Territory *src = w_find(w, t->tok[1]);
    Territory *dst = w_find(w, t->tok[2]);
    if (src == NULL || dst == NULL) {
        strcpy(out, "ERR NO_ID");
        return;
    }
    if (strcmp(src->owner, dst->owner) != 0) {
        strcpy(out, "ERR OWNER");
        return;
    }
    if (src->troops < count.value) {
        strcpy(out, "ERR TROOPS");
        return;
    }
    int cost = count.value * terrain_cost(dst->terrain);
    if (src->gold < cost) {
        strcpy(out, "ERR GOLD");
        return;
    }
    history_push(h, "MOVE", w);
    w->turn += 1;
    src->troops -= count.value;
    src->gold -= cost;
    dst->troops += count.value;
    recompute_power(src);
    recompute_power(dst);
    src->turn = w->turn;
    dst->turn = w->turn;
    snprintf(out, OUT_LEN, "OK MOVE %s %s %d", t->tok[1], t->tok[2], src->troops);
}

void do_attack(World *w, History *h, Tokens *t, char *out) {
    if (t->n != 5) {
        strcpy(out, "ERR ARGS");
        return;
    }
    ParseInt count = parse_nonneg(t->tok[3]);
    if (!count.ok || count.value <= 0) {
        strcpy(out, "ERR RANGE");
        return;
    }
    if (!is_unit(t->tok[4])) {
        strcpy(out, "ERR UNIT");
        return;
    }
    Territory *src = w_find(w, t->tok[1]);
    Territory *dst = w_find(w, t->tok[2]);
    if (src == NULL || dst == NULL) {
        strcpy(out, "ERR NO_ID");
        return;
    }
    if (strcmp(t->tok[1], t->tok[2]) == 0 || strcmp(src->owner, dst->owner) == 0) {
        strcpy(out, "ERR OWNER");
        return;
    }
    if (src->troops < count.value) {
        strcpy(out, "ERR TROOPS");
        return;
    }
    int attack_eff = (count.value * unit_mul(t->tok[4])) / 100;
    int defend_eff = (dst->troops * terrain_mul(dst->terrain)) / 100;
    if (attack_eff <= 0) {
        attack_eff = 1;
    }
    history_push(h, "ATTACK", w);
    w->turn += 1;
    const char *result = "LOSS";
    if (attack_eff > defend_eff) {
        result = "WIN";
        int plunder = dst->gold / 2;
        dst->gold -= plunder;
        strncpy(dst->owner, src->owner, NAME_LEN - 1);
        dst->troops = attack_eff - defend_eff;
        src->troops -= count.value;
        src->gold += plunder;
    } else {
        int losses = attack_eff / 2;
        if (losses > dst->troops) {
            losses = dst->troops;
        }
        dst->troops -= losses;
        src->troops -= count.value;
    }
    recompute_power(src);
    recompute_power(dst);
    src->turn = w->turn;
    dst->turn = w->turn;
    snprintf(out, OUT_LEN, "OK ATTACK %s %s %d", result, t->tok[2], dst->troops);
}
