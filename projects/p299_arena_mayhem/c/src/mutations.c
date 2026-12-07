#include "app.h"

int do_add(Arena *arena, History *history, const Tokens *args, Result *res) {
    char fid[9];
    int x = 0;
    int y = 0;
    const char *err = require_arity(args, 3);
    if (err != NULL) {
        return result_error(res, err);
    }
    err = parse_id(args->items[0], fid);
    if (err != NULL) {
        return result_error(res, err);
    }
    if (arena_find(arena, fid) != NULL) {
        return result_error(res, "DUP");
    }
    if (arena->count >= MAX_FIGHTERS) {
        return result_error(res, "FULL");
    }
    err = parse_int_strict(args->items[1], &x);
    if (err == NULL) {
        err = parse_int_strict(args->items[2], &y);
    }
    if (err != NULL) {
        return result_error(res, err);
    }
    if (x < 0 || y < 0 || x >= arena->width || y >= arena->height) {
        return result_error(res, "RANGE");
    }
    history_push(history, arena);
    arena_add(arena, fid, x, y);
    res->count = 1;
    snprintf(res->lines[0], MAX_LINE, "OK ADD %s %d %d %d", fid, x, y, MAX_HP);
    return 1;
}

int do_move(Arena *arena, History *history, const Tokens *args, Result *res) {
    char fid[9];
    Fighter *fighter = NULL;
    int dx = 0;
    int dy = 0;
    int nx = 0;
    int ny = 0;
    const char *err = require_arity(args, 3);
    if (err != NULL) {
        return result_error(res, err);
    }
    err = parse_id(args->items[0], fid);
    if (err != NULL) {
        return result_error(res, err);
    }
    fighter = arena_find(arena, fid);
    if (fighter == NULL) {
        return result_error(res, "ID");
    }
    if (!fighter->alive) {
        return result_error(res, "DEAD");
    }
    err = parse_int_strict(args->items[1], &dx);
    if (err == NULL) {
        err = parse_int_strict(args->items[2], &dy);
    }
    if (err != NULL) {
        return result_error(res, err);
    }
    if (dx < -8 || dx > 8 || dy < -8 || dy > 8) {
        return result_error(res, "ARG");
    }
    nx = fighter->x + dx;
    ny = fighter->y + dy;
    if (nx < 0) {
        nx = 0;
    }
    if (ny < 0) {
        ny = 0;
    }
    if (nx >= arena->width) {
        nx = arena->width - 1;
    }
    if (ny >= arena->height) {
        ny = arena->height - 1;
    }
    history_push(history, arena);
    arena->tick += 1;
    arena->moves += 1;
    fighter->x = nx;
    fighter->y = ny;
    res->count = 1;
    snprintf(res->lines[0], MAX_LINE, "OK MOVE %s %d %d", fid, nx, ny);
    return 1;
}

int do_attack(Arena *arena, History *history, const Tokens *args, Result *res) {
    char aid[9];
    char tid[9];
    Fighter *attacker = NULL;
    Fighter *target = NULL;
    int dist = 0;
    int raw = 0;
    int absorbed = 0;
    int dealt = 0;
    const char *err = require_arity(args, 2);
    if (err != NULL) {
        return result_error(res, err);
    }
    err = parse_id(args->items[0], aid);
    if (err == NULL) {
        err = parse_id(args->items[1], tid);
    }
    if (err != NULL) {
        return result_error(res, err);
    }
    attacker = arena_find(arena, aid);
    if (attacker == NULL) {
        return result_error(res, "ID");
    }
    target = arena_find(arena, tid);
    if (target == NULL) {
        return result_error(res, "ID");
    }
    if (strcmp(aid, tid) == 0) {
        return result_error(res, "ARG");
    }
    if (!attacker->alive || !target->alive) {
        return result_error(res, "DEAD");
    }
    dist = manhattan(attacker->x, attacker->y, target->x, target->y);
    if (dist > weapon_range(attacker->weapon)) {
        return result_error(res, "RANGE");
    }
    raw = weapon_damage(attacker->weapon) + attacker->kills * 2;
    absorbed = target->armor / 3;
    if (absorbed > raw / 3) {
        absorbed = raw / 3;
    }
    dealt = raw - absorbed;
    history_push(history, arena);
    arena->tick += 1;
    arena->attacks += 1;
    arena->damage += dealt;
    target->armor -= absorbed;
    target->hp -= dealt;
    res->count = 1;
    if (target->hp <= 0) {
        target->hp = 0;
        target->alive = 0;
        attacker->kills += 1;
        arena->kills += 1;
    }
    snprintf(res->lines[0], MAX_LINE, "OK ATTACK %s %s %d %d", aid, tid, dealt, target->hp);
    if (!target->alive) {
        snprintf(res->lines[1], MAX_LINE, "ELIM %s %s", tid, aid);
        res->count = 2;
    }
    return 1;
}

int do_pickup(Arena *arena, History *history, const Tokens *args, Result *res) {
    char fid[9];
    const char *kind = NULL;
    Fighter *fighter = NULL;
    const char *err = require_arity(args, 2);
    if (err != NULL) {
        return result_error(res, err);
    }
    err = parse_id(args->items[0], fid);
    if (err != NULL) {
        return result_error(res, err);
    }
    kind = args->items[1];
    if (!is_weapon_name(kind) && strcmp(kind, "ARMOR") != 0 && strcmp(kind, "MEDKIT") != 0) {
        return result_error(res, "ARG");
    }
    fighter = arena_find(arena, fid);
    if (fighter == NULL) {
        return result_error(res, "ID");
    }
    if (!fighter->alive) {
        return result_error(res, "DEAD");
    }
    history_push(history, arena);
    arena->tick += 1;
    arena->pickups += 1;
    if (strcmp(kind, "ARMOR") == 0) {
        fighter->armor += 25;
        if (fighter->armor > MAX_ARMOR) {
            fighter->armor = MAX_ARMOR;
        }
    } else if (strcmp(kind, "MEDKIT") == 0) {
        fighter->hp += 30;
        if (fighter->hp > MAX_HP) {
            fighter->hp = MAX_HP;
        }
    } else {
        snprintf(fighter->weapon, sizeof(fighter->weapon), "%s", kind);
    }
    res->count = 1;
    snprintf(res->lines[0], MAX_LINE, "OK PICKUP %s %s %d %d %s",
             fid, kind, fighter->hp, fighter->armor, fighter->weapon);
    return 1;
}
