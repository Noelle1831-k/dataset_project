#include "app.h"
#include <limits.h>

long long edge_cost(const Road *road) {
    long long factor = 10000 + (road->traffic - 1) * 600 + (10 - road->quality) * 400;
    return ((long long)road->distance * factor) / 10000;
}

int matches_filters(const Road *road, int min_quality, int max_traffic) {
    return road->quality >= min_quality && road->traffic <= max_traffic;
}

int is_incident(const Road *road) {
    return road->traffic >= 8 || road->quality <= 3;
}

static int build_path(int node, const int *parent, int *out) {
    int reversed[MAX_NODE];
    int amount = 0;
    int index;
    while (node != -1 && amount < MAX_NODE) {
        reversed[amount] = node;
        amount += 1;
        node = parent[node];
    }
    for (index = 0; index < amount; index += 1) {
        out[index] = reversed[amount - 1 - index];
    }
    return amount;
}

static int path_less(const int *left, int left_len, const int *right, int right_len) {
    int common = left_len < right_len ? left_len : right_len;
    int index;
    for (index = 0; index < common; index += 1) {
        if (left[index] != right[index]) {
            return left[index] < right[index];
        }
    }
    return left_len < right_len;
}

static int state_less(int left, int right, const long long *dist, const int *hops,
    const int *parent, int *path_a, int *path_b) {
    int left_len;
    int right_len;
    if (dist[left] != dist[right]) {
        return dist[left] < dist[right];
    }
    if (hops[left] != hops[right]) {
        return hops[left] < hops[right];
    }
    left_len = build_path(left, parent, path_a);
    right_len = build_path(right, parent, path_b);
    return path_less(path_a, left_len, path_b, right_len);
}

static int candidate_less(int base, int target, const int *parent,
    int *path_a, int *path_b) {
    int base_len = build_path(base, parent, path_a);
    int target_len = build_path(target, parent, path_b);
    path_a[base_len] = target;
    base_len += 1;
    return path_less(path_a, base_len, path_b, target_len);
}

int shortest_path(const Store *store, int src, int dst, long long *cost,
    int *hops, int *path, int *path_len, const char **error) {
    long long dist[MAX_NODE];
    int steps[MAX_NODE];
    int parent[MAX_NODE];
    int done[MAX_NODE];
    int present[MAX_NODE];
    int path_a[MAX_NODE];
    int path_b[MAX_NODE];
    int node_count = 0;
    int done_count = 0;
    int node;
    if (src < 1 || src >= MAX_NODE || dst < 1 || dst >= MAX_NODE) {
        *error = "DOMAIN";
        return 0;
    }
    for (node = 0; node < MAX_NODE; node += 1) {
        dist[node] = LLONG_MAX / 4;
        steps[node] = 0;
        parent[node] = -1;
        done[node] = 0;
        present[node] = 0;
    }
    for (node = 0; node < store->count; node += 1) {
        present[store->roads[node].a] = 1;
        present[store->roads[node].b] = 1;
    }
    for (node = 1; node < MAX_NODE; node += 1) {
        if (present[node]) {
            node_count += 1;
        }
    }
    if (!present[src] || !present[dst]) {
        *error = "NOT_FOUND";
        return 0;
    }
    if (src == dst) {
        path[0] = src;
        *path_len = 1;
        *cost = 0;
        *hops = 0;
        return 1;
    }
    dist[src] = 0;
    while (done_count < node_count) {
        int current = -1;
        int edge;
        for (node = 1; node < MAX_NODE; node += 1) {
            if (!present[node] || done[node] || dist[node] == LLONG_MAX / 4) {
                continue;
            }
            if (current == -1 || state_less(node, current, dist, steps, parent,
                    path_a, path_b)) {
                current = node;
            }
        }
        if (current == -1) {
            break;
        }
        done[current] = 1;
        done_count += 1;
        if (current == dst) {
            break;
        }
        for (edge = 0; edge < store->count; edge += 1) {
            const Road *road = &store->roads[edge];
            int neighbor;
            long long candidate;
            int candidate_hops;
            if (road->a == current) {
                neighbor = road->b;
            } else if (road->b == current) {
                neighbor = road->a;
            } else {
                continue;
            }
            if (done[neighbor]) {
                continue;
            }
            candidate = dist[current] + edge_cost(road);
            candidate_hops = steps[current] + 1;
            if (dist[neighbor] != LLONG_MAX / 4) {
                if (candidate > dist[neighbor]) {
                    continue;
                }
                if (candidate == dist[neighbor] && candidate_hops > steps[neighbor]) {
                    continue;
                }
                if (candidate == dist[neighbor] && candidate_hops == steps[neighbor] &&
                    !candidate_less(current, neighbor, parent, path_a, path_b)) {
                    continue;
                }
            }
            dist[neighbor] = candidate;
            steps[neighbor] = candidate_hops;
            parent[neighbor] = current;
        }
    }
    if (!done[dst]) {
        *error = "NO_ROUTE";
        return 0;
    }
    *path_len = build_path(dst, parent, path);
    *cost = dist[dst];
    *hops = steps[dst];
    return 1;
}
