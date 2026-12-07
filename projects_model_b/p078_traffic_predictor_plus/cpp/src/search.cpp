#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

using Graph = map<string, vector<Segment>>;

Graph build_graph(const Registry &repository) {
    Graph graph;
    for (const Segment &segment : repository.values()) {
        if (segment.status == CLOSED) {
            continue;
        }
        graph[segment.origin].push_back(segment);
    }
    for (auto &item : graph) {
        sort(item.second.begin(), item.second.end(),
             [](const Segment &left, const Segment &right) {
                 if (left.dest != right.dest) {
                     return left.dest < right.dest;
                 }
                 return left.sid < right.sid;
             });
    }
    return graph;
}

string pick_node(const map<string, i64> &distances, const map<string, i64> &hops,
                 const set<string> &visited) {
    string best;
    bool have_best = false;
    for (const auto &item : distances) {
        if (visited.count(item.first) != 0) {
            continue;
        }
        if (!have_best || item.second < distances.at(best) ||
            (item.second == distances.at(best) && hops.at(item.first) < hops.at(best)) ||
            (item.second == distances.at(best) && hops.at(item.first) == hops.at(best) &&
             item.first < best)) {
            best = item.first;
            have_best = true;
        }
    }
    return best;
}

}  // namespace

vector<string> srch_forecast(const Registry &repository, const Pairs &pairs) {
    lex_reject_extra(pairs, {"id", "horizon"});
    const string sid = lex_id(pairs, "id");
    const i64 horizon = lex_int(pairs, "horizon", 1, 24, false, 1);
    const Segment &segment = repository.get(sid);
    const i64 volume = dom_demand_volume(segment, horizon);
    const i64 score = dom_congestion_bps(segment, horizon);
    const i64 delay = dom_delay_sec(segment, horizon);
    const i64 pressure = min<i64>(10000, (volume * 10000) / segment.capacity_vph);
    return {"PREDICT id=" + segment.sid + " horizon=" + to_string(horizon) +
            " volume=" + to_string(volume) +
            " base_sec=" + to_string(dom_base_time_sec(segment)) +
            " pressure_bps=" + to_string(pressure) +
            " congestion_bps=" + to_string(score) +
            " delay_sec=" + to_string(delay) +
            " level=" + dom_level_name(score)};
}

vector<string> srch_route(const Registry &repository, const Pairs &pairs) {
    lex_reject_extra(pairs, {"from", "to", "horizon"});
    const string origin = lex_id(pairs, "from");
    const string dest = lex_id(pairs, "to");
    const i64 horizon = lex_int(pairs, "horizon", 1, 24, false, 1);
    if (origin == dest) {
        return {"ROUTE from=" + origin + " to=" + dest +
                " segments=0 time_sec=0 distance_m=0 path=-"};
    }
    const Graph graph = build_graph(repository);
    if (graph.count(origin) == 0) {
        throw EngineError("NOT_FOUND");
    }
    map<string, i64> distances;
    map<string, i64> hops;
    map<string, pair<string, Segment>> previous;
    set<string> visited;
    distances[origin] = 0;
    hops[origin] = 0;
    while (true) {
        const string node = pick_node(distances, hops, visited);
        if (node.empty() || node == dest) {
            break;
        }
        visited.insert(node);
        const auto adjacency = graph.find(node);
        if (adjacency == graph.end()) {
            continue;
        }
        for (const Segment &edge : adjacency->second) {
            const i64 candidate = distances[node] + dom_delay_sec(edge, horizon);
            const i64 candidate_hops = hops[node] + 1;
            const auto known = distances.find(edge.dest);
            if (known == distances.end() || candidate < known->second ||
                (candidate == known->second && candidate_hops < hops[edge.dest])) {
                distances[edge.dest] = candidate;
                hops[edge.dest] = candidate_hops;
                previous[edge.dest] = {node, edge};
            }
        }
    }
    if (distances.count(dest) == 0) {
        throw EngineError("NOT_FOUND");
    }
    vector<Segment> path;
    string cursor = dest;
    while (cursor != origin) {
        const auto step = previous.at(cursor);
        path.push_back(step.second);
        cursor = step.first;
    }
    reverse(path.begin(), path.end());
    i64 distance = 0;
    string labels;
    for (size_t index = 0; index < path.size(); ++index) {
        distance += path[index].length_m;
        if (index != 0) {
            labels += ">";
        }
        labels += path[index].sid;
    }
    return {"ROUTE from=" + origin + " to=" + dest +
            " segments=" + to_string(path.size()) +
            " time_sec=" + to_string(distances.at(dest)) +
            " distance_m=" + to_string(distance) + " path=" + labels};
}

vector<string> srch_report(const Registry &repository, const Pairs &pairs) {
    lex_reject_extra(pairs, {"status", "min_congestion", "sort", "limit"});
    const i64 wanted_status = lex_status(pairs, -1);
    const i64 threshold = lex_int(pairs, "min_congestion", 0, 10000, false, 0);
    const string order = pairs.count("sort") != 0 ? pairs.at("sort") : "id";
    if (order != "id" && order != "congestion" && order != "delay" && order != "volume") {
        throw EngineError("BOUNDS");
    }
    const i64 limit = lex_int(pairs, "limit", 1, 100, false, 10);
    vector<Segment> chosen;
    for (const Segment &segment : repository.values()) {
        if (wanted_status != -1 && segment.status != wanted_status) {
            continue;
        }
        if (dom_congestion_bps(segment, 1) < threshold) {
            continue;
        }
        chosen.push_back(segment);
    }
    if (order == "id") {
        sort(chosen.begin(), chosen.end(), [](const Segment &left, const Segment &right) {
            return left.sid < right.sid;
        });
    } else if (order == "volume") {
        sort(chosen.begin(), chosen.end(), [](const Segment &left, const Segment &right) {
            if (left.volume_vph != right.volume_vph) {
                return left.volume_vph > right.volume_vph;
            }
            return left.sid < right.sid;
        });
    } else if (order == "delay") {
        sort(chosen.begin(), chosen.end(), [](const Segment &left, const Segment &right) {
            const i64 left_delay = dom_delay_sec(left, 1);
            const i64 right_delay = dom_delay_sec(right, 1);
            if (left_delay != right_delay) {
                return left_delay > right_delay;
            }
            return left.sid < right.sid;
        });
    } else {
        sort(chosen.begin(), chosen.end(), [](const Segment &left, const Segment &right) {
            const i64 left_score = dom_congestion_bps(left, 1);
            const i64 right_score = dom_congestion_bps(right, 1);
            if (left_score != right_score) {
                return left_score > right_score;
            }
            return left.sid < right.sid;
        });
    }
    const size_t shown_count = min<size_t>(static_cast<size_t>(limit), chosen.size());
    vector<Segment> shown(chosen.begin(), chosen.begin() + shown_count);
    return met_format_report(repository.values(), chosen.size(), shown);
}

}  // namespace engine
