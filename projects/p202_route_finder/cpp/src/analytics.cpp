#include "app.hpp"

using namespace std;

int find_root(map<int, int> &parent, int node) {
    while (parent[node] != node) {
        parent[node] = parent[parent[node]];
        node = parent[node];
    }
    return node;
}

bool unite(map<int, int> &parent, map<int, int> &rank, int left, int right) {
    int root_a = find_root(parent, left);
    int root_b = find_root(parent, right);
    if (root_a == root_b) {
        return false;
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
    return true;
}

int count_components(const Store &store) {
    vector<int> nodes = store.node_ids();
    if (nodes.empty()) {
        return 0;
    }
    map<int, int> parent;
    map<int, int> rank;
    for (int node : nodes) {
        parent[node] = node;
        rank[node] = 0;
    }
    for (const Road &road : store.all()) {
        unite(parent, rank, road.a, road.b);
    }
    set<int> roots;
    for (int node : nodes) {
        roots.insert(find_root(parent, node));
    }
    return static_cast<int>(roots.size());
}

Stats network_stats(const Store &store) {
    vector<Road> roads = store.all();
    int count = static_cast<int>(roads.size());
    if (count == 0) {
        return Stats{0, 0, 0, 0, 0, 0, 0, 0};
    }
    long long total = 0;
    int low = roads[0].distance;
    int high = roads[0].distance;
    int incidents = 0;
    for (const Road &road : roads) {
        total += road.distance;
        low = min(low, road.distance);
        high = max(high, road.distance);
        if (is_incident(road)) {
            incidents += 1;
        }
    }
    return Stats{count, static_cast<int>(store.node_ids().size()), total,
        total / count, low, high, incidents, count_components(store)};
}
