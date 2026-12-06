#include "app.h"

static const char *busiest_stop(const Store *store) {
    const char *best_id = NULL;
    int best_value = 0;
    for (int index = 0; index < store->stop_count; index += 1) {
        const char *stop_id = store->stops[index].id;
        int value = store_out_degree(store, stop_id);
        if (value > best_value) {
            best_value = value;
            best_id = stop_id;
        } else if (value == best_value && value > 0) {
            if (best_id == NULL || strcmp(stop_id, best_id) < 0) {
                best_id = stop_id;
            }
        }
    }
    return best_id;
}

static int isolated_count(const Store *store) {
    int count = 0;
    for (int index = 0; index < store->stop_count; index += 1) {
        const char *stop_id = store->stops[index].id;
        if (store_out_degree(store, stop_id) == 0 && store_in_degree(store, stop_id) == 0) {
            count += 1;
        }
    }
    return count;
}

void analytics_summarize(const Store *store, char *report, size_t report_size) {
    int total_minutes = 0;
    int total_fare = 0;
    int total_dist = 0;
    int max_minutes = 0;
    for (int index = 0; index < store->route_count; index += 1) {
        const Route *route = &store->routes[index];
        total_minutes += route->minutes;
        total_fare += route->fare;
        total_dist += route->dist;
        if (route->minutes > max_minutes) {
            max_minutes = route->minutes;
        }
    }
    int routes = store->route_count;
    int avg_fare = routes > 0 ? total_fare / routes : 0;
    const char *busiest = busiest_stop(store);
    const char *label = busiest == NULL ? "-" : busiest;
    snprintf(report, report_size,
             "STATS stops=%d routes=%d zones=%d minutes=%d fare=%d dist=%d"
             " avg_fare=%d max_minutes=%d busiest=%s isolated=%d",
             store->stop_count, routes, store_zone_count(store), total_minutes,
             total_fare, total_dist, avg_fare, max_minutes, label,
             isolated_count(store));
}
