#include "app.h"

static PlanState layers[MAX_HOPS + 1][MAX_STOPS];

static void build_key(int criterion, const int totals[4], int key[4]) {
    if (criterion == CRIT_FARE) {
        key[0] = totals[1];
        key[1] = totals[0];
        key[2] = totals[2];
        key[3] = totals[3];
        return;
    }
    if (criterion == CRIT_DIST) {
        key[0] = totals[2];
        key[1] = totals[0];
        key[2] = totals[1];
        key[3] = totals[3];
        return;
    }
    key[0] = totals[0];
    key[1] = totals[1];
    key[2] = totals[2];
    key[3] = totals[3];
}

static bool vector_less(const int left[4], const int right[4]) {
    for (int index = 0; index < 4; index += 1) {
        if (left[index] != right[index]) {
            return left[index] < right[index];
        }
    }
    return false;
}

static bool path_less(const PlanState *left, const PlanState *right) {
    int limit = left->path_len < right->path_len ? left->path_len : right->path_len;
    for (int index = 0; index < limit; index += 1) {
        int compare = strcmp(left->path[index], right->path[index]);
        if (compare != 0) {
            return compare < 0;
        }
    }
    return left->path_len < right->path_len;
}

static bool better(int criterion, const PlanState *left, const PlanState *right) {
    int left_key[4];
    int right_key[4];
    build_key(criterion, left->totals, left_key);
    build_key(criterion, right->totals, right_key);
    if (vector_less(left_key, right_key)) {
        return true;
    }
    if (vector_less(right_key, left_key)) {
        return false;
    }
    return path_less(left, right);
}

static bool route_before(const Route *left, const Route *right) {
    if (left->minutes != right->minutes) {
        return left->minutes < right->minutes;
    }
    if (left->fare != right->fare) {
        return left->fare < right->fare;
    }
    return strcmp(left->id, right->id) < 0;
}

bool plan_journey(const Store *store, const char *source, const char *destination,
                  int criterion, int max_hops, PlanState *result) {
    int source_index = store_find_stop(store, source);
    int destination_index = store_find_stop(store, destination);
    if (source_index < 0 || destination_index < 0) {
        return false;
    }
    for (int hop = 0; hop <= MAX_HOPS; hop += 1) {
        for (int stop = 0; stop < MAX_STOPS; stop += 1) {
            layers[hop][stop].valid = 0;
        }
    }
    layers[0][source_index].valid = 1;
    layers[0][source_index].totals[0] = 0;
    layers[0][source_index].totals[1] = 0;
    layers[0][source_index].totals[2] = 0;
    layers[0][source_index].totals[3] = 0;
    layers[0][source_index].path_len = 0;
    for (int hop = 1; hop <= max_hops; hop += 1) {
        for (int index = 0; index < store->route_count; index += 1) {
            const Route *route = &store->routes[index];
            int from_index = store_find_stop(store, route->from);
            if (from_index < 0 || !layers[hop - 1][from_index].valid) {
                continue;
            }
            int to_index = store_find_stop(store, route->to);
            if (to_index < 0) {
                continue;
            }
            PlanState candidate = layers[hop - 1][from_index];
            candidate.totals[0] += route->minutes;
            candidate.totals[1] += route->fare;
            candidate.totals[2] += route->dist;
            candidate.totals[3] = hop;
            copy_id(candidate.path[candidate.path_len], route->id);
            candidate.path_len += 1;
            PlanState *seen = &layers[hop][to_index];
            if (!seen->valid || better(criterion, &candidate, seen)) {
                *seen = candidate;
            }
        }
    }
    bool found = false;
    for (int hop = 0; hop <= max_hops; hop += 1) {
        PlanState *node = &layers[hop][destination_index];
        if (!node->valid) {
            continue;
        }
        if (!found || better(criterion, node, result)) {
            *result = *node;
            found = true;
        }
    }
    return found;
}

int query_departures(const Store *store, const char *stop_id, int max_minutes,
                     Route *rows, int capacity) {
    int count = 0;
    for (int index = 0; index < store->route_count; index += 1) {
        const Route *route = &store->routes[index];
        if (strcmp(route->from, stop_id) != 0) {
            continue;
        }
        if (route->minutes > max_minutes) {
            continue;
        }
        if (count >= capacity) {
            break;
        }
        rows[count] = *route;
        count += 1;
    }
    for (int index = 1; index < count; index += 1) {
        Route key = rows[index];
        int cursor = index - 1;
        while (cursor >= 0 && route_before(&key, &rows[cursor])) {
            rows[cursor + 1] = rows[cursor];
            cursor -= 1;
        }
        rows[cursor + 1] = key;
    }
    return count;
}
