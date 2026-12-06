#include "app.hpp"

using namespace std;

namespace {

bool metric_order(const pair<string, int> &left, const pair<string, int> &right) {
    if (left.second != right.second) {
        return left.second > right.second;
    }
    return left.first < right.first;
}

}  // namespace

int ranking_metric(const Store &store, const string &stop_id, const string &metric) {
    if (metric == "OUT") {
        return store_out_degree(store, stop_id);
    }
    if (metric == "IN") {
        return store_in_degree(store, stop_id);
    }
    map<string, bool> visited;
    visited[stop_id] = true;
    vector<string> stack;
    stack.push_back(stop_id);
    int count = 0;
    while (!stack.empty()) {
        string node = stack.back();
        stack.pop_back();
        vector<string> route_ids = store_route_ids(store);
        for (size_t index = 0; index < route_ids.size(); index += 1) {
            const Route *route = store_get_route(store, route_ids[index]);
            if (route == nullptr || route->from != node) {
                continue;
            }
            if (visited.find(route->to) != visited.end()) {
                continue;
            }
            visited[route->to] = true;
            count += 1;
            stack.push_back(route->to);
        }
    }
    return count;
}

void ranking_top_stops(const Store &store, int k, const string &metric,
                       vector<pair<string, int> > &rows) {
    rows.clear();
    vector<string> stop_ids = store_stop_ids(store);
    for (size_t index = 0; index < stop_ids.size(); index += 1) {
        int value = ranking_metric(store, stop_ids[index], metric);
        rows.push_back(make_pair(stop_ids[index], value));
    }
    sort(rows.begin(), rows.end(), metric_order);
    size_t limit = static_cast<size_t>(k) < rows.size() ? static_cast<size_t>(k) : rows.size();
    rows.resize(limit);
}
