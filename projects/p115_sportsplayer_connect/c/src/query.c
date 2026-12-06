#include "app.h"

int overlap_of(const Player *first, const Player *second) {
    int left = first->start > second->start ? first->start : second->start;
    int right = first->end < second->end ? first->end : second->end;
    if (right <= left) {
        return 0;
    }
    return right - left;
}

int skill_gap(const Player *first, const Player *second) {
    int gap = first->skill - second->skill;
    if (gap < 0) {
        gap = -gap;
    }
    return gap;
}

int build_candidates(const Store *store, const Player *target, Row *rows) {
    int count = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        const Player *player = &store->players[i];
        if (!player->used) {
            continue;
        }
        if (strcmp(player->pid, target->pid) == 0) {
            continue;
        }
        if (strcmp(player->sport, target->sport) != 0) {
            continue;
        }
        int overlap = overlap_of(target, player);
        if (overlap <= 0) {
            continue;
        }
        Row row;
        strcpy(row.pid, player->pid);
        row.overlap = overlap;
        row.gap = skill_gap(target, player);
        row.score = score_of(overlap, row.gap);
        rows[count] = row;
        count += 1;
    }
    return count;
}

int compatible_pair_count(const Store *store) {
    int total = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (!store->players[i].used) {
            continue;
        }
        for (int j = i + 1; j < MAX_PLAYERS; j++) {
            if (!store->players[j].used) {
                continue;
            }
            if (strcmp(store->players[i].sport, store->players[j].sport) != 0) {
                continue;
            }
            if (overlap_of(&store->players[i], &store->players[j]) > 0) {
                total += 1;
            }
        }
    }
    return total;
}

int players_with_games(const Store *store) {
    int count = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (store->players[i].used && store->players[i].games > 0) {
            count += 1;
        }
    }
    return count;
}
