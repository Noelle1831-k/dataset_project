#include "common.h"

bool dom_valid_id(const char *id) {
    int length = (int)strlen(id);
    int index;
    if (length < 2 || length > 12) return false;
    for (index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)id[index];
        if (!(islower(ch) || isdigit(ch) || id[index] == '_')) return false;
    }
    return true;
}

bool dom_weapon(const char *name, int *range, int *damage) {
    if (strcmp(name, "pistol") == 0) {
        *range = 20; *damage = 18; return true;
    }
    if (strcmp(name, "smg") == 0) {
        *range = 30; *damage = 14; return true;
    }
    if (strcmp(name, "rifle") == 0) {
        *range = 60; *damage = 26; return true;
    }
    if (strcmp(name, "sniper") == 0) {
        *range = 100; *damage = 40; return true;
    }
    return false;
}

bool dom_valid_team(const char *name) {
    return strcmp(name, "alpha") == 0 || strcmp(name, "beta") == 0 ||
           strcmp(name, "solo") == 0;
}

bool dom_alive(const Player *player) {
    return player->hp > 0;
}

const char *dom_status(const Player *player) {
    return dom_alive(player) ? "alive" : "dead";
}

bool dom_in_zone(const Player *player, int64_t radius) {
    return player->x * player->x + player->y * player->y <= radius * radius;
}

int64_t dom_score(const Player *player, int64_t radius) {
    int64_t bonus = dom_in_zone(player, radius) ? 40 : 0;
    return player->kills * 100 + player->hp * 2 + player->armor * 3 +
           player->kits * 5 + bonus;
}

int64_t dom_distance(const Player *left, const Player *right) {
    int64_t dx = left->x - right->x;
    int64_t dy = left->y - right->y;
    return (dx < 0 ? -dx : dx) + (dy < 0 ? -dy : dy);
}

StatusCode dom_build_player(const Command *command, int64_t size, Player *player) {
    const char *id;
    const char *weapon;
    const char *team;
    int weaponRange;
    int weaponDamage;
    int64_t hp, armor, kits, x, y;
    StatusCode status;
    status = lex_text(command, "id", true, NULL, &id);
    if (status != ST_OK || !dom_valid_id(id)) return ST_BAD_ARG;
    status = lex_int(command, "hp", false, 100, &hp);
    if (status != ST_OK) return status;
    status = lex_int(command, "armor", false, 0, &armor);
    if (status != ST_OK) return status;
    status = lex_int(command, "kits", false, 1, &kits);
    if (status != ST_OK) return status;
    status = lex_int(command, "x", false, 0, &x);
    if (status != ST_OK) return status;
    status = lex_int(command, "y", false, 0, &y);
    if (status != ST_OK) return status;
    status = lex_text(command, "weapon", false, "pistol", &weapon);
    if (status != ST_OK) return status;
    status = lex_text(command, "team", false, "solo", &team);
    if (status != ST_OK) return status;
    if (hp < 1 || hp > 150 || armor < 0 || armor > 100) return ST_BAD_ARG;
    if (kits < 0 || kits > 10 || llabs(x) > size || llabs(y) > size) return ST_BAD_ARG;
    if (!dom_weapon(weapon, &weaponRange, &weaponDamage) || !dom_valid_team(team)) {
        return ST_BAD_ARG;
    }
    memset(player, 0, sizeof(*player));
    strncpy(player->id, id, ID_MAX - 1);
    strncpy(player->team, team, TEAM_MAX - 1);
    strncpy(player->weapon, weapon, WEAPON_MAX - 1);
    player->hp = hp;
    player->armor = armor;
    player->x = x;
    player->y = y;
    player->kits = kits;
    return ST_OK;
}
