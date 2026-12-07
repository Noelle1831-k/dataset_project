#include "app.h"

static long long efficiency(const Room *room) {
    return (long long)room->reward * 10000LL / room->threat;
}

static int better(const Room *left, const Room *right) {
    long long left_eff = efficiency(left);
    long long right_eff = efficiency(right);
    if (left_eff != right_eff) {
        return left_eff > right_eff;
    }
    if (left->reward != right->reward) {
        return left->reward > right->reward;
    }
    if (left->threat != right->threat) {
        return left->threat < right->threat;
    }
    return strcmp(left->id, right->id) < 0;
}

void rank_rooms(Game *game, int limit) {
    if (!game->ready) {
        printf("ERR STATE\n");
        return;
    }
    if (limit < 1 || limit > 1000) {
        printf("ERR DOMAIN\n");
        return;
    }
    Room *candidates[MAX_ROOMS];
    int count = 0;
    for (int index = 0; index < game->room_count; index += 1) {
        if (game->rooms[index].status == STATUS_CLEARED) {
            candidates[count] = &game->rooms[index];
            count += 1;
        }
    }
    for (int index = 0; index < count; index += 1) {
        int best = index;
        for (int scan = index + 1; scan < count; scan += 1) {
            if (better(candidates[scan], candidates[best])) {
                best = scan;
            }
        }
        Room *swap = candidates[index];
        candidates[index] = candidates[best];
        candidates[best] = swap;
    }
    int picked = limit < count ? limit : count;
    for (int index = 0; index < picked; index += 1) {
        Room *room = candidates[index];
        printf("RANK %d %s %lld %d %d\n", index + 1, room->id, efficiency(room),
            room->reward, room->threat);
    }
    printf("COUNT %d\n", picked);
}
