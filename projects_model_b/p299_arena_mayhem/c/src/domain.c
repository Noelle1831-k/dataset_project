#include "common.h"

typedef struct {
    int max_hp;
    int atk;
    int armor;
    int64_t credits;
} WeaponTemplate;

static WeaponTemplate dom_weapon_template(const char *weapon) {
    WeaponTemplate value;
    if (strcmp(weapon, "rifle") == 0) {
        value.max_hp = 100;
        value.atk = 18;
        value.armor = 6;
        value.credits = 60;
    } else if (strcmp(weapon, "shotgun") == 0) {
        value.max_hp = 90;
        value.atk = 24;
        value.armor = 4;
        value.credits = 55;
    } else {
        value.max_hp = 80;
        value.atk = 30;
        value.armor = 2;
        value.credits = 50;
    }
    return value;
}

void dom_build_player(int64_t id, const char *name, const char *team,
                      const char *weapon, Player *out) {
    WeaponTemplate spec = dom_weapon_template(weapon);
    memset(out, 0, sizeof(*out));
    out->id = id;
    snprintf(out->name, sizeof(out->name), "%s", name);
    snprintf(out->team, sizeof(out->team), "%s", team);
    snprintf(out->weapon, sizeof(out->weapon), "%s", weapon);
    out->max_hp = spec.max_hp;
    out->hp = spec.max_hp;
    out->atk = spec.atk;
    out->armor = spec.armor;
    snprintf(out->status, sizeof(out->status), "alive");
    out->score = 0;
    out->kills = 0;
    out->credits = spec.credits;
}

bool dom_is_alive(const Player *player) {
    return player != NULL && strcmp(player->status, "alive") == 0;
}

void dom_mark_downed(Player *player) {
    player->hp = 0;
    snprintf(player->status, sizeof(player->status), "down");
}
