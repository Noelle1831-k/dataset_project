#include "app.h"

static void set_error(char *out, const char *code) {
    snprintf(out, OUT_SIZE, "%s", code);
}

void cmd_add(Game *game, History *history, char tokens[][MAX_TOKEN], int count, char *out) {
    int ident = 0;
    int hp = 0;
    int ammo = 0;
    int power = 0;
    char role[12];
    if (!game->active) {
        set_error(out, "ERR NO_INIT");
        return;
    }
    if (count != 6) {
        set_error(out, "ERR ARGS");
        return;
    }
    if (!parse_bounded(tokens[1], 1, 9999, &ident)) {
        set_error(out, "ERR ARGS");
        return;
    }
    int role_ok = parse_role(tokens[2], role);
    if (!parse_bounded(tokens[3], 1, 500, &hp) || !parse_bounded(tokens[4], 0, 50, &ammo)
        || !parse_bounded(tokens[5], 0, 100, &power)) {
        set_error(out, "ERR ARGS");
        return;
    }
    if (!role_ok) {
        set_error(out, "ERR DOMAIN");
        return;
    }
    if (game_find(game, ident) != NULL) {
        set_error(out, "ERR DUP_ID");
        return;
    }
    if (game_count(game) >= game->capacity) {
        set_error(out, "ERR CAPACITY");
        return;
    }
    history_push(history, game, "ADD");
    game_insert(game, ident, role, hp, ammo, power);
    snprintf(out, OUT_SIZE, "OK ADD %d", ident);
}

void cmd_train(Game *game, History *history, char tokens[][MAX_TOKEN], int count, char *out) {
    int ident = 0;
    int power_delta = 0;
    int ammo_delta = 0;
    if (!game->active) {
        set_error(out, "ERR NO_INIT");
        return;
    }
    if (count != 4) {
        set_error(out, "ERR ARGS");
        return;
    }
    if (!parse_bounded(tokens[1], 1, 9999, &ident) || !parse_bounded(tokens[2], -100, 100, &power_delta)
        || !parse_bounded(tokens[3], -100, 100, &ammo_delta)) {
        set_error(out, "ERR ARGS");
        return;
    }
    Fighter *fighter = game_find(game, ident);
    if (fighter == NULL) {
        set_error(out, "ERR NOT_FOUND");
        return;
    }
    history_push(history, game, "TRAIN");
    fighter->power += power_delta;
    if (fighter->power > 100) {
        fighter->power = 100;
    } else if (fighter->power < 0) {
        fighter->power = 0;
    }
    fighter->ammo += ammo_delta;
    if (fighter->ammo > 50) {
        fighter->ammo = 50;
    } else if (fighter->ammo < 0) {
        fighter->ammo = 0;
    }
    snprintf(out, OUT_SIZE, "OK TRAIN %d %d %d", ident, fighter->power, fighter->ammo);
}

void cmd_shoot(Game *game, History *history, char tokens[][MAX_TOKEN], int count, char *out) {
    int attacker_id = 0;
    int target_id = 0;
    int distance = 0;
    char weapon[12];
    if (!game->active) {
        set_error(out, "ERR NO_INIT");
        return;
    }
    if (count != 5) {
        set_error(out, "ERR ARGS");
        return;
    }
    if (!parse_bounded(tokens[1], 1, 9999, &attacker_id) || !parse_bounded(tokens[2], 1, 9999, &target_id)) {
        set_error(out, "ERR ARGS");
        return;
    }
    if (!parse_weapon(tokens[3], weapon) || !parse_bounded(tokens[4], 1, 40, &distance)) {
        set_error(out, "ERR DOMAIN");
        return;
    }
    if (attacker_id == target_id) {
        set_error(out, "ERR TARGET");
        return;
    }
    Fighter *attacker = game_find(game, attacker_id);
    Fighter *target = game_find(game, target_id);
    if (attacker == NULL || target == NULL) {
        set_error(out, "ERR NOT_FOUND");
        return;
    }
    if (strcmp(attacker->role, "CIVILIAN") == 0) {
        set_error(out, "ERR ROLE");
        return;
    }
    WeaponSpec spec = weapon_stats(weapon);
    if (attacker->ammo < spec.cost) {
        set_error(out, "ERR AMMO");
        return;
    }

    history_push(history, game, "SHOOT");
    int old_ammo = attacker->ammo;
    int old_power = attacker->power;
    attacker->ammo -= spec.cost;
    int attack = old_power * 4 + old_ammo * 3 + spec.accuracy_bonus;
    int defense = target->power * 2 + distance * 9 + target->hp / 12;
    bool in_range = distance >= spec.min_range && distance <= spec.max_range;
    bool is_hit = in_range && attack >= defense;
    game->shots += 1;

    if (!is_hit) {
        game->misses += 1;
        snprintf(out, OUT_SIZE, "SHOT %d %d %s MISS 0 %d %d", attacker_id, target_id, weapon, target->hp, attacker->score);
        return;
    }

    game->hits += 1;
    int mode_bonus = strcmp(game->mode, "DUEL") == 0 ? 3 : 0;
    int damage = spec.base_damage + old_power / 2 + old_ammo / 4 - distance / 2 - target->power / 6 + mode_bonus;
    if (damage < 1) {
        damage = 1;
    }
    target->hp -= damage;
    bool killed = target->hp <= 0;
    int target_hp = target->hp;
    if (target_hp < 0) {
        target_hp = 0;
    }
    char target_role[12];
    char attacker_role[12];
    strcpy(target_role, target->role);
    strcpy(attacker_role, attacker->role);
    if (killed) {
        game->kills += 1;
    }

    if (strcmp(target_role, "CIVILIAN") == 0) {
        game->civilian_hits += 1;
        attacker->score -= strcmp(game->mode, "DUEL") == 0 ? 20 : 30;
    } else if (strcmp(attacker_role, "COWBOY") == 0 && strcmp(target_role, "OUTLAW") == 0) {
        attacker->score += killed ? 25 : 5;
    } else if (strcmp(attacker_role, "OUTLAW") == 0 && strcmp(target_role, "COWBOY") == 0) {
        attacker->score += killed ? 20 : 4;
    } else if (strcmp(attacker_role, "COWBOY") == 0 && strcmp(target_role, "COWBOY") == 0 && killed) {
        attacker->score -= 10;
    } else if (strcmp(attacker_role, "OUTLAW") == 0 && strcmp(target_role, "OUTLAW") == 0 && killed) {
        attacker->score -= 5;
    }
    int final_score = attacker->score;
    if (killed) {
        game_remove(game, target_id);
    }
    snprintf(out, OUT_SIZE, "SHOT %d %d %s HIT %d %d %d", attacker_id, target_id, weapon, damage, target_hp, final_score);
}
