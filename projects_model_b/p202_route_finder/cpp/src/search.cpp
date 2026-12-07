#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
struct State {
    i64 cost = 0;
    int hops = 0;
    vector<string> path;
    string node;
};

struct StateCompare {
    bool operator()(const State& a, const State& b) const {
        if (a.cost != b.cost) return a.cost > b.cost;
        if (a.hops != b.hops) return a.hops > b.hops;
        const size_t common = min(a.path.size(), b.path.size());
        for (size_t i = 0; i < common; ++i) {
            if (a.path[i] != b.path[i]) return a.path[i] > b.path[i];
        }
        if (a.path.size() != b.path.size()) return a.path.size() > b.path.size();
        return a.node > b.node;
    }
};

bool path_less(const vector<string>& a, const vector<string>& b) {
    const size_t common = min(a.size(), b.size());
    for (size_t i = 0; i < common; ++i) {
        if (a[i] != b[i]) return a[i] < b[i];
    }
    return a.size() < b.size();
}

bool path_equal(const vector<string>& a, const vector<string>& b) {
    return a == b;
}
}  // namespace

i64 engine::route_weight(const Road& road, const string& mode) {
    if (mode == "distance") return road.distance;
    if (mode == "time") return road.distance * (100 + road.traffic);
    return road.distance * (101 - road.quality);
}

bool engine::find_route(const Repository& repository, const string& start,
                        const string& goal, const string& mode,
                        RouteResult& result) {
    if (start == goal) {
        result = RouteResult{0, 0, 0, vector<string>{start}};
        return true;
    }
    unordered_map<string, i64> best_cost;
    unordered_map<string, int> best_hops;
    unordered_map<string, vector<string>> best_path;
    priority_queue<State, vector<State>, StateCompare> queue;
    best_cost[start] = 0;
    best_hops[start] = 0;
    best_path[start] = vector<string>();
    State first;
    first.node = start;
    queue.push(first);
    while (!queue.empty()) {
        const State state = queue.top();
        queue.pop();
        const auto cost = best_cost.find(state.node);
        const auto hops = best_hops.find(state.node);
        const auto path = best_path.find(state.node);
        if (cost == best_cost.end() || hops == best_hops.end()
                || path == best_path.end() || state.cost != cost->second
                || state.hops != hops->second || !path_equal(state.path, path->second)) {
            continue;
        }
        if (state.node == goal) break;
        for (const Road& road : repository.outgoing(state.node)) {
            const string& nxt = road.to;
            const i64 ncost = state.cost + route_weight(road, mode);
            const int nhops = state.hops + 1;
            vector<string> npath = state.path;
            npath.push_back(road.id);
            bool better = best_cost.find(nxt) == best_cost.end();
            if (!better) {
                if (ncost != best_cost[nxt]) {
                    better = ncost < best_cost[nxt];
                } else if (nhops != best_hops[nxt]) {
                    better = nhops < best_hops[nxt];
                } else {
                    better = path_less(npath, best_path[nxt]);
                }
            }
            if (better) {
                best_cost[nxt] = ncost;
                best_hops[nxt] = nhops;
                best_path[nxt] = npath;
                State candidate;
                candidate.cost = ncost;
                candidate.hops = nhops;
                candidate.path = npath;
                candidate.node = nxt;
                queue.push(candidate);
            }
        }
    }
    const auto goal_cost = best_cost.find(goal);
    if (goal_cost == best_cost.end()) return false;
    result.cost = goal_cost->second;
    result.hops = best_hops[goal];
    result.nodes.push_back(start);
    for (const string& rid : best_path[goal]) {
        const Road* road = repository.find(rid);
        if (road == nullptr) return false;
        result.nodes.push_back(road->to);
        result.distance += road->distance;
    }
    return true;
}

vector<Road> engine::filter_roads(const Repository& repository,
                                  const FilterCriteria& criteria) {
    vector<Road> rows;
    for (const Road& road : repository.all_roads()) {
        if (criteria.has_from && road.from != criteria.from_node) continue;
        if (criteria.has_to && road.to != criteria.to_node) continue;
        if (road.quality < criteria.min_quality) continue;
        if (road.traffic > criteria.max_traffic) continue;
        rows.push_back(road);
    }
    sort(rows.begin(), rows.end(), [](const Road& a, const Road& b) {
        if (a.quality != b.quality) return a.quality > b.quality;
        if (a.traffic != b.traffic) return a.traffic < b.traffic;
        if (a.distance != b.distance) return a.distance < b.distance;
        return a.id < b.id;
    });
    const size_t limit = static_cast<size_t>(criteria.limit);
    if (rows.size() > limit) rows.resize(limit);
    return rows;
}

vector<RankItem> engine::leaderboard(const Repository& repository,
                                     const string& mode, i64 limit) {
    vector<RankItem> items;
    for (const Road& road : repository.all_roads()) {
        items.push_back(RankItem{road, score_for_mode(road, mode)});
    }
    sort(items.begin(), items.end(), [](const RankItem& a, const RankItem& b) {
        if (a.score != b.score) return a.score > b.score;
        if (a.road.quality != b.road.quality) return a.road.quality > b.road.quality;
        if (a.road.traffic != b.road.traffic) return a.road.traffic < b.road.traffic;
        if (a.road.distance != b.road.distance) return a.road.distance < b.road.distance;
        return a.road.id < b.road.id;
    });
    if (static_cast<i64>(items.size()) > limit) {
        items.resize(static_cast<size_t>(limit));
    }
    return items;
}
