#include "app.h"

const char *spawn_enemy(Game *game, const Tokens *tokens) {
    if (tokens->count != 5) {
        return "ARG";
    }
    if (game->hp <= 0) {
        return "DEAD";
    }
    const char *eid = tokens->items[1];
    const char *etype = tokens->items[2];
    if (!valid_id(eid)) {
        return "ARG";
    }
    if (!is_known_type(etype)) {
        return "TYPE";
    }
    int hp = 0;
    int atk = 0;
    if (!parse_int(tokens->items[3], &hp)) {
        return "ARG";
    }
    if (!in_range(hp, 1, 10000)) {
        return "RANGE";
    }
    if (!parse_int(tokens->items[4], &atk)) {
        return "ARG";
    }
    if (!in_range(atk, 0, 1000)) {
        return "RANGE";
    }
    if (find_index(game, eid) >= 0) {
        return "ID";
    }
    if (game->enemy_count >= MAX_ENEMIES) {
        return "FULL";
    }
    Enemy unit;
    memset(&unit, 0, sizeof(unit));
    strcpy(unit.id, eid);
    strcpy(unit.type, etype);
    unit.hp = hp;
    unit.max_hp = hp;
    unit.atk = atk;
    unit.wave = game->wave;
    add_enemy(game, &unit);
    printf("OK SPAWN id=%s wave=%d hp=%d atk=%d\n", eid, game->wave, hp, atk);
    return NULL;
}

const char *strike_enemy(Game *game, const Tokens *tokens) {
    if (tokens->count != 3) {
        return "ARG";
    }
    if (game->hp <= 0) {
        return "DEAD";
    }
    const char *eid = tokens->items[1];
    if (!valid_id(eid)) {
        return "ARG";
    }
    int power = 0;
    if (!parse_int(tokens->items[2], &power)) {
        return "ARG";
    }
    if (!in_range(power, 1, 10000)) {
        return "RANGE";
    }
    Enemy *enemy = find_enemy(game, eid);
    if (enemy == NULL) {
        return "NOTFOUND";
    }
    int dmg = power + game->atk;
    enemy->hp = enemy->hp - dmg;
    int killed = 0;
    int left = enemy->hp;
    if (enemy->hp <= 0) {
        killed = 1;
        left = 0;
        int bounty = type_base(enemy->type) + enemy->max_hp / 5;
        game->score = game->score + bounty;
        game->coins = game->coins + bounty;
        remove_enemy_at(game, find_index(game, eid));
    } else {
        game->hp = game->hp - enemy->atk;
        if (game->hp < 0) {
            game->hp = 0;
        }
    }
    printf("OK STRIKE id=%s dmg=%d left=%d killed=%d hp=%d score=%d coins=%d\n",
           eid, dmg, left, killed, game->hp, game->score, game->coins);
    return NULL;
}

const char *upgrade_weapon(Game *game, const Tokens *tokens) {
    if (tokens->count != 3) {
        return "ARG";
    }
    if (game->hp <= 0) {
        return "DEAD";
    }
    const char *weapon = tokens->items[1];
    int slot = weapon_index(weapon);
    if (slot < 0) {
        return "WEAPON";
    }
    int level = 0;
    if (!parse_int(tokens->items[2], &level)) {
        return "ARG";
    }
    if (!in_range(level, 1, MAX_LEVEL)) {
        return "RANGE";
    }
    int current = game->weapons[slot];
    if (level != current + 1) {
        return "LEVEL";
    }
    int cost = 40 * level;
    if (game->coins < cost) {
        return "COINS";
    }
    game->coins = game->coins - cost;
    game->weapons[slot] = level;
    game->atk = game->atk + 3;
    printf("OK UPGRADE weapon=%s level=%d atk=%d coins=%d\n",
           weapon, level, game->atk, game->coins);
    return NULL;
}

const char *advance_wave(Game *game, const Tokens *tokens) {
    if (tokens->count != 1) {
        return "ARG";
    }
    if (game->hp <= 0) {
        return "DEAD";
    }
    if (game->wave >= game->max_waves) {
        return "MAXWAVE";
    }
    int engaged = game->enemy_count;
    int dmg = 0;
    for (int i = 0; i < game->enemy_count; ++i) {
        dmg = dmg + game->enemies[i].atk;
    }
    game->hp = game->hp - dmg;
    if (game->hp < 0) {
        game->hp = 0;
    }
    game->wave = game->wave + 1;
    printf("OK WAVE wave=%d engaged=%d dmg=%d hp=%d score=%d coins=%d\n",
           game->wave, engaged, dmg, game->hp, game->score, game->coins);
    return NULL;
}
