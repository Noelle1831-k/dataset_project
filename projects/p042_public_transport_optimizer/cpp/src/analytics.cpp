#include "app.hpp"

using namespace std;

namespace {

string busiest_stop(const Store &store) {
    string best_id;
    int best_value = 0;
    vector<string> stop_ids = store_stop_ids(store);
    for (size_t index = 0; index < stop_ids.size(); index += 1) {
        int value = store_out_degree(store, stop_ids[index]);
        if (value > best_value) {
            best_value = value;
            best_id = stop_ids[index];
        } else if (value == best_value && value > 0) {
            if (best_id.empty() || stop_ids[index] < best_id) {
                best_id = stop_ids[index];
            }
        }
    }
    return best_id;
}

int isolated_count(const Store &store) {
    int count = 0;
    vector<string> stop_ids = store_stop_ids(store);
    for (size_t index = 0; index < stop_ids.size(); index += 1) {
        if (store_out_degree(store, stop_ids[index]) == 0
            && store_in_degree(store, stop_ids[index]) == 0) {
            count += 1;
        }
    }
    return count;
}

}  // namespace

string analytics_summarize(const Store &store) {
    int total_minutes = 0;
    int total_fare = 0;
    int total_dist = 0;
    int max_minutes = 0;
    vector<string> route_ids = store_route_ids(store);
    for (size_t index = 0; index < route_ids.size(); index += 1) {
        const Route *route = store_get_route(store, route_ids[index]);
        if (route == nullptr) {
            continue;
        }
        total_minutes += route->minutes;
        total_fare += route->fare;
        total_dist += route->dist;
        if (route->minutes > max_minutes) {
            max_minutes = route->minutes;
        }
    }
    int routes = store_route_count(store);
    int avg_fare = routes > 0 ? total_fare / routes : 0;
    string busiest = busiest_stop(store);
    if (busiest.empty()) {
        busiest = "-";
    }
    ostringstream report;
    report << "STATS stops=" << store_stop_count(store)
           << " routes=" << routes
           << " zones=" << store_zone_count(store)
           << " minutes=" << total_minutes
           << " fare=" << total_fare
           << " dist=" << total_dist
           << " avg_fare=" << avg_fare
           << " max_minutes=" << max_minutes
           << " busiest=" << busiest
           << " isolated=" << isolated_count(store);
    return report.str();
}
