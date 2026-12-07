#include "app.h"

void mut_spawn(Store *s, History *h, char args[][TOKEN_MAX], int nargs, char *out) {
    long long hp = 0;
    long long stamina = 0;
    long long atk = 0;
    int duel = 0;
    int stance = 0;
    if (nargs != 6) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (!valid_id(args[0])) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (store_find(s, args[0]) != NULL) {
        strcpy(out, "ERR DUP_ID");
        return;
    }
    if (!parse_duel(args[1], s->duels, &duel)) {
        strcpy(out, "ERR NO_DUEL");
        return;
    }
    if (!parse_int(args[2], &hp) || !parse_int(args[3], &stamina) ||
        !parse_int(args[4], &atk)) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (hp < 1 || hp > MAX_HP || stamina < 1 || stamina > MAX_STAMINA ||
        atk < 1 || atk > MAX_ATK) {
        strcpy(out, "ERR RANGE");
        return;
    }
    stance = parse_stance(args[5]);
    if (stance < 0) {
        strcpy(out, "ERR STANCE");
        return;
    }
    if (s->count >= MAX_NINJAS) {
        strcpy(out, "ERR FULL");
        return;
    }
    hist_record(h, s);
    store_add(s, args[0], duel, (int)hp, (int)stamina, (int)atk, stance);
    snprintf(out, OUT_MAX, "OK SPAWN %s %d %d %d %s",
             args[0], (int)hp, (int)stamina, (int)atk, STANCE_NAMES[stance]);
}

void mut_move(Store *s, History *h, char args[][TOKEN_MAX], int nargs, char *out) {
    long long dx = 0;
    long long dy = 0;
    long long nx = 0;
    long long ny = 0;
    Ninja *n = NULL;
    if (nargs != 3) {
        strcpy(out, "ERR ARGS");
        return;
    }
    n = store_find(s, args[0]);
    if (n == NULL) {
        strcpy(out, "ERR NO_NINJA");
        return;
    }
    if (!parse_int(args[1], &dx) || !parse_int(args[2], &dy)) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (n->stamina < 3) {
        strcpy(out, "ERR STAMINA");
        return;
    }
    nx = n->x + dx;
    ny = n->y + dy;
    if (nx < 0 || nx >= GRID || ny < 0 || ny >= GRID) {
        strcpy(out, "ERR BOUNDS");
        return;
    }
    hist_record(h, s);
    n->x = (int)nx;
    n->y = (int)ny;
    n->stamina -= 3;
    snprintf(out, OUT_MAX, "OK MOVE %s %d %d %d", n->id, n->x, n->y, n->stamina);
}

void mut_strike(Store *s, History *h, char args[][TOKEN_MAX], int nargs, char *out) {
    Ninja *a = NULL;
    Ninja *t = NULL;
    long long power = 0;
    int bonus = 0;
    int dmg = 0;
    int applied = 0;
    int dist = 0;
    if (nargs != 3) {
        strcpy(out, "ERR ARGS");
        return;
    }
    a = store_find(s, args[0]);
    t = store_find(s, args[1]);
    if (a == NULL || t == NULL) {
        strcpy(out, "ERR NO_NINJA");
        return;
    }
    if (a == t) {
        strcpy(out, "ERR SELF");
        return;
    }
    if (a->hp <= 0 || t->hp <= 0) {
        strcpy(out, "ERR DOWN");
        return;
    }
    if (a->duel != t->duel) {
        strcpy(out, "ERR DUEL_MISMATCH");
        return;
    }
    if (!parse_int(args[2], &power)) {
        strcpy(out, "ERR ARGS");
        return;
    }
    if (power < 1 || power > 20) {
        strcpy(out, "ERR RANGE");
        return;
    }
    if (a->stamina < power) {
        strcpy(out, "ERR STAMINA");
        return;
    }
    bonus = STANCE_BONUS[a->stance];
    dist = abs(a->x - t->x);
    if (abs(a->y - t->y) > dist) {
        dist = abs(a->y - t->y);
    }
    dmg = (int)(power * a->atk / 10) + bonus;
    if (dist <= 1) {
        dmg = dmg * 2;
    }
    hist_record(h, s);
    applied = dmg;
    if (applied > t->hp) {
        applied = t->hp;
    }
    t->hp -= applied;
    a->stamina -= (int)power;
    t->stamina += 1;
    if (t->stamina > MAX_STAMINA) {
        t->stamina = MAX_STAMINA;
    }
    s->strikes += 1;
    s->dmg_sum += applied;
    snprintf(out, OUT_MAX, "OK STRIKE %s %s %d %d",
             a->id, t->id, applied, t->hp);
}

void mut_reset(Store *s, History *h, int nargs, char *out) {
    if (nargs != 0) {
        strcpy(out, "ERR ARGS");
        return;
    }
    hist_record(h, s);
    store_clear_ninjas(s);
    strcpy(out, "OK RESET");
}
