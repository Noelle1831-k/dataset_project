#include "app.h"

void recruit(Game *game, int tid, int units, char *out) {
    if (!valid_tid(game, tid)) {
        error_line("BAD_TERRITORY", out);
        return;
    }
    if (units <= 0 || units > 100000) {
        error_line("BAD_UNITS", out);
        return;
    }
    Territory *territory = &game->terr[tid - 1];
    if (territory->owner != 1) {
        error_line("NOT_OWNED", out);
        return;
    }
    int cost = units * RECRUIT_COST;
    if (cost > game->gold) {
        error_line("INSUFFICIENT_GOLD", out);
        return;
    }
    record(game, "RECRUIT");
    game->gold -= cost;
    territory->garrison += units;
    sprintf(out, "OK RECRUIT %d %d gold=%d", tid, units, game->gold);
}

void develop(Game *game, int tid, char *out) {
    if (!valid_tid(game, tid)) {
        error_line("BAD_TERRITORY", out);
        return;
    }
    Territory *territory = &game->terr[tid - 1];
    if (territory->owner != 1) {
        error_line("NOT_OWNED", out);
        return;
    }
    if (territory->level >= MAX_LEVEL) {
        error_line("MAX_LEVEL", out);
        return;
    }
    int cost = (territory->level + 1) * DEVELOP_BASE;
    if (cost > game->gold) {
        error_line("INSUFFICIENT_GOLD", out);
        return;
    }
    record(game, "DEVELOP");
    game->gold -= cost;
    territory->level += 1;
    territory->value += 10;
    sprintf(out, "OK DEVELOP %d level=%d gold=%d", tid, territory->level, game->gold);
}

void move_army(Game *game, int src, int dst, int units, char *out) {
    if (!valid_tid(game, src) || !valid_tid(game, dst)) {
        error_line("BAD_TERRITORY", out);
        return;
    }
    if (units <= 0 || units > 100000) {
        error_line("BAD_UNITS", out);
        return;
    }
    Territory *source = &game->terr[src - 1];
    Territory *target = &game->terr[dst - 1];
    if (source->owner != 1 || target->owner != 1) {
        error_line("NOT_OWNED", out);
        return;
    }
    if (!adjacent(game, src, dst)) {
        error_line("NOT_ADJACENT", out);
        return;
    }
    if (source->garrison < units) {
        error_line("INSUFFICIENT_UNITS", out);
        return;
    }
    record(game, "MOVE");
    source->garrison -= units;
    target->garrison += units;
    sprintf(out, "OK MOVE %d %d %d", src, dst, units);
}

void attack(Game *game, int src, int dst, int units, char *out) {
    if (!valid_tid(game, src) || !valid_tid(game, dst)) {
        error_line("BAD_TERRITORY", out);
        return;
    }
    if (units <= 0 || units > 100000) {
        error_line("BAD_UNITS", out);
        return;
    }
    Territory *source = &game->terr[src - 1];
    Territory *target = &game->terr[dst - 1];
    if (source->owner != 1) {
        error_line("NOT_OWNED", out);
        return;
    }
    if (!adjacent(game, src, dst)) {
        error_line("NOT_ADJACENT", out);
        return;
    }
    if (target->owner == 1) {
        error_line("ALREADY_OWNED", out);
        return;
    }
    if (source->garrison < units) {
        error_line("INSUFFICIENT_UNITS", out);
        return;
    }
    record(game, "ATTACK");
    source->garrison -= units;
    int defence = target->garrison * DEFENCE_POWER + FORTIFICATION;
    if (units * ATTACK_POWER >= defence) {
        int survivors = units - (defence + ATTACK_POWER - 1) / ATTACK_POWER;
        if (survivors < 0) {
            survivors = 0;
        }
        target->owner = 1;
        target->garrison = survivors;
        sprintf(out, "OK ATTACK %d CAPTURED garrison=%d gold=%d", dst, survivors, game->gold);
        return;
    }
    int dealt = (units * ATTACK_POWER) / DEFENCE_POWER;
    int remaining = target->garrison - dealt;
    if (remaining < 0) {
        remaining = 0;
    }
    target->garrison = remaining;
    sprintf(out, "OK ATTACK %d REPELLED lost=%d enemy=%d", dst, units, remaining);
}

void step(Game *game, char *out) {
    int income = income_of(game);
    record(game, "STEP");
    game->gold += income;
    for (int index = 0; index < game->n; index += 1) {
        if (game->terr[index].owner == 0) {
            game->terr[index].garrison += NEUTRAL_GROWTH;
        }
    }
    game->turn += 1;
    sprintf(out, "OK STEP turn=%d gold=%d income=%d", game->turn, game->gold, income);
}
