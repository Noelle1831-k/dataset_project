#include "app.h"

void analytics_print(const Store *store, const char *scope) {
    int count = 0;
    long long total_distance = 0;
    long long total_duration = 0;
    long long total_cost = 0;
    int min_duration = 0;
    int max_duration = 0;
    char fastest_id[NAME_LEN] = "-";
    int fastest_eff = 0;
    char cheapest_id[NAME_LEN] = "-";
    int cheapest_cost = 0;
    int total_routes = store_count(store);
    for (int i = 0; i < total_routes; i += 1) {
        const Route *route = &store->routes[i];
        if (strcmp(scope, "ALL") != 0 && strcmp(scope, route->mode) != 0) {
            continue;
        }
        count += 1;
        total_distance += route->distance;
        total_duration += route->duration;
        total_cost += route->cost;
        int effective = effective_time(route);
        if (min_duration == 0 || route->duration < min_duration) {
            min_duration = route->duration;
        }
        if (route->duration > max_duration) {
            max_duration = route->duration;
        }
        if (strcmp(fastest_id, "-") == 0 || effective < fastest_eff) {
            strcpy(fastest_id, route->id);
            fastest_eff = effective;
        } else if (effective == fastest_eff && strcmp(route->id, fastest_id) < 0) {
            strcpy(fastest_id, route->id);
            fastest_eff = effective;
        }
        if (strcmp(cheapest_id, "-") == 0 || route->cost < cheapest_cost) {
            strcpy(cheapest_id, route->id);
            cheapest_cost = route->cost;
        } else if (route->cost == cheapest_cost && strcmp(route->id, cheapest_id) < 0) {
            strcpy(cheapest_id, route->id);
            cheapest_cost = route->cost;
        }
    }
    long long mean_duration = count > 0 ? total_duration / count : 0;
    long long mean_cost = count > 0 ? total_cost / count : 0;
    printf("STATS %s %d\n", scope, count);
    printf("TOTAL_DISTANCE %lld\n", total_distance);
    printf("TOTAL_DURATION %lld\n", total_duration);
    printf("TOTAL_COST %lld\n", total_cost);
    printf("MEAN_DURATION %lld\n", mean_duration);
    printf("MEAN_COST %lld\n", mean_cost);
    printf("MIN_DURATION %d\n", min_duration);
    printf("MAX_DURATION %d\n", max_duration);
    printf("FASTEST %s %d\n", fastest_id, fastest_eff);
    printf("CHEAPEST %s %d\n", cheapest_id, cheapest_cost);
}
