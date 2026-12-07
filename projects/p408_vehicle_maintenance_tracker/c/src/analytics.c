#include "app.h"

static int cost_compare(const void *left_ptr, const void *right_ptr) {
    long long left = *(long long *)left_ptr;
    long long right = *(long long *)right_ptr;
    if (left < right) {
        return -1;
    }
    if (left > right) {
        return 1;
    }
    return 0;
}

long long median_cost(const Vehicle *vehicle) {
    int count = vehicle->event_count;
    if (count == 0) {
        return 0;
    }
    long long *costs = (long long *)malloc(sizeof(long long) * (size_t)count);
    if (costs == NULL) {
        return 0;
    }
    int i = 0;
    while (i < count) {
        costs[i] = vehicle->events[i].cost;
        i++;
    }
    qsort(costs, (size_t)count, sizeof(long long), cost_compare);
    long long median = costs[count / 2];
    if (count % 2 == 0) {
        median = (costs[count / 2 - 1] + costs[count / 2]) / 2;
    }
    free(costs);
    return median;
}

HistorySummary history_summary(const Vehicle *vehicle) {
    HistorySummary summary;
    memset(&summary, 0, sizeof(summary));
    summary.count = vehicle->event_count;
    summary.total = vehicle->total_cost;
    summary.average = 0;
    if (summary.count > 0) {
        summary.average = summary.total / summary.count;
    }
    snprintf(summary.last_type, sizeof(summary.last_type), "NONE");
    if (vehicle->event_count > 0) {
        snprintf(summary.last_type, sizeof(summary.last_type), "%s",
                 vehicle->events[vehicle->event_count - 1].stype);
    }
    summary.median = median_cost(vehicle);
    return summary;
}

void history_header(const Vehicle *vehicle, char *out, size_t cap) {
    HistorySummary summary = history_summary(vehicle);
    snprintf(out, cap, "HIST %s %lld %lld %lld %lld %s", vehicle->vid,
             summary.count, summary.total, summary.average, summary.median,
             summary.last_type);
}

FleetSummary fleet_summary(Store *store) {
    FleetSummary summary;
    memset(&summary, 0, sizeof(summary));
    int count = store_count(store);
    int i = 0;
    while (i < count) {
        Vehicle *vehicle = store_at(store, i);
        summary.events += vehicle->service_count;
        summary.cost += vehicle->total_cost;
        i++;
    }
    if (summary.events > 0) {
        summary.average = summary.cost / summary.events;
    }
    return summary;
}

void rank_header(int shown, Store *store, char *out, size_t cap) {
    FleetSummary summary = fleet_summary(store);
    snprintf(out, cap, "RANK %d %lld %lld %lld", shown, summary.events,
             summary.cost, summary.average);
}
