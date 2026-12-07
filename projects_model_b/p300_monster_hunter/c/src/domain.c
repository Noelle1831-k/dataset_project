#include "common.h"

typedef struct {
    const char *name;
    int tier;
} Gear;

static const Gear WEAPONS[] = {
    {"bone", 1}, {"iron", 2}, {"steel", 3}, {"crystal", 4}, {"dragon", 5},
};
static const Gear ARMORS[] = {
    {"leather", 1}, {"chain", 2}, {"plate", 3}, {"rune", 4}, {"mythic", 5},
};
static const char *TACTICS[] = {"strike", "trap", "ambush"};
static const int TACTIC_BONUS[] = {8, 14, 20};

void dom_monster_catalog(Monster *out, int *count) {
    static const Monster seeded[] = {
        {"M001", "forest", 40, 180},
        {"M002", "forest", 75, 340},
        {"M003", "desert", 110, 520},
        {"M004", "desert", 160, 760},
        {"M005", "volcano", 210, 1050},
        {"M006", "volcano", 270, 1400},
    };
    memcpy(out, seeded, sizeof(seeded));
    *count = (int)(sizeof(seeded) / sizeof(seeded[0]));
}

int dom_weapon_tier(const char *name) {
    if (name == NULL) {
        return 0;
    }
    for (int index = 0; index < 5; ++index) {
        if (strcmp(name, WEAPONS[index].name) == 0) {
            return WEAPONS[index].tier;
        }
    }
    return 0;
}

int dom_armor_tier(const char *name) {
    if (name == NULL) {
        return 0;
    }
    for (int index = 0; index < 5; ++index) {
        if (strcmp(name, ARMORS[index].name) == 0) {
            return ARMORS[index].tier;
        }
    }
    return 0;
}

int dom_tactic_bonus(const char *name) {
    if (name == NULL) {
        return 0;
    }
    for (int index = 0; index < 3; ++index) {
        if (strcmp(name, TACTICS[index]) == 0) {
            return TACTIC_BONUS[index];
        }
    }
    return 0;
}

const char *dom_weapon_name(int tier) {
    if (tier >= 1 && tier <= 5) {
        return WEAPONS[tier - 1].name;
    }
    return "unknown";
}

const char *dom_armor_name(int tier) {
    if (tier >= 1 && tier <= 5) {
        return ARMORS[tier - 1].name;
    }
    return "unknown";
}

bool dom_zone_valid(const char *zone) {
    return zone != NULL && (strcmp(zone, "forest") == 0 ||
                            strcmp(zone, "desert") == 0 ||
                            strcmp(zone, "volcano") == 0);
}

void dom_make_hunter(Hunter *hunter, const char *id, int weapon, int armor, int rank) {
    memset(hunter, 0, sizeof(*hunter));
    strncpy(hunter->id, id, MAX_ID - 1);
    hunter->weapon = weapon;
    hunter->armor = armor;
    hunter->rank = rank;
    hunter->coins = 300;
}

int64_t dom_attack(const Hunter *hunter, const char *tactic) {
    return 25 + (int64_t)hunter->weapon * 14 + (int64_t)hunter->armor * 7 +
           (int64_t)hunter->rank * 10 + dom_tactic_bonus(tactic);
}

void dom_hunt_rewards(const Hunter *hunter, const Monster *monster,
                      const char *tactic, bool *won, int64_t *score_gain,
                      int64_t *coin_gain) {
    if (dom_attack(hunter, tactic) >= monster->threat) {
        *won = true;
        *score_gain = monster->reward;
        *coin_gain = monster->reward / 2;
    } else {
        *won = false;
        *score_gain = monster->threat / 10;
        *coin_gain = monster->threat / 20;
    }
}

int dom_rank_after_hunt(int current_rank, int hunts) {
    if (hunts % 3 != 0) {
        return current_rank;
    }
    return current_rank < 5 ? current_rank + 1 : 5;
}
