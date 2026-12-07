#include "app.hpp"

long long ceil_div(long long value, long long divisor) {
    return (value + divisor - 1) / divisor;
}

long long compute_total(const Plan &plan, const Trip &trip) {
    long long kilometres = ceil_div(trip.distance, 1000);
    long long minutes = ceil_div(trip.duration, 60);
    long long subtotal = plan.base + plan.per_km * kilometres;
    subtotal += plan.per_min * minutes;
    long long discounted = subtotal * (10000 - plan.discount) / 10000;
    return discounted * trip.passengers;
}

Stats summarize(Store &store, const std::string &mode) {
    std::vector<Plan> plans = visible_plans(store, mode);
    std::vector<Trip> trips = visible_trips(store);
    Stats stats;
    stats.plans = static_cast<long long>(plans.size());
    stats.trips = static_cast<long long>(trips.size());
    stats.modes = mode_counts(plans);
    if (plans.empty() || trips.empty()) {
        return stats;
    }
    long long total = 0;
    long long minimum = -1;
    long long maximum = 0;
    long long quotes = 0;
    for (const Trip &trip : trips) {
        for (const Plan &plan : plans) {
            long long fare = compute_total(plan, trip);
            total += fare;
            quotes += 1;
            if (minimum < 0 || fare < minimum) {
                minimum = fare;
            }
            if (fare > maximum) {
                maximum = fare;
            }
        }
    }
    stats.quotes = quotes;
    stats.minimum = minimum < 0 ? 0 : minimum;
    stats.maximum = maximum;
    stats.total = total;
    stats.average = total / quotes;
    return stats;
}

std::vector<std::string> format_stats(const Stats &stats) {
    std::vector<std::string> lines;
    lines.push_back("PLANS " + std::to_string(stats.plans));
    lines.push_back("TRIPS " + std::to_string(stats.trips));
    lines.push_back("QUOTES " + std::to_string(stats.quotes));
    lines.push_back("MIN " + std::to_string(stats.minimum));
    lines.push_back("MAX " + std::to_string(stats.maximum));
    lines.push_back("TOTAL " + std::to_string(stats.total));
    lines.push_back("AVG " + std::to_string(stats.average));
    lines.push_back("MODES " + std::to_string(stats.modes.public_count) + " " +
                    std::to_string(stats.modes.rideshare_count) + " " +
                    std::to_string(stats.modes.taxi_count));
    return lines;
}
