#include "app.h"

void cmd_init(Game *game, char **args, int argc, char *out, int cap)
{
    int hp = 0;
    int ammo = 0;
    if (argc != 2) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!parse_int(args[0], &hp) || !parse_int(args[1], &ammo)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (hp < 1 || hp > 1000) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (ammo < 0 || ammo > 500) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    state_reset(game, hp, ammo);
    snprintf(out, cap, "INIT %d %d", hp, ammo);
}

void cmd_spawn(Game *game, char **args, int argc, char *out, int cap)
{
    char eid[MAX_ID];
    int hp = 0;
    int armor = 0;
    int reward = 0;
    int index = 0;
    if (argc != 4) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!game->init) {
        snprintf(out, cap, "ERR NOINIT");
        return;
    }
    if (!parse_id(args[0], eid, MAX_ID)) {
        snprintf(out, cap, "ERR ID");
        return;
    }
    if (find_enemy(game, eid) >= 0) {
        snprintf(out, cap, "ERR DUP");
        return;
    }
    if (!parse_int(args[1], &hp) || !parse_int(args[2], &armor)
        || !parse_int(args[3], &reward)) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (hp < 1 || hp > 9999) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (armor < 0 || armor > 999) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (reward < 0 || reward > 9999) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    if (roster_size(game) >= MAX_ENEMIES) {
        snprintf(out, cap, "ERR CAP");
        return;
    }
    history_push(game);
    index = add_enemy(game, eid, hp, armor, reward);
    snprintf(out, cap, "SPAWN %s %d", eid, index + 1);
}

void cmd_fire(Game *game, char **args, int argc, char *out, int cap)
{
    int cost = 0;
    int base = 0;
    int index = 0;
    int damage = 0;
    int retaliation = 0;
    int bonus = 0;
    Enemy *target = NULL;
    if (argc != 2) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!game->init) {
        snprintf(out, cap, "ERR NOINIT");
        return;
    }
    if (game->hp <= 0) {
        snprintf(out, cap, "ERR DEAD");
        return;
    }
    if (!weapon_lookup(args[1], &cost, &base)) {
        snprintf(out, cap, "ERR WEAPON");
        return;
    }
    index = find_enemy(game, args[0]);
    if (index < 0) {
        snprintf(out, cap, "ERR NOENT");
        return;
    }
    target = &game->enemies[index];
    if (!target->alive) {
        snprintf(out, cap, "ERR DEADTARGET");
        return;
    }
    if (game->ammo < cost) {
        snprintf(out, cap, "ERR AMMO");
        return;
    }
    history_push(game);
    game->ammo -= cost;
    game->tick += 1;
    damage = base + game->power * 9 - target->armor;
    if (damage < 1) {
        damage = 1;
    }
    target->hp -= damage;
    if (target->hp <= 0) {
        target->hp = 0;
        target->alive = 0;
        game->kills += 1;
        game->combo += 1;
        if (game->combo > game->best) {
            game->best = game->combo;
        }
        bonus = target->reward + game->combo * 5;
        game->score += bonus;
        snprintf(out, cap, "HIT %s %d DOWN %d %d", args[0], damage, bonus, game->score);
        return;
    }
    game->combo = 0;
    retaliation = 3 + target->maxhp / 10 + target->armor / 4 - game->armor_rank * 3;
    if (retaliation > 0) {
        game->hp -= retaliation;
        if (game->hp < 0) {
            game->hp = 0;
        }
    }
    snprintf(out, cap, "HIT %s %d HP %d SELF %d",
             args[0], damage, target->hp, game->hp);
}

void cmd_move(Game *game, char **args, int argc, char *out, int cap)
{
    int delta = 0;
    int next_x = 0;
    if (argc != 1) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!game->init) {
        snprintf(out, cap, "ERR NOINIT");
        return;
    }
    if (game->hp <= 0) {
        snprintf(out, cap, "ERR DEAD");
        return;
    }
    if (!parse_int(args[0], &delta) || delta == 0) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (delta > 50 || delta < -50) {
        snprintf(out, cap, "ERR RANGE");
        return;
    }
    next_x = game->x + delta;
    if (next_x < -X_LIMIT || next_x > X_LIMIT) {
        snprintf(out, cap, "ERR BOUNDS");
        return;
    }
    history_push(game);
    game->x = next_x;
    game->tick += 1;
    snprintf(out, cap, "MOVE %d %d", next_x, game->tick);
}

void cmd_upgrade(Game *game, char **args, int argc, char *out, int cap)
{
    int ability = 0;
    int rank = 0;
    int cost = 0;
    if (argc != 1) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    if (!game->init) {
        snprintf(out, cap, "ERR NOINIT");
        return;
    }
    ability = ability_index(args[0]);
    if (ability < 0) {
        snprintf(out, cap, "ERR ABILITY");
        return;
    }
    if (ability == 0) {
        rank = game->power;
    } else if (ability == 1) {
        rank = game->armor_rank;
    } else {
        rank = game->ammo_up;
    }
    if (rank >= 3) {
        snprintf(out, cap, "ERR MAX");
        return;
    }
    cost = upgrade_cost(ability, rank);
    if (game->score < cost) {
        snprintf(out, cap, "ERR FUNDS");
        return;
    }
    history_push(game);
    game->score -= cost;
    if (ability == 0) {
        game->power += 1;
    } else if (ability == 1) {
        game->armor_rank += 1;
        game->maxhp += 20;
        game->hp += 20;
        if (game->hp > game->maxhp) {
            game->hp = game->maxhp;
        }
    } else {
        game->ammo_up += 1;
        game->ammo += 20;
    }
    game->tick += 1;
    snprintf(out, cap, "UPGRADE %s %d %d %d",
             args[0], rank + 1, cost, game->score);
}
