#include "app.h"

static char path_text[MAX_NODE + 1][MAX_PATH_LEN];

long long edge_time(const struct Road *road) {
    long long effective = (long long)road->speed * (10 - road->congestion) / 10;
    if (effective < 1) {
        effective = 1;
    }
    long long free_flow = ((long long)road->distance * 3600 + effective - 1) / effective;
    return free_flow + 300LL * road->accidents;
}

long long edge_cost(const struct Road *road, const char *mode) {
    if (strcmp(mode, "shortest") == 0) {
        return road->distance;
    }
    if (strcmp(mode, "balanced") == 0) {
        return (long long)road->distance * 100 + edge_time(road);
    }
    return edge_time(road);
}

static int label_less(int left, int right, const long long *costs, const int *hops) {
    if (costs[left] != costs[right]) {
        return costs[left] < costs[right];
    }
    if (hops[left] != hops[right]) {
        return hops[left] < hops[right];
    }
    int compare = strcmp(path_text[left], path_text[right]);
    if (compare != 0) {
        return compare < 0;
    }
    return left < right;
}

void best_route(struct Store *store, int start, int finish, const char *mode,
                struct Route *route) {
    route->found = false;
    route->cost = 0;
    route->distance = 0;
    route->time = 0;
    route->hops = 0;
    route->road_count = 0;
    route->path[0] = '\0';
    if (start == finish) {
        route->found = true;
        snprintf(route->path, MAX_PATH_LEN, "%d", start);
        return;
    }
    long long costs[MAX_NODE + 1];
    int hops[MAX_NODE + 1];
    int previous[MAX_NODE + 1];
    int previous_road[MAX_NODE + 1];
    bool used[MAX_NODE + 1];
    int node = 0;
    while (node <= MAX_NODE) {
        costs[node] = INF_COST;
        hops[node] = INF_HOPS;
        previous[node] = 0;
        previous_road[node] = 0;
        used[node] = false;
        path_text[node][0] = '\0';
        node += 1;
    }
    costs[start] = 0;
    hops[start] = 0;
    snprintf(path_text[start], MAX_PATH_LEN, "%d", start);
    int iteration = 0;
    while (iteration < MAX_NODE) {
        int selected = -1;
        node = 1;
        while (node <= MAX_NODE) {
            if (!used[node] && costs[node] < INF_COST) {
                if (selected < 0 || label_less(node, selected, costs, hops)) {
                    selected = node;
                }
            }
            node += 1;
        }
        if (selected < 0) {
            break;
        }
        used[selected] = true;
        if (selected == finish) {
            break;
        }
        int index = 0;
        while (index < store->count) {
            const struct Road *road = &store->roads[index];
            if (road->active && road->src == selected && !used[road->dst]) {
                int target = road->dst;
                long long new_cost = costs[selected] + edge_cost(road, mode);
                int new_hops = hops[selected] + 1;
                char new_path[MAX_PATH_LEN];
                snprintf(new_path, MAX_PATH_LEN, "%s>%d", path_text[selected], target);
                int compare = strcmp(new_path, path_text[target]);
                bool better = false;
                if (new_cost != costs[target]) {
                    better = new_cost < costs[target];
                } else if (new_hops != hops[target]) {
                    better = new_hops < hops[target];
                } else {
                    better = compare < 0;
                }
                if (better) {
                    costs[target] = new_cost;
                    hops[target] = new_hops;
                    memcpy(path_text[target], new_path, strlen(new_path) + 1);
                    previous[target] = selected;
                    previous_road[target] = road->road_id;
                }
            }
            index += 1;
        }
        iteration += 1;
    }
    if (costs[finish] >= INF_COST) {
        return;
    }
    long long total_distance = 0;
    long long total_time = 0;
    int cursor = finish;
    int count = 0;
    while (cursor != start) {
        int road_id = previous_road[cursor];
        int index = store_find(store, road_id);
        if (index < 0) {
            return;
        }
        const struct Road *road = &store->roads[index];
        route->roads[count] = road_id;
        count += 1;
        total_distance += road->distance;
        total_time += edge_time(road);
        cursor = previous[cursor];
    }
    int left = 0;
    int right = count - 1;
    while (left < right) {
        int swap = route->roads[left];
        route->roads[left] = route->roads[right];
        route->roads[right] = swap;
        left += 1;
        right -= 1;
    }
    route->found = true;
    route->cost = costs[finish];
    route->distance = total_distance;
    route->time = total_time;
    route->hops = hops[finish];
    route->road_count = count;
    memcpy(route->path, path_text[finish], strlen(path_text[finish]) + 1);
}

static int parse_route_request(char **args, int argc, int *start, int *finish,
                               const char **mode, char *out, size_t cap) {
    if (!argument_count(argc, 3)) {
        set_output(out, cap, "ERR ARGS");
        return 0;
    }
    long long first = 0;
    long long second = 0;
    if (!parse_int_token(args[0], &first) || !parse_int_token(args[1], &second)) {
        set_output(out, cap, "ERR ARGS");
        return 0;
    }
    if (!in_range(first, 1, MAX_NODE) || !in_range(second, 1, MAX_NODE)) {
        set_output(out, cap, "ERR RANGE");
        return 0;
    }
    if (!valid_mode(args[2])) {
        set_output(out, cap, "ERR MODE");
        return 0;
    }
    *start = (int)first;
    *finish = (int)second;
    *mode = args[2];
    return 1;
}

void cmd_route(struct Store *store, char **args, int argc, char *out, size_t cap) {
    int start = 0;
    int finish = 0;
    const char *mode = NULL;
    if (!parse_route_request(args, argc, &start, &finish, &mode, out, cap)) {
        return;
    }
    struct Route route;
    best_route(store, start, finish, mode, &route);
    if (!route.found) {
        set_output(out, cap, "ERR NOPATH");
        return;
    }
    append_output(out, cap, "ROUTE %lld %lld %lld %s", route.cost, route.distance, route.time,
                  route.path);
}

static int route_better(const struct Route *left, const struct Route *right) {
    if (left->cost != right->cost) {
        return left->cost < right->cost;
    }
    if (left->hops != right->hops) {
        return left->hops < right->hops;
    }
    return strcmp(left->path, right->path) < 0;
}

void cmd_alt(struct Store *store, char **args, int argc, char *out, size_t cap) {
    int start = 0;
    int finish = 0;
    const char *mode = NULL;
    if (!parse_route_request(args, argc, &start, &finish, &mode, out, cap)) {
        return;
    }
    struct Route best;
    best_route(store, start, finish, mode, &best);
    if (!best.found) {
        set_output(out, cap, "ERR NOPATH");
        return;
    }
    struct Route first;
    struct Route second;
    struct Route alternative;
    first.found = false;
    second.found = false;
    int i = 0;
    while (i < best.road_count) {
        int index = store_find(store, best.roads[i]);
        if (index >= 0) {
            store->roads[index].active = false;
            best_route(store, start, finish, mode, &alternative);
            store->roads[index].active = true;
            if (alternative.found) {
                bool duplicate = strcmp(best.path, alternative.path) == 0;
                if (first.found && strcmp(first.path, alternative.path) == 0) {
                    duplicate = true;
                }
                if (second.found && strcmp(second.path, alternative.path) == 0) {
                    duplicate = true;
                }
                if (!duplicate) {
                    if (!first.found || route_better(&alternative, &first)) {
                        second = first;
                        first = alternative;
                    } else if (!second.found || route_better(&alternative, &second)) {
                        second = alternative;
                    }
                }
            }
        }
        i += 1;
    }
    int selected = 0;
    if (first.found) {
        selected += 1;
    }
    if (second.found) {
        selected += 1;
    }
    append_output(out, cap, "ALT %d", selected);
    if (first.found) {
        append_output(out, cap, " %lld %lld %lld %s", first.cost, first.distance, first.time,
                      first.path);
    }
    if (second.found) {
        append_output(out, cap, " %lld %lld %lld %s", second.cost, second.distance, second.time,
                      second.path);
    }
}
