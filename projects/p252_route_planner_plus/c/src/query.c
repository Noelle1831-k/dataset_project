#include "app.h"

int route_matches(const Route *route, const char *mode, int max_score)
{
    if (strcmp(mode, "*") != 0 && strcmp(route->mode, mode) != 0) {
        return 0;
    }
    return compute_score(route) <= max_score;
}

int select_routes(Store *store, const char *mode, int max_score, Route **out,
                  int cap)
{
    Route **all = NULL;
    int total = store_count(store);
    int used = 0;
    if (total == 0) {
        return 0;
    }
    all = (Route **)malloc(sizeof(Route *) * (size_t)total);
    if (all == NULL) {
        return 0;
    }
    total = collect_mode(store, mode, all, total);
    for (int i = 0; i < total && used < cap; i++) {
        if (route_matches(all[i], mode, max_score)) {
            out[used] = all[i];
            used++;
        }
    }
    free(all);
    return used;
}

void format_route(const Route *route, char *out, int cap)
{
    snprintf(out, (size_t)cap, "ROUTE %s %s %s %s %d %d %d %d %d",
             route->id, route->mode, route->origin, route->dest, route->dist,
             route->minutes, route->cost, route->traffic,
             compute_score(route));
}
