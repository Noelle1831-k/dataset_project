#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

void reg_free(Registry *registry) {
    free(registry->stations);
    free(registry->routes);
    reg_init(registry);
}

static bool reg_grow_stations(Registry *registry) {
    size_t capacity = registry->station_cap == 0 ? 8 : registry->station_cap * 2;
    Station *grown = (Station *)realloc(registry->stations, capacity * sizeof(Station));
    if (grown == NULL) return false;
    registry->stations = grown;
    registry->station_cap = capacity;
    return true;
}

static bool reg_grow_routes(Registry *registry) {
    size_t capacity = registry->route_cap == 0 ? 8 : registry->route_cap * 2;
    Route *grown = (Route *)realloc(registry->routes, capacity * sizeof(Route));
    if (grown == NULL) return false;
    registry->routes = grown;
    registry->route_cap = capacity;
    return true;
}

bool reg_has_any(const Registry *registry, const char *id) {
    return reg_station(registry, id) != NULL || reg_route(registry, id) != NULL;
}

StatusCode reg_add_station(Registry *registry, const Station *station) {
    if (reg_has_any(registry, station->id)) return ST_DUPLICATE;
    if (registry->station_count == registry->station_cap && !reg_grow_stations(registry)) {
        return ST_BAD_ARG;
    }
    registry->stations[registry->station_count++] = *station;
    return ST_OK;
}

StatusCode reg_add_route(Registry *registry, const Route *route) {
    if (reg_has_any(registry, route->id)) return ST_DUPLICATE;
    if (registry->route_count == registry->route_cap && !reg_grow_routes(registry)) {
        return ST_BAD_ARG;
    }
    registry->routes[registry->route_count++] = *route;
    return ST_OK;
}

StatusCode reg_replace_route(Registry *registry, const Route *route) {
    size_t index;
    for (index = 0; index < registry->route_count; index++) {
        if (strcmp(registry->routes[index].id, route->id) == 0) {
            registry->routes[index] = *route;
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

const Station *reg_station(const Registry *registry, const char *id) {
    size_t index;
    if (id == NULL) return NULL;
    for (index = 0; index < registry->station_count; index++) {
        if (strcmp(registry->stations[index].id, id) == 0) return &registry->stations[index];
    }
    return NULL;
}

const Route *reg_route(const Registry *registry, const char *id) {
    size_t index;
    if (id == NULL) return NULL;
    for (index = 0; index < registry->route_count; index++) {
        if (strcmp(registry->routes[index].id, id) == 0) return &registry->routes[index];
    }
    return NULL;
}

void reg_remove_route(Registry *registry, const char *id) {
    size_t index;
    for (index = 0; index < registry->route_count; index++) {
        if (strcmp(registry->routes[index].id, id) == 0) {
            memmove(&registry->routes[index], &registry->routes[index + 1],
                    (registry->route_count - index - 1) * sizeof(Route));
            registry->route_count--;
            return;
        }
    }
}

size_t reg_remove_station(Registry *registry, const char *id) {
    size_t index;
    size_t read_index;
    size_t write_index = 0;
    size_t cascaded = 0;
    for (index = 0; index < registry->station_count; index++) {
        if (strcmp(registry->stations[index].id, id) == 0) {
            memmove(&registry->stations[index], &registry->stations[index + 1],
                    (registry->station_count - index - 1) * sizeof(Station));
            registry->station_count--;
            break;
        }
    }
    for (read_index = 0; read_index < registry->route_count; read_index++) {
        Route *route = &registry->routes[read_index];
        if (strcmp(route->from, id) == 0 || strcmp(route->to, id) == 0) {
            cascaded++;
        } else {
            if (write_index != read_index) registry->routes[write_index] = *route;
            write_index++;
        }
    }
    registry->route_count = write_index;
    return cascaded;
}

StatusCode reg_copy(Registry *target, const Registry *source) {
    size_t station_bytes = source->station_count * sizeof(Station);
    size_t route_bytes = source->route_count * sizeof(Route);
    reg_free(target);
    if (source->station_count > 0) {
        target->stations = (Station *)malloc(station_bytes);
        if (target->stations == NULL) return ST_BAD_ARG;
        memcpy(target->stations, source->stations, station_bytes);
        target->station_count = source->station_count;
        target->station_cap = source->station_count;
    }
    if (source->route_count > 0) {
        target->routes = (Route *)malloc(route_bytes);
        if (target->routes == NULL) {
            free(target->stations);
            reg_init(target);
            return ST_BAD_ARG;
        }
        memcpy(target->routes, source->routes, route_bytes);
        target->route_count = source->route_count;
        target->route_cap = source->route_count;
    }
    return ST_OK;
}
