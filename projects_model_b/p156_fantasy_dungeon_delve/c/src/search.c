#include "common.h"

int srch_room_scan(const Dungeon *dungeon, RoomRef *out, int cap) {
    int slot = 1;
    int count = 0;
    while (slot <= dungeon->depth && count < cap) {
        out[count].slot = slot;
        out[count].room = &dungeon->rooms[slot - 1];
        count += 1;
        slot += 1;
    }
    return count;
}

int srch_filled(const Dungeon *dungeon, RoomRef *out, int cap) {
    RoomRef scan[MAX_ROOMS];
    int scanned = srch_room_scan(dungeon, scan, MAX_ROOMS);
    int index = 0;
    int count = 0;
    for (; index < scanned; index += 1) {
        if (scan[index].room->filled && count < cap) {
            out[count] = scan[index];
            count += 1;
        }
    }
    return count;
}

bool srch_meets(const Room *room, int64_t min_threat, int64_t max_reward) {
    if (room->threat < min_threat) {
        return false;
    }
    return room->reward <= max_reward;
}

int srch_filter(const Dungeon *dungeon, int64_t min_threat, int64_t max_reward,
                RoomRef *out, int cap) {
    RoomRef pool[MAX_ROOMS];
    int total = srch_filled(dungeon, pool, MAX_ROOMS);
    int index = 0;
    int count = 0;
    for (; index < total; index += 1) {
        if (srch_meets(pool[index].room, min_threat, max_reward) && count < cap) {
            out[count] = pool[index];
            count += 1;
        }
    }
    return count;
}

static int srch_cmp(const void *left, const void *right) {
    const RoomRef *a = (const RoomRef *)left;
    const RoomRef *b = (const RoomRef *)right;
    if (a->room->reward != b->room->reward) {
        return a->room->reward > b->room->reward ? -1 : 1;
    }
    if (a->room->threat != b->room->threat) {
        return a->room->threat < b->room->threat ? -1 : 1;
    }
    if (a->slot != b->slot) {
        return a->slot < b->slot ? -1 : 1;
    }
    return 0;
}

int srch_top(const Dungeon *dungeon, int64_t limit, RoomRef *out, int cap) {
    RoomRef pool[MAX_ROOMS];
    int total = srch_filled(dungeon, pool, MAX_ROOMS);
    int index = 0;
    int keep = 0;
    qsort(pool, (size_t)total, sizeof(RoomRef), srch_cmp);
    keep = total;
    if (limit >= 0 && limit < (int64_t)keep) {
        keep = (int)limit;
    }
    if (keep > cap) {
        keep = cap;
    }
    for (; index < keep; index += 1) {
        out[index] = pool[index];
    }
    return keep;
}
