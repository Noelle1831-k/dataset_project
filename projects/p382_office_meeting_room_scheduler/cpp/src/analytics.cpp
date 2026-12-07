#include "app.hpp"

#include <algorithm>

namespace {

long long median_duration(std::vector<long long> durations) {
    if (durations.empty()) {
        return 0;
    }
    std::sort(durations.begin(), durations.end());
    size_t middle = durations.size() / 2;
    if (durations.size() % 2 == 1) {
        return durations[middle];
    }
    return (durations[middle - 1] + durations[middle]) / 2;
}

}  // namespace

StatsRow collect_stats(const Store &store) {
    StatsRow stats;
    stats.rooms = store.room_count();
    stats.bookings = store.booking_count();
    stats.minutes = 0;
    stats.revenue = 0;
    std::vector<long long> durations;
    for (const Booking &booking : store.active_bookings()) {
        long long duration = booking.end - booking.start;
        durations.push_back(duration);
        stats.minutes += duration;
        stats.revenue += booking.price;
    }
    if (stats.bookings > 0) {
        stats.average = stats.minutes / stats.bookings;
    } else {
        stats.average = 0;
    }
    stats.median = median_duration(durations);
    if (stats.rooms > 0) {
        stats.utilization = (stats.minutes * 10000) / (stats.rooms * 1440);
    } else {
        stats.utilization = 0;
    }
    std::vector<RankRow> best = ranked_rooms(store, 1);
    if (!best.empty()) {
        stats.busiest = best[0].room_id;
    } else {
        stats.busiest = -1;
    }
    return stats;
}

std::string format_stats(const StatsRow &stats) {
    return "OK STATS " + std::to_string(stats.rooms) + " " +
           std::to_string(stats.bookings) + " " + std::to_string(stats.minutes) + " " +
           std::to_string(stats.revenue) + " " + std::to_string(stats.average) + " " +
           std::to_string(stats.median) + " " + std::to_string(stats.busiest) + " " +
           std::to_string(stats.utilization);
}
