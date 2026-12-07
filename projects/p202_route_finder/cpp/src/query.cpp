#include "app.hpp"

using namespace std;

long long edge_cost(const Road &road) {
    long long factor = 10000 + (road.traffic - 1) * 600 + (10 - road.quality) * 400;
    return (static_cast<long long>(road.distance) * factor) / 10000;
}

bool matches_filters(const Road &road, int min_quality, int max_traffic) {
    return road.quality >= min_quality && road.traffic <= max_traffic;
}

bool is_incident(const Road &road) {
    return road.traffic >= 8 || road.quality <= 3;
}

bool state_less(const PathState &left, const PathState &right) {
    if (left.cost != right.cost) {
        return left.cost < right.cost;
    }
    if (left.hops != right.hops) {
        return left.hops < right.hops;
    }
    size_t common = min(left.path.size(), right.path.size());
    for (size_t index = 0; index < common; index += 1) {
        if (left.path[index] != right.path[index]) {
            return left.path[index] < right.path[index];
        }
    }
    return left.path.size() < right.path.size();
}

PathResult shortest_path(const Store &store, int src, int dst) {
    vector<int> nodes = store.node_ids();
    bool has_src = find(nodes.begin(), nodes.end(), src) != nodes.end();
    bool has_dst = find(nodes.begin(), nodes.end(), dst) != nodes.end();
    if (!has_src || !has_dst) {
        return PathResult{false, "NOT_FOUND", 0, 0, {}};
    }
    if (src == dst) {
        return PathResult{true, "", 0, 0, vector<int>{src}};
    }
    auto graph = store.adjacency();
    map<int, PathState> best;
    best[src] = PathState{0, 0, vector<int>{src}};
    set<int> done;
    while (static_cast<int>(done.size()) < static_cast<int>(nodes.size())) {
        int current = -1;
        for (int node : nodes) {
            if (done.count(node) != 0 || best.count(node) == 0) {
                continue;
            }
            if (current == -1 || state_less(best[node], best[current])) {
                current = node;
            }
        }
        if (current == -1) {
            break;
        }
        done.insert(current);
        if (current == dst) {
            break;
        }
        PathState base = best[current];
        for (const auto &edge : graph[current]) {
            int neighbor = edge.first;
            if (done.count(neighbor) != 0) {
                continue;
            }
            PathState candidate = base;
            candidate.cost += edge_cost(edge.second);
            candidate.hops += 1;
            candidate.path.push_back(neighbor);
            if (best.count(neighbor) == 0 || state_less(candidate, best[neighbor])) {
                best[neighbor] = candidate;
            }
        }
    }
    if (best.count(dst) == 0 || done.count(dst) == 0) {
        return PathResult{false, "NO_ROUTE", 0, 0, {}};
    }
    PathState answer = best[dst];
    return PathResult{true, "", answer.cost, answer.hops, answer.path};
}
