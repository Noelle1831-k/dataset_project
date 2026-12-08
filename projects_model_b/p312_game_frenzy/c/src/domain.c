#include "common.h"

void res_ok(Result *result, const char *line) {
    result->status = ST_OK;
    result->error = NULL;
    result->count = 0;
    snprintf(result->lines[result->count], MAX_TEXT, "%s", line);
    ++result->count;
}

void res_line(Result *result, const char *line) {
    if (result->count >= MAX_RESULT_LINES) {
        return;
    }
    snprintf(result->lines[result->count], MAX_TEXT, "%s", line);
    ++result->count;
}

void res_error(Result *result, const char *error) {
    result->status = ST_BAD_ARG;
    result->error = error;
    result->count = 0;
}

bool dom_role_exists(const char *role) {
    return strcmp(role, "STRIKER") == 0 || strcmp(role, "GUARDIAN") == 0
        || strcmp(role, "RAVAGER") == 0;
}

bool dom_gear_exists(const char *item) {
    return strcmp(item, "BLADE") == 0 || strcmp(item, "AEGIS") == 0
        || strcmp(item, "CORE") == 0 || strcmp(item, "AMP") == 0;
}

bool dom_build_player(const char *pid, const char *role, Player *player,
                      const char **error) {
    int64_t hp = 0;
    int64_t atk = 0;
    int64_t defense = 0;
    if (strcmp(role, "STRIKER") == 0) {
        hp = 100;
        atk = 14;
        defense = 4;
    } else if (strcmp(role, "GUARDIAN") == 0) {
        hp = 120;
        atk = 10;
        defense = 7;
    } else if (strcmp(role, "RAVAGER") == 0) {
        hp = 90;
        atk = 16;
        defense = 3;
    } else {
        *error = "UNKNOWN_ROLE";
        return false;
    }
    memset(player, 0, sizeof(*player));
    snprintf(player->pid, sizeof(player->pid), "%s", pid);
    snprintf(player->role, sizeof(player->role), "%s", role);
    snprintf(player->item, sizeof(player->item), "%s", "-");
    player->base_hp = hp;
    player->max_hp = hp;
    player->hp = hp;
    player->atk = atk;
    player->defense = defense;
    return true;
}

bool dom_apply_gear(Player *player, const char *item, const char **error) {
    int64_t hp_bonus = 0;
    int64_t atk_bonus = 0;
    int64_t def_bonus = 0;
    if (strcmp(item, "BLADE") == 0) {
        atk_bonus = 6;
    } else if (strcmp(item, "AEGIS") == 0) {
        def_bonus = 4;
    } else if (strcmp(item, "CORE") == 0) {
        hp_bonus = 20;
    } else if (strcmp(item, "AMP") == 0) {
        atk_bonus = 2;
        def_bonus = 2;
    } else {
        *error = "UNKNOWN_ITEM";
        return false;
    }
    player->max_hp = player->base_hp + hp_bonus;
    player->atk = (strcmp(player->role, "STRIKER") == 0 ? 14
        : strcmp(player->role, "GUARDIAN") == 0 ? 10 : 16) + atk_bonus;
    player->defense = (strcmp(player->role, "STRIKER") == 0 ? 4
        : strcmp(player->role, "GUARDIAN") == 0 ? 7 : 3) + def_bonus;
    snprintf(player->item, sizeof(player->item), "%s", item);
    if (player->hp > player->max_hp) {
        player->hp = player->max_hp;
    }
    return true;
}

bool dom_alive(const Player *player) {
    return player->hp > 0;
}

int64_t dom_strike_damage(const Player *attacker, const Player *target) {
    int64_t damage = attacker->atk - target->defense;
    if (damage < 1) {
        damage = 1;
    }
    if (strcmp(attacker->role, "STRIKER") == 0) {
        damage += 2;
    }
    if (attacker->hp * 2 <= attacker->max_hp) {
        damage += 3;
    }
    return damage;
}
