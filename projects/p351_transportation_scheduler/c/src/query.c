#include "app.h"

static int compare_routes(const void *left, const void *right) {
    const Route *a = *(const Route *const *)left;
    const Route *b = *(const Route *const *)right;
    return strcmp(a->id, b->id);
}

bool query_matches(const Route *route, const char *origin, const char *destination, int max_cost) {
    if (strcmp(route->origin, origin) != 0) {
        return false;
    }
    if (strcmp(route->destination, destination) != 0) {
        return false;
    }
    if (route->cost > max_cost) {
        return false;
    }
    return true;
}

int query_select(Store *store, const char *origin, const char *destination, int max_cost, Route **out, int cap) {
    int found = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (found >= cap) {
            break;
        }
        if (query_matches(&store->routes[i], origin, destination, max_cost)) {
            out[found] = &store->routes[i];
            found += 1;
        }
    }
    qsort(out, (size_t)found, sizeof(Route *), compare_routes);
    return found;
}

void route_render(const Route *route, char *buffer, size_t size) {
    snprintf(buffer, size, "ROUTE %s %s %s %s %d %d %d %d %d", route->id, route->origin, route->destination,
             route->mode, route->distance, route->duration, route->cost, route->traffic, effective_time(route));
}
