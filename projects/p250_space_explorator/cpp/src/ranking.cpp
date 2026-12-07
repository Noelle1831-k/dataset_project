#include "app.hpp"

#include <algorithm>
#include <cstdlib>

int score_of(const Body &body) {
    return body.radius * 3 + body.moons * 50 - body.dist;
}

static int metric_value(const Body &body, const string &field) {
    if (field == "score") {
        return score_of(body);
    }
    if (field == "dist") {
        return body.dist;
    }
    if (field == "radius") {
        return body.radius;
    }
    return body.moons;
}

vector<string> top_rows(Store &state, const string &field, int limit) {
    vector<Body> ordered;
    for (const pair<const string, Body> &entry : state.bodies) {
        ordered.push_back(entry.second);
    }
    sort(ordered.begin(), ordered.end(), [&field](const Body &left, const Body &right) {
        int left_value = metric_value(left, field);
        int right_value = metric_value(right, field);
        if (left_value != right_value) {
            return left_value > right_value;
        }
        return left.id < right.id;
    });
    int shown = limit;
    if (shown > static_cast<int>(ordered.size())) {
        shown = static_cast<int>(ordered.size());
    }
    vector<string> rows;
    for (int rank = 0; rank < shown; rank += 1) {
        const Body &body = ordered[rank];
        rows.push_back(to_string(rank + 1) + " " + body.id + " " +
                       to_string(metric_value(body, field)));
    }
    rows.push_back("END " + to_string(shown));
    return rows;
}

vector<string> route_rows(Store &state, const string &start, int budget) {
    Body *current = find_body(state, start);
    vector<string> visited;
    visited.push_back(start);
    int total = 0;
    while (true) {
        string best_id;
        int best_hop = 0;
        bool has_best = false;
        for (const string &body_id : sorted_ids(state)) {
            bool seen = false;
            for (const string &name : visited) {
                if (name == body_id) {
                    seen = true;
                    break;
                }
            }
            if (seen) {
                continue;
            }
            Body *candidate = find_body(state, body_id);
            int hop = candidate->dist - current->dist;
            if (hop < 0) {
                hop = -hop;
            }
            if (!has_best || hop < best_hop || (hop == best_hop && body_id < best_id)) {
                best_id = body_id;
                best_hop = hop;
                has_best = true;
            }
        }
        if (!has_best) {
            break;
        }
        if (total + best_hop > budget) {
            break;
        }
        total += best_hop;
        visited.push_back(best_id);
        current = find_body(state, best_id);
    }
    string route = "ROUTE";
    for (const string &body_id : visited) {
        route += " " + body_id;
    }
    return {route, "COST " + to_string(total), "END " + to_string(visited.size())};
}
