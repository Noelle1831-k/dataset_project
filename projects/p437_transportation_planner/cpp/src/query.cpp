#include "app.hpp"

#include <algorithm>

namespace {

const int MAX_HOPS = 8;
const int EXPANSION_LIMIT = 50000;

bool edge_less(const Route &left, const Route &right) {
    if (left.dur != right.dur) {
        return left.dur < right.dur;
    }
    if (left.cost != right.cost) {
        return left.cost < right.cost;
    }
    return left.rid < right.rid;
}

class Search {
public:
    const AdjTable &table;
    std::string dst;
    long long max_min;
    long long budget;
    bool found;
    long long best_cost;
    long long best_dur;
    int best_hops;
    std::string best_path;
    int explored;
    std::map<std::string, bool> visited;

    Search(const AdjTable &edges, const std::string &target, long long limit_min,
           long long limit_cost)
        : table(edges), dst(target), max_min(limit_min), budget(limit_cost),
          found(false), best_cost(0), best_dur(0), best_hops(0), explored(0) {
    }

    bool better(long long cost, long long dur, int hops, const std::string &path) {
        if (!found) {
            return true;
        }
        if (cost != best_cost) {
            return cost < best_cost;
        }
        if (dur != best_dur) {
            return dur < best_dur;
        }
        if (hops != best_hops) {
            return hops < best_hops;
        }
        return path < best_path;
    }

    void walk(const std::string &node, int hops, long long cost, long long dur,
              std::vector<std::string> &path) {
        if (explored >= EXPANSION_LIMIT) {
            return;
        }
        if (node == dst && hops > 0) {
            std::string joined;
            for (std::size_t index = 0; index < path.size(); ++index) {
                if (index > 0) {
                    joined += ",";
                }
                joined += path[index];
            }
            if (better(cost, dur, hops, joined)) {
                found = true;
                best_cost = cost;
                best_dur = dur;
                best_hops = hops;
                best_path = joined;
            }
            return;
        }
        if (hops >= MAX_HOPS) {
            return;
        }
        AdjTable::const_iterator edges = table.find(node);
        if (edges == table.end()) {
            return;
        }
        for (std::size_t index = 0; index < edges->second.size(); ++index) {
            if (explored >= EXPANSION_LIMIT) {
                break;
            }
            const Route &route = edges->second[index];
            explored += 1;
            long long next_cost = cost + route.cost;
            long long next_dur = dur + route.dur;
            if (next_cost > budget || next_dur > max_min) {
                continue;
            }
            std::map<std::string, bool>::iterator seen = visited.find(route.dst);
            if (seen != visited.end() && seen->second) {
                continue;
            }
            visited[route.dst] = true;
            path.push_back(route.rid);
            walk(route.dst, hops + 1, next_cost, next_dur, path);
            path.pop_back();
            visited.erase(route.dst);
        }
    }
};

}  // namespace

std::vector<Route> by_mode(const Store &state, const std::string &mode) {
    std::vector<Route> picked;
    for (std::map<std::string, Route>::const_iterator it = state.routes.begin();
         it != state.routes.end(); ++it) {
        if (mode == "ALL" || it->second.mode == mode) {
            picked.push_back(it->second);
        }
    }
    return picked;
}

std::vector<Route> by_duration(const Store &state, long long max_min) {
    std::vector<Route> picked;
    for (std::map<std::string, Route>::const_iterator it = state.routes.begin();
         it != state.routes.end(); ++it) {
        if (it->second.dur <= max_min) {
            picked.push_back(it->second);
        }
    }
    return picked;
}

AdjTable &adjacency(Store &state) {
    if (state.graph_valid) {
        return state.graph;
    }
    state.graph.clear();
    for (std::map<std::string, Route>::iterator it = state.routes.begin();
         it != state.routes.end(); ++it) {
        state.graph[it->second.src].push_back(it->second.clone());
    }
    for (AdjTable::iterator it = state.graph.begin(); it != state.graph.end(); ++it) {
        std::sort(it->second.begin(), it->second.end(), edge_less);
    }
    state.graph_valid = true;
    return state.graph;
}

std::string plan_trip(Store &state, const std::string &src, const std::string &dst,
                      long long max_min, long long budget) {
    std::string left = upper_copy(src);
    std::string right = upper_copy(dst);
    if (left == right) {
        return "OK PLAN 0 0 0 -";
    }
    AdjTable &table = adjacency(state);
    Search search(table, right, max_min, budget);
    search.visited[left] = true;
    std::vector<std::string> path;
    search.walk(left, 0, 0, 0, path);
    if (!search.found) {
        return "ERR NO_ROUTE";
    }
    return "OK PLAN " + std::to_string(search.best_hops) + " " +
           std::to_string(search.best_cost) + " " +
           std::to_string(search.best_dur) + " " + search.best_path;
}
