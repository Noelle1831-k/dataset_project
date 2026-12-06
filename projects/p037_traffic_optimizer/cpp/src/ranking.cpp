#include "app.hpp"
#include <set>

long long edge_time(const Road &road) {
    long long effective = static_cast<long long>(road.speed) * (10 - road.congestion) / 10;
    if (effective < 1) {
        effective = 1;
    }
    long long free_flow =
        (static_cast<long long>(road.distance) * 3600 + effective - 1) / effective;
    return free_flow + 300LL * road.accidents;
}

long long edge_cost(const Road &road, const std::string &mode) {
    if (mode == "shortest") {
        return road.distance;
    }
    if (mode == "balanced") {
        return static_cast<long long>(road.distance) * 100 + edge_time(road);
    }
    return edge_time(road);
}

struct QueueState {
    long long cost;
    int hops;
    std::string path;
    int node;
};

struct StateGreater {
    bool operator()(const QueueState &a, const QueueState &b) const {
        if (a.cost != b.cost) {
            return a.cost > b.cost;
        }
        if (a.hops != b.hops) {
            return a.hops > b.hops;
        }
        if (a.path != b.path) {
            return a.path > b.path;
        }
        return a.node > b.node;
    }
};

Route best_route(Store &store, int start, int finish, const std::string &mode) {
    Route route;
    route.found = false;
    route.cost = 0;
    route.distance = 0;
    route.time = 0;
    route.hops = 0;
    if (start == finish) {
        route.found = true;
        route.path = std::to_string(start);
        return route;
    }
    const long long INF = LLONG_MAX / 4;
    long long costs[MAX_NODE + 1];
    int hops[MAX_NODE + 1];
    std::string paths[MAX_NODE + 1];
    int previous[MAX_NODE + 1];
    int previous_road[MAX_NODE + 1];
    for (int i = 0; i <= MAX_NODE; i += 1) {
        costs[i] = INF;
        hops[i] = INF_HOPS;
        paths[i] = "";
        previous[i] = 0;
        previous_road[i] = 0;
    }
    costs[start] = 0;
    hops[start] = 0;
    paths[start] = std::to_string(start);
    std::priority_queue<QueueState, std::vector<QueueState>, StateGreater> queue;
    queue.push({0, 0, paths[start], start});
    while (!queue.empty()) {
        QueueState current = queue.top();
        queue.pop();
        int node = current.node;
        if (current.cost != costs[node] || current.hops != hops[node] ||
            current.path != paths[node]) {
            continue;
        }
        if (node == finish) {
            break;
        }
        for (const Road &road : store.roads) {
            if (!road.active || road.src != node) {
                continue;
            }
            int target = road.dst;
            long long new_cost = current.cost + edge_cost(road, mode);
            int new_hops = current.hops + 1;
            std::string new_path = current.path + ">" + std::to_string(target);
            bool better = false;
            if (new_cost != costs[target]) {
                better = new_cost < costs[target];
            } else if (new_hops != hops[target]) {
                better = new_hops < hops[target];
            } else {
                better = new_path < paths[target];
            }
            if (better) {
                costs[target] = new_cost;
                hops[target] = new_hops;
                paths[target] = new_path;
                previous[target] = node;
                previous_road[target] = road.road_id;
                queue.push({new_cost, new_hops, new_path, target});
            }
        }
    }
    if (costs[finish] == INF) {
        return route;
    }
    std::vector<int> road_ids;
    long long total_distance = 0;
    long long total_time = 0;
    int cursor = finish;
    while (cursor != start) {
        int road_id = previous_road[cursor];
        int index = store.find(road_id);
        if (index < 0) {
            return route;
        }
        const Road &road = store.roads[index];
        road_ids.push_back(road_id);
        total_distance += road.distance;
        total_time += edge_time(road);
        cursor = previous[cursor];
    }
    std::reverse(road_ids.begin(), road_ids.end());
    route.found = true;
    route.cost = costs[finish];
    route.distance = total_distance;
    route.time = total_time;
    route.hops = hops[finish];
    route.path = paths[finish];
    route.roads = road_ids;
    return route;
}

static std::string route_error(const std::vector<std::string> &args, int &start, int &finish,
                               std::string &mode) {
    if (!argument_count(args, 3)) {
        return "ERR ARGS";
    }
    long long first = 0;
    long long second = 0;
    if (!parse_int_token(args[0], first) || !parse_int_token(args[1], second)) {
        return "ERR ARGS";
    }
    if (!in_range(first, 1, MAX_NODE) || !in_range(second, 1, MAX_NODE)) {
        return "ERR RANGE";
    }
    if (!valid_mode(args[2])) {
        return "ERR MODE";
    }
    start = static_cast<int>(first);
    finish = static_cast<int>(second);
    mode = args[2];
    return "";
}

std::string cmd_route(Store &store, const std::vector<std::string> &args) {
    int start = 0;
    int finish = 0;
    std::string mode;
    std::string error = route_error(args, start, finish, mode);
    if (!error.empty()) {
        return error;
    }
    Route route = best_route(store, start, finish, mode);
    if (!route.found) {
        return "ERR NOPATH";
    }
    return "ROUTE " + std::to_string(route.cost) + " " + std::to_string(route.distance) + " " +
           std::to_string(route.time) + " " + route.path;
}

std::string cmd_alt(Store &store, const std::vector<std::string> &args) {
    int start = 0;
    int finish = 0;
    std::string mode;
    std::string error = route_error(args, start, finish, mode);
    if (!error.empty()) {
        return error;
    }
    Route best = best_route(store, start, finish, mode);
    if (!best.found) {
        return "ERR NOPATH";
    }
    std::vector<Route> candidates;
    std::set<std::string> seen;
    seen.insert(best.path);
    for (int road_id : best.roads) {
        int index = store.find(road_id);
        if (index < 0) {
            continue;
        }
        store.roads[index].active = false;
        Route alternative = best_route(store, start, finish, mode);
        store.roads[index].active = true;
        if (alternative.found && seen.find(alternative.path) == seen.end()) {
            seen.insert(alternative.path);
            candidates.push_back(alternative);
        }
    }
    std::sort(candidates.begin(), candidates.end(), [](const Route &a, const Route &b) {
        if (a.cost != b.cost) {
            return a.cost < b.cost;
        }
        if (a.hops != b.hops) {
            return a.hops < b.hops;
        }
        return a.path < b.path;
    });
    int selected = static_cast<int>(candidates.size());
    if (selected > 2) {
        selected = 2;
    }
    std::ostringstream output;
    output << "ALT " << selected;
    for (int i = 0; i < selected; i += 1) {
        const Route &route = candidates[i];
        output << " " << route.cost << " " << route.distance << " " << route.time << " "
               << route.path;
    }
    return output.str();
}
