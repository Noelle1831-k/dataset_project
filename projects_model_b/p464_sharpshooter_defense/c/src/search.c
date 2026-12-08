#include "common.h"

#define SNIPER_ID 0
#define SNIPER_SCORE 1
#define SNIPER_KILLS 2
#define SNIPER_AMMO 3
#define ENEMY_ID 0
#define ENEMY_HP 1
#define ENEMY_PROGRESS 2
#define ENEMY_LANE 3

int srch_sniper_mode(const char *key) {
    if (strcmp(key, "id") == 0) {
        return SNIPER_ID;
    }
    if (strcmp(key, "score") == 0) {
        return SNIPER_SCORE;
    }
    if (strcmp(key, "kills") == 0) {
        return SNIPER_KILLS;
    }
    if (strcmp(key, "ammo") == 0) {
        return SNIPER_AMMO;
    }
    return -1;
}

int srch_enemy_mode(const char *key) {
    if (strcmp(key, "id") == 0) {
        return ENEMY_ID;
    }
    if (strcmp(key, "hp") == 0) {
        return ENEMY_HP;
    }
    if (strcmp(key, "progress") == 0) {
        return ENEMY_PROGRESS;
    }
    if (strcmp(key, "lane") == 0) {
        return ENEMY_LANE;
    }
    return -1;
}

static int sniper_compare(const Sniper *left, const Sniper *right, int mode) {
    int text;
    if (mode == SNIPER_ID) {
        return strcmp(left->ident, right->ident);
    }
    if (mode == SNIPER_SCORE) {
        if (left->score > right->score) {
            return -1;
        }
        if (left->score < right->score) {
            return 1;
        }
    } else if (mode == SNIPER_KILLS) {
        if (left->kills > right->kills) {
            return -1;
        }
        if (left->kills < right->kills) {
            return 1;
        }
    } else {
        if (left->ammo > right->ammo) {
            return -1;
        }
        if (left->ammo < right->ammo) {
            return 1;
        }
    }
    text = strcmp(left->ident, right->ident);
    return text;
}

static int enemy_compare(const Enemy *left, const Enemy *right, int mode) {
    if (mode == ENEMY_ID) {
        return strcmp(left->ident, right->ident);
    }
    if (mode == ENEMY_HP) {
        if (left->hp > right->hp) {
            return -1;
        }
        if (left->hp < right->hp) {
            return 1;
        }
    } else if (mode == ENEMY_PROGRESS) {
        if (left->progress > right->progress) {
            return -1;
        }
        if (left->progress < right->progress) {
            return 1;
        }
    } else {
        if (left->lane > right->lane) {
            return -1;
        }
        if (left->lane < right->lane) {
            return 1;
        }
    }
    return strcmp(left->ident, right->ident);
}

static void sort_snipers(const Sniper **rows, int count, int mode) {
    int index;
    for (index = 1; index < count; index++) {
        const Sniper *key = rows[index];
        int position = index - 1;
        while (position >= 0 && sniper_compare(rows[position], key, mode) > 0) {
            rows[position + 1] = rows[position];
            position--;
        }
        rows[position + 1] = key;
    }
}

static void sort_enemies(const Enemy **rows, int count, int mode) {
    int index;
    for (index = 1; index < count; index++) {
        const Enemy *key = rows[index];
        int position = index - 1;
        while (position >= 0 && enemy_compare(rows[position], key, mode) > 0) {
            rows[position + 1] = rows[position];
            position--;
        }
        rows[position + 1] = key;
    }
}

int srch_filter_snipers(const Registry *registry, int lane, int64_t minimum,
                        int mode, int limit, const Sniper **rows) {
    int index;
    int count = 0;
    for (index = 0; index < registry->sniper_count; index++) {
        const Sniper *sniper = &registry->snipers[index];
        if (lane != 0 && sniper->lane != lane) {
            continue;
        }
        if (sniper->score < minimum) {
            continue;
        }
        rows[count] = sniper;
        count++;
    }
    sort_snipers(rows, count, mode);
    if (count > limit) {
        count = limit;
    }
    return count;
}

int srch_filter_enemies(const Registry *registry, int lane, int64_t minimum,
                        int mode, int limit, const Enemy **rows) {
    int index;
    int count = 0;
    for (index = 0; index < registry->enemy_count; index++) {
        const Enemy *enemy = &registry->enemies[index];
        if (!enemy->active) {
            continue;
        }
        if (lane != 0 && enemy->lane != lane) {
            continue;
        }
        if (enemy->hp < minimum) {
            continue;
        }
        rows[count] = enemy;
        count++;
    }
    sort_enemies(rows, count, mode);
    if (count > limit) {
        count = limit;
    }
    return count;
}

int srch_rank_snipers(const Registry *registry, int limit,
                      const Sniper **rows) {
    int index;
    int count = 0;
    for (index = 0; index < registry->sniper_count; index++) {
        const Sniper *sniper = &registry->snipers[index];
        int position = count - 1;
        while (position >= 0) {
            const Sniper *other = rows[position];
            bool before = false;
            if (other->score < sniper->score) {
                before = true;
            } else if (other->score == sniper->score &&
                       other->kills < sniper->kills) {
                before = true;
            } else if (other->score == sniper->score &&
                       other->kills == sniper->kills &&
                       strcmp(other->ident, sniper->ident) > 0) {
                before = true;
            }
            if (!before) {
                break;
            }
            rows[position + 1] = rows[position];
            position--;
        }
        rows[position + 1] = sniper;
        count++;
    }
    if (count > limit) {
        count = limit;
    }
    return count;
}
