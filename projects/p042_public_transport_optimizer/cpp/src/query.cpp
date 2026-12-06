#include "app.hpp"

using namespace std;

namespace {

struct Node {
    vector<int> totals;
    vector<string> path;
};

vector<int> order_key(const string &criterion, const vector<int> &totals) {
    vector<int> key;
    int minutes = totals[0];
    int fare = totals[1];
    int dist = totals[2];
    int hops = totals[3];
    if (criterion == "FARE") {
        key.push_back(fare);
        key.push_back(minutes);
        key.push_back(dist);
        key.push_back(hops);
    } else if (criterion == "DIST") {
        key.push_back(dist);
        key.push_back(minutes);
        key.push_back(fare);
        key.push_back(hops);
    } else {
        key.push_back(minutes);
        key.push_back(fare);
        key.push_back(dist);
        key.push_back(hops);
    }
    return key;
}

bool vector_less(const vector<int> &left, const vector<int> &right) {
    for (size_t index = 0; index < left.size(); index += 1) {
        if (left[index] != right[index]) {
            return left[index] < right[index];
        }
    }
    return false;
}

bool path_less(const vector<string> &left, const vector<string> &right) {
    size_t limit = left.size() < right.size() ? left.size() : right.size();
    for (size_t index = 0; index < limit; index += 1) {
        if (left[index] != right[index]) {
            return left[index] < right[index];
        }
    }
    return left.size() < right.size();
}

bool better(const string &criterion, const vector<int> &totals, const vector<string> &path,
            const vector<int> &other_totals, const vector<string> &other_path) {
    vector<int> left = order_key(criterion, totals);
    vector<int> right = order_key(criterion, other_totals);
    if (vector_less(left, right)) {
        return true;
    }
    if (vector_less(right, left)) {
        return false;
    }
    return path_less(path, other_path);
}

bool route_order(const Route &left, const Route &right) {
    if (left.minutes != right.minutes) {
        return left.minutes < right.minutes;
    }
    if (left.fare != right.fare) {
        return left.fare < right.fare;
    }
    return left.id < right.id;
}

}  // namespace

bool plan_journey(const Store &store, const string &src, const string &dst,
                  const string &criterion, int max_hops, PlanState &out) {
    vector<map<string, Node> > layers;
    layers.push_back(map<string, Node>());
    Node start;
    start.totals.push_back(0);
    start.totals.push_back(0);
    start.totals.push_back(0);
    start.totals.push_back(0);
    layers[0][src] = start;
    for (int hop = 1; hop <= max_hops; hop += 1) {
        const map<string, Node> &previous = layers[hop - 1];
        map<string, Node> current;
        vector<string> route_ids = store_route_ids(store);
        for (size_t index = 0; index < route_ids.size(); index += 1) {
            const Route *route = store_get_route(store, route_ids[index]);
            if (route == nullptr) {
                continue;
            }
            map<string, Node>::const_iterator base = previous.find(route->from);
            if (base == previous.end()) {
                continue;
            }
            Node candidate;
            candidate.totals.push_back(base->second.totals[0] + route->minutes);
            candidate.totals.push_back(base->second.totals[1] + route->fare);
            candidate.totals.push_back(base->second.totals[2] + route->dist);
            candidate.totals.push_back(hop);
            candidate.path = base->second.path;
            candidate.path.push_back(route->id);
            map<string, Node>::const_iterator seen = current.find(route->to);
            if (seen == current.end()
                || better(criterion, candidate.totals, candidate.path,
                          seen->second.totals, seen->second.path)) {
                current[route->to] = candidate;
            }
        }
        layers.push_back(current);
    }
    bool found = false;
    for (int hop = 0; hop <= max_hops; hop += 1) {
        map<string, Node>::const_iterator state = layers[hop].find(dst);
        if (state == layers[hop].end()) {
            continue;
        }
        if (!found || better(criterion, state->second.totals, state->second.path,
                             out.totals, out.path)) {
            out.totals = state->second.totals;
            out.path = state->second.path;
            found = true;
        }
    }
    return found;
}

vector<Route> query_departures(const Store &store, const string &stop_id, int max_minutes) {
    vector<Route> rows;
    vector<string> route_ids = store_route_ids(store);
    for (size_t index = 0; index < route_ids.size(); index += 1) {
        const Route *route = store_get_route(store, route_ids[index]);
        if (route == nullptr) {
            continue;
        }
        if (route->from != stop_id) {
            continue;
        }
        if (route->minutes > max_minutes) {
            continue;
        }
        rows.push_back(*route);
    }
    sort(rows.begin(), rows.end(), route_order);
    return rows;
}
