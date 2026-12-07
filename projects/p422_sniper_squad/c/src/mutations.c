/* State transitions: INIT, SPAWN and SHOT with invariant checks. */

#include "app.h"

void cmd_init(Game *game, const Toks *toks, Lines *out) {
    if (game->ready) {
        lines_err(out, "ALREADY_INIT");
        return;
    }
    if (toks->count != 4) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    if (!parse_name(toks->items[1])) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    int capacity = 0;
    int xp = 0;
    if (!parse_int(toks->items[2], &capacity) || !in_range(capacity, 1, MAX_CAP)) {
        lines_err(out, "RANGE");
        return;
    }
    if (!parse_int(toks->items[3], &xp) || !in_range(xp, 0, 100000)) {
        lines_err(out, "RANGE");
        return;
    }
    game->ready = true;
    snprintf(game->mission, MAX_TOKLEN, "%s", toks->items[1]);
    game->capacity = capacity;
    game->base_xp = xp;
    lines_add(out, "OK INIT %s cap=%d xp=%d", game->mission, capacity, xp);
}

void cmd_spawn(Game *game, const Toks *toks, Lines *out) {
    if (!game->ready) {
        lines_err(out, "NO_INIT");
        return;
    }
    if (toks->count != 6) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    int id = 0;
    int dist = 0;
    int priority = 0;
    int hp = 0;
    if (!parse_int(toks->items[1], &id) || !in_range(id, 1, MAX_TARGETS)) {
        lines_err(out, "BAD_ID");
        return;
    }
    if (!parse_name(toks->items[2])) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    if (!parse_int(toks->items[3], &dist) || !in_range(dist, 1, 5000)) {
        lines_err(out, "RANGE");
        return;
    }
    if (!parse_int(toks->items[4], &priority) || !in_range(priority, 1, 5)) {
        lines_err(out, "RANGE");
        return;
    }
    if (!parse_int(toks->items[5], &hp) || !in_range(hp, 1, 500)) {
        lines_err(out, "RANGE");
        return;
    }
    if (find_target(game, id) != NULL) {
        lines_err(out, "DUP_ID");
        return;
    }
    if (is_full(game)) {
        lines_err(out, "CAPACITY");
        return;
    }
    Target fresh;
    memset(&fresh, 0, sizeof(Target));
    fresh.id = id;
    snprintf(fresh.name, MAX_TOKLEN, "%s", toks->items[2]);
    fresh.dist = dist;
    fresh.priority = priority;
    fresh.hp = hp;
    fresh.max_hp = hp;
    if (!add_target(game, &fresh)) {
        lines_err(out, "CAPACITY");
        return;
    }
    push_spawn(game, id);
    lines_add(out, "OK SPAWN %d", id);
}

int shot_score(int dist, int priority, int acc, int rng, int wind) {
    int range_pen = 0;
    if (dist > rng) {
        range_pen = ((dist - rng) / 50) * 6;
    }
    int wind_pen = (wind < 0 ? -wind : wind) * 2;
    return acc - range_pen - wind_pen + priority * 4;
}

void cmd_shot(Game *game, const Toks *toks, Lines *out) {
    if (!game->ready) {
        lines_err(out, "NO_INIT");
        return;
    }
    if (toks->count != 4) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    int id = 0;
    int wind = 0;
    if (!parse_int(toks->items[1], &id) || !in_range(id, 1, MAX_TARGETS)) {
        lines_err(out, "BAD_ID");
        return;
    }
    Target *target = find_target(game, id);
    if (target == NULL) {
        lines_err(out, "NO_TARGET");
        return;
    }
    int ridx = rifle_index(toks->items[2]);
    if (ridx < 0) {
        lines_err(out, "BAD_RIFLE");
        return;
    }
    if (!parse_int(toks->items[3], &wind)) {
        lines_err(out, "BAD_ARGS");
        return;
    }
    if (!in_range(wind, -20, 20)) {
        lines_err(out, "RANGE");
        return;
    }
    if (target->hp <= 0) {
        lines_err(out, "DEAD_TARGET");
        return;
    }
    const Rifle *rifle = &RIFLES[ridx];
    int hit_score = shot_score(target->dist, target->priority, rifle->acc, rifle->rng, wind);
    push_shot(game, target);
    game->shots += 1;
    target->shots += 1;
    if (hit_score < HIT_THRESHOLD) {
        lines_add(out, "MISS %d score=%d", id, target->score);
        return;
    }
    game->hits += 1;
    target->hits += 1;
    int dmg = rifle->dmg + hit_score / 10;
    target->hp -= dmg;
    bool killed = false;
    if (target->hp <= 0) {
        target->hp = 0;
        killed = true;
        target->score += hit_score + KILL_BONUS;
        game->score += hit_score + KILL_BONUS;
    } else {
        target->score += hit_score;
        game->score += hit_score;
    }
    if (killed) {
        lines_add(out, "KILL %d dmg=%d score=%d bonus=%d", id, dmg, target->score, KILL_BONUS);
        return;
    }
    lines_add(out, "HIT %d dmg=%d hp=%d score=%d", id, dmg, target->hp, target->score);
}
