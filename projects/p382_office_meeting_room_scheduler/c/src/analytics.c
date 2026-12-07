#include "app.h"

StatsRow collect_stats(const Store *store) {
    StatsRow stats;
    memset(&stats, 0, sizeof(stats));
    stats.rooms = store_room_count(store);
    stats.bookings = store_booking_count(store);
    long long durations[MAX_BOOKINGS];
    int duration_count = 0;
    int index = 0;
    while (index < store->booking_count) {
        const Booking *booking = &store->bookings[index];
        long long duration = booking->end - booking->start;
        durations[duration_count] = duration;
        duration_count += 1;
        stats.minutes += duration;
        stats.revenue += booking->price;
        index += 1;
    }
    if (stats.bookings > 0) {
        stats.average = stats.minutes / stats.bookings;
    }
    int outer = 1;
    while (outer < duration_count) {
        long long key = durations[outer];
        int inner = outer - 1;
        while (inner >= 0 && durations[inner] > key) {
            durations[inner + 1] = durations[inner];
            inner -= 1;
        }
        durations[inner + 1] = key;
        outer += 1;
    }
    if (duration_count > 0) {
        int middle = duration_count / 2;
        if (duration_count % 2 == 1) {
            stats.median = durations[middle];
        } else {
            stats.median = (durations[middle - 1] + durations[middle]) / 2;
        }
    }
    if (stats.rooms > 0) {
        stats.utilization = (stats.minutes * 10000) / (stats.rooms * 1440);
    }
    stats.busiest = ranking_busiest(store);
    return stats;
}

void analytics_print(const Store *store) {
    StatsRow stats = collect_stats(store);
    printf("OK STATS %lld %lld %lld %lld %lld %lld %lld %lld\n", stats.rooms,
           stats.bookings, stats.minutes, stats.revenue, stats.average,
           stats.median, stats.busiest, stats.utilization);
}
