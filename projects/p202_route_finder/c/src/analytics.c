#include "app.h"

static int find_root(int *parent, int node) {
    while (parent[node] != node) {
        parent[node] = parent[parent[node]];
        node = parent[node];
    }
    return node;
}

static int unite(int *parent, int *rank, int left, int right) {
    int root_a = find_root(parent, left);
    int root_b = find_root(parent, right);
    if (root_a == root_b) {
        return 0;
    }
    if (rank[root_a] < rank[root_b]) {
        int temporary = root_a;
        root_a = root_b;
        root_b = temporary;
    }
    parent[root_b] = root_a;
    if (rank[root_a] == rank[root_b]) {
        rank[root_a] += 1;
    }
    return 1;
}

static int count_components(const Store *store) {
    int parent[MAX_NODE];
    int rank[MAX_NODE];
    int present[MAX_NODE];
    int node_count = 0;
    int components = 0;
    int node;
    int index;
    for (node = 0; node < MAX_NODE; node += 1) {
        parent[node] = node;
        rank[node] = 0;
        present[node] = 0;
    }
    for (index = 0; index < store->count; index += 1) {
        present[store->roads[index].a] = 1;
        present[store->roads[index].b] = 1;
    }
    for (node = 1; node < MAX_NODE; node += 1) {
        if (present[node]) {
            node_count += 1;
        }
    }
    if (node_count == 0) {
        return 0;
    }
    for (index = 0; index < store->count; index += 1) {
        unite(parent, rank, store->roads[index].a, store->roads[index].b);
    }
    for (node = 1; node < MAX_NODE; node += 1) {
        if (present[node] && find_root(parent, node) == node) {
            components += 1;
        }
    }
    return components;
}

Stats network_stats(const Store *store) {
    Stats stats;
    long long total = 0;
    int incidents = 0;
    int node_count = 0;
    int present[MAX_NODE];
    int index;
    int node;
    memset(&stats, 0, sizeof(stats));
    memset(present, 0, sizeof(present));
    stats.roads = store->count;
    if (store->count == 0) {
        return stats;
    }
    stats.minimum = store->roads[0].distance;
    stats.maximum = store->roads[0].distance;
    for (index = 0; index < store->count; index += 1) {
        const Road *road = &store->roads[index];
        total += road->distance;
        if (road->distance < stats.minimum) {
            stats.minimum = road->distance;
        }
        if (road->distance > stats.maximum) {
            stats.maximum = road->distance;
        }
        if (is_incident(road)) {
            incidents += 1;
        }
        present[road->a] = 1;
        present[road->b] = 1;
    }
    for (node = 1; node < MAX_NODE; node += 1) {
        if (present[node]) {
            node_count += 1;
        }
    }
    stats.nodes = node_count;
    stats.total = total;
    stats.average = total / store->count;
    stats.incidents = incidents;
    stats.components = count_components(store);
    return stats;
}
