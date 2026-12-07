#include "common.h"

static int room_compare(const void *left_ptr, const void *right_ptr) {
    const Room *left = (const Room *)left_ptr;
    const Room *right = (const Room *)right_ptr;
    if (left->floor != right->floor) {
        return left->floor < right->floor ? -1 : 1;
    }
    if (left->capacity != right->capacity) {
        return left->capacity < right->capacity ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const RankRow *left = (const RankRow *)left_ptr;
    const RankRow *right = (const RankRow *)right_ptr;
    if (left->minutes != right->minutes) {
        return left->minutes > right->minutes ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_available(const Registry *registry, int64_t start, int64_t duration,
                          int64_t seats, bool has_floor, int64_t floor,
                          Room rooms[MAX_ROOMS], int *count) {
    /* Apply seat, floor, and availability predicates before stable sorting. */
    StatusCode status = dom_check_window(start, duration, true, seats);
    *count = 0;
    if (status != ST_OK) {
        return status;
    }
    if (has_floor && (floor < MIN_FLOOR || floor > MAX_FLOOR)) {
        return ST_RANGE;
    }
    for (int index = 0; index < registry->room_count; index++) {
        const Room *room = &registry->rooms[index];
        if (room->capacity < seats) {
            continue;
        }
        if (has_floor && room->floor != floor) {
            continue;
        }
        if (!reg_available(registry, room->id, start, duration)) {
            continue;
        }
        rooms[*count] = *room;
        (*count)++;
    }
    qsort(rooms, (size_t)*count, sizeof(Room), room_compare);
    return ST_OK;
}

StatusCode srch_leaderboard(const Registry *registry, int64_t limit, int64_t from, int64_t to,
                            RankRow rows[MAX_ROOMS], int *count) {
    /* Clip booked minutes to the requested window, then rank with ID tie breaks. */
    int64_t window;
    *count = 0;
    if (limit < 1 || limit > 50) {
        return ST_RANGE;
    }
    if (from < 0 || to > WEEK_MINUTES || from >= to) {
        return ST_RANGE;
    }
    window = to - from;
    for (int index = 0; index < registry->room_count; index++) {
        const Room *room = &registry->rooms[index];
        rows[*count].minutes = reg_booked_minutes(registry, room->id, from, to);
        rows[*count].util_bp = met_bp(rows[*count].minutes, window);
        snprintf(rows[*count].id, sizeof(rows[*count].id), "%s", room->id);
        (*count)++;
    }
    qsort(rows, (size_t)*count, sizeof(RankRow), rank_compare);
    if ((int64_t)*count > limit) {
        *count = (int)limit;
    }
    return ST_OK;
}
