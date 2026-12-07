#include "app.h"

static int ranked_before(const RankRow *left, const RankRow *right) {
    if (left->minutes != right->minutes) {
        return left->minutes > right->minutes;
    }
    if (left->revenue != right->revenue) {
        return left->revenue > right->revenue;
    }
    return left->room_id < right->room_id;
}

void ranking_print(const Store *store, long long limit) {
    RankRow rows[MAX_ROOMS];
    int count = store->room_count;
    int index = 0;
    while (index < count) {
        const Room *room = &store->rooms[index];
        UsageRow usage = room_usage(store, room->room_id);
        rows[index].room_id = room->room_id;
        rows[index].minutes = usage.minutes;
        rows[index].revenue = usage.revenue;
        rows[index].bookings = usage.bookings;
        index += 1;
    }
    int outer = 1;
    while (outer < count) {
        RankRow key = rows[outer];
        int inner = outer - 1;
        while (inner >= 0 && !ranked_before(&rows[inner], &key)) {
            rows[inner + 1] = rows[inner];
            inner -= 1;
        }
        rows[inner + 1] = key;
        outer += 1;
    }
    int shown = count;
    if (limit < (long long)shown) {
        shown = (int)limit;
    }
    printf("OK RANK %d\n", shown);
    index = 0;
    while (index < shown) {
        printf("R %d %lld %lld %lld %lld\n", index + 1, rows[index].room_id,
               rows[index].minutes, rows[index].bookings, rows[index].revenue);
        index += 1;
    }
}

long long ranking_busiest(const Store *store) {
    long long best_id = -1;
    long long best_minutes = 0;
    long long best_revenue = 0;
    int index = 0;
    while (index < store->room_count) {
        long long room_id = store->rooms[index].room_id;
        UsageRow usage = room_usage(store, room_id);
        if (best_id < 0 || usage.minutes > best_minutes ||
            (usage.minutes == best_minutes && usage.revenue > best_revenue) ||
            (usage.minutes == best_minutes && usage.revenue == best_revenue &&
             room_id < best_id)) {
            best_id = room_id;
            best_minutes = usage.minutes;
            best_revenue = usage.revenue;
        }
        index += 1;
    }
    return best_id;
}
