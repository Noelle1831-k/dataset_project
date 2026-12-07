#include "app.h"

long long edge_weight(const Route *route, const char *mode) {
    if (strcmp(mode, "short") == 0) {
        return route->minutes * (100 + route->traffic);
    }
    if (strcmp(mode, "cheap") == 0) {
        return route->cost * 100 + route->minutes;
    }
    return route->traffic * 100 + route->minutes;
}

void list_routes(const Store *store, char (*tokens)[TOKEN_LEN], int count) {
    if (count != 3 || !valid_city(tokens[1]) || !valid_city(tokens[2])) {
        puts("ERR ARG");
        return;
    }
    int matches = 0;
    for (int i = 0; i < store->count; i += 1) {
        if (strcmp(store->routes[i].origin, tokens[1]) == 0 &&
            strcmp(store->routes[i].dest, tokens[2]) == 0) {
            matches += 1;
        }
    }
    printf("LIST %d\n", matches);
    for (int i = 0; i < store->count; i += 1) {
        const Route *route = &store->routes[i];
        if (strcmp(route->origin, tokens[1]) == 0 &&
            strcmp(route->dest, tokens[2]) == 0) {
            printf("R %d %s %s %lld %lld %lld %lld\n", route->rid,
                   route->origin, route->dest, route->distance,
                   route->minutes, route->cost, route->traffic);
        }
    }
}

typedef struct {
    long long weight;
    long long minutes;
    long long cost;
    int ids[MAX_ROUTES];
    int hops;
    int valid;
} PathState;

static int city_index(char (*cities)[CITY_LEN], int *total, const char *name) {
    for (int i = 0; i < *total; i += 1) {
        if (strcmp(cities[i], name) == 0) {
            return i;
        }
    }
    if (*total >= MAX_CITIES) {
        return -1;
    }
    snprintf(cities[*total], CITY_LEN, "%s", name);
    *total += 1;
    return *total - 1;
}

static int better_path(const PathState *candidate, const PathState *current) {
    if (!current->valid) {
        return 1;
    }
    if (candidate->weight != current->weight) {
        return candidate->weight < current->weight;
    }
    if (candidate->hops != current->hops) {
        return candidate->hops < current->hops;
    }
    for (int i = 0; i < candidate->hops; i += 1) {
        if (candidate->ids[i] != current->ids[i]) {
            return candidate->ids[i] < current->ids[i];
        }
    }
    return 0;
}

void plan_trip(const Store *store, char (*tokens)[TOKEN_LEN], int count) {
    if (count != 4 || !valid_city(tokens[1]) || !valid_city(tokens[2]) ||
        !is_mode(tokens[3])) {
        puts("ERR ARG");
        return;
    }
    if (strcmp(tokens[1], tokens[2]) == 0) {
        puts("ERR SAME_CITY");
        return;
    }
    PathState *states = (PathState *)calloc(MAX_CITIES, sizeof(PathState));
    if (states == NULL) {
        puts("ERR NO_PATH");
        return;
    }
    char cities[MAX_CITIES][CITY_LEN];
    int city_total = 0;
    city_index(cities, &city_total, tokens[1]);
    for (int i = 0; i < store->count; i += 1) {
        city_index(cities, &city_total, store->routes[i].origin);
        city_index(cities, &city_total, store->routes[i].dest);
    }
    int start = city_index(cities, &city_total, tokens[1]);
    int target = city_index(cities, &city_total, tokens[2]);
    states[start].valid = 1;
    int passes = store_city_count(store);
    if (passes < 1) {
        passes = 1;
    }
    for (int pass = 0; pass < passes; pass += 1) {
        int changed = 0;
        for (int i = 0; i < store->count; i += 1) {
            const Route *route = &store->routes[i];
            int from = city_index(cities, &city_total, route->origin);
            int to = city_index(cities, &city_total, route->dest);
            if (from < 0 || to < 0 || !states[from].valid) {
                continue;
            }
            PathState candidate;
            memset(&candidate, 0, sizeof(candidate));
            candidate.weight = states[from].weight + edge_weight(route, tokens[3]);
            candidate.minutes = states[from].minutes + route->minutes;
            candidate.cost = states[from].cost + route->cost;
            candidate.hops = states[from].hops + 1;
            for (int j = 0; j < states[from].hops; j += 1) {
                candidate.ids[j] = states[from].ids[j];
            }
            candidate.ids[states[from].hops] = route->rid;
            if (better_path(&candidate, &states[to])) {
                states[to] = candidate;
                states[to].valid = 1;
                changed = 1;
            }
        }
        if (!changed) {
            break;
        }
    }
    if (target < 0 || !states[target].valid) {
        puts("ERR NO_PATH");
        free(states);
        return;
    }
    const PathState *final = &states[target];
    printf("PLAN %lld %lld %lld %d ", final->weight, final->minutes,
           final->cost, final->hops);
    for (int i = 0; i < final->hops; i += 1) {
        if (i > 0) {
            putchar(',');
        }
        printf("%d", final->ids[i]);
    }
    putchar('\n');
    free(states);
}
