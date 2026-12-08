#include "common.h"

static int sort_mode = 0;

static int compare_desc(int64_t left, int64_t right) {
    if (left > right) {
        return -1;
    }
    if (left < right) {
        return 1;
    }
    return 0;
}

static int compare_players(const void *left_ptr, const void *right_ptr) {
    const Player *left = (const Player *)left_ptr;
    const Player *right = (const Player *)right_ptr;
    int comparison = 0;
    if (sort_mode == 3) {
        return strcmp(left->pid, right->pid);
    }
    if (sort_mode == 1) {
        comparison = compare_desc(left->kos, right->kos);
        if (comparison != 0) {
            return comparison;
        }
        comparison = compare_desc(left->score, right->score);
        if (comparison != 0) {
            return comparison;
        }
        comparison = compare_desc(left->wins, right->wins);
        if (comparison != 0) {
            return comparison;
        }
        return strcmp(left->pid, right->pid);
    }
    if (sort_mode == 2) {
        comparison = compare_desc(left->hp, right->hp);
        if (comparison != 0) {
            return comparison;
        }
        comparison = compare_desc(left->max_hp, right->max_hp);
        if (comparison != 0) {
            return comparison;
        }
        comparison = compare_desc(left->score, right->score);
        if (comparison != 0) {
            return comparison;
        }
        return strcmp(left->pid, right->pid);
    }
    comparison = compare_desc(left->score, right->score);
    if (comparison != 0) {
        return comparison;
    }
    comparison = compare_desc(left->kos, right->kos);
    if (comparison != 0) {
        return comparison;
    }
    comparison = compare_desc(left->wins, right->wins);
    if (comparison != 0) {
        return comparison;
    }
    return strcmp(left->pid, right->pid);
}

void srch_sort(Player *players, int count, const char *mode) {
    if (strcmp(mode, "kos") == 0) {
        sort_mode = 1;
    } else if (strcmp(mode, "hp") == 0) {
        sort_mode = 2;
    } else if (strcmp(mode, "id") == 0) {
        sort_mode = 3;
    } else {
        sort_mode = 0;
    }
    qsort(players, (size_t)count, sizeof(Player), compare_players);
}

int srch_top(Player *players, int count, const char *mode, int64_t limit,
             Player *selected) {
    srch_sort(players, count, mode);
    int shown = count;
    if (limit >= 0 && limit < (int64_t)count) {
        shown = (int)limit;
    }
    for (int index = 0; index < shown; ++index) {
        selected[index] = players[index];
    }
    return shown;
}

int srch_filter(const Registry *registry, const FilterSpec *spec,
                Player *selected) {
    int count = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Player *player = &registry->players[index];
        if (spec->has_role && strcmp(player->role, spec->role) != 0) {
            continue;
        }
        if (strcmp(spec->status, "alive") == 0 && !dom_alive(player)) {
            continue;
        }
        if (strcmp(spec->status, "ko") == 0 && dom_alive(player)) {
            continue;
        }
        if (spec->has_min_score && player->score < spec->min_score) {
            continue;
        }
        if (spec->has_min_hp && player->hp < spec->min_hp) {
            continue;
        }
        if (spec->has_max_hp && player->hp > spec->max_hp) {
            continue;
        }
        selected[count] = *player;
        ++count;
    }
    return count;
}

int srch_leaderboard(const Registry *registry, int64_t limit,
                     Player *selected) {
    Player all[MAX_PLAYERS];
    for (int index = 0; index < registry->count; ++index) {
        all[index] = registry->players[index];
    }
    return srch_top(all, registry->count, "score", limit, selected);
}
