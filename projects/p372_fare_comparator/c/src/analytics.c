#include "app.h"

long long ceil_div(long long value, long long divisor) {
    return (value + divisor - 1) / divisor;
}

long long compute_total(const Plan *plan, const Trip *trip) {
    long long kilometres = ceil_div(trip->distance, 1000);
    long long minutes = ceil_div(trip->duration, 60);
    long long subtotal = plan->base + plan->per_km * kilometres;
    subtotal += plan->per_min * minutes;
    long long discounted = subtotal * (10000 - plan->discount) / 10000;
    return discounted * trip->passengers;
}

Stats summarize(Store *store, const char *mode) {
    Plan plans[MAX_PLANS];
    Trip trips[MAX_TRIPS];
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    int plan_count = visible_plans(store, mode, plans);
    int trip_count = visible_trips(store, trips);
    stats.plans = plan_count;
    stats.trips = trip_count;
    stats.modes = mode_counts(plans, plan_count);
    if (plan_count == 0 || trip_count == 0) {
        return stats;
    }
    long long total = 0;
    long long minimum = -1;
    long long maximum = 0;
    long long quotes = 0;
    int t = 0;
    while (t < trip_count) {
        int p = 0;
        while (p < plan_count) {
            long long fare = compute_total(&plans[p], &trips[t]);
            total += fare;
            quotes += 1;
            if (minimum < 0 || fare < minimum) {
                minimum = fare;
            }
            if (fare > maximum) {
                maximum = fare;
            }
            p += 1;
        }
        t += 1;
    }
    stats.quotes = quotes;
    stats.minimum = minimum < 0 ? 0 : minimum;
    stats.maximum = maximum;
    stats.total = total;
    stats.average = total / quotes;
    return stats;
}

void print_stats(const Stats *stats) {
    printf("PLANS %lld\n", stats->plans);
    printf("TRIPS %lld\n", stats->trips);
    printf("QUOTES %lld\n", stats->quotes);
    printf("MIN %lld\n", stats->minimum);
    printf("MAX %lld\n", stats->maximum);
    printf("TOTAL %lld\n", stats->total);
    printf("AVG %lld\n", stats->average);
    printf("MODES %lld %lld %lld\n", stats->modes.public_count,
           stats->modes.rideshare_count, stats->modes.taxi_count);
}
