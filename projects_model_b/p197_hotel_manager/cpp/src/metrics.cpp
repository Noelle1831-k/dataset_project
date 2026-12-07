#include "common.hpp"

using namespace std;
using namespace engine;

i64 engine::mean_rate(const vector<i64> &rates) {
    if (rates.empty()) {
        return 0;
    }
    i64 total = 0;
    for (i64 value : rates) {
        total += value;
    }
    return total / static_cast<i64>(rates.size());
}

i64 engine::median_rate(vector<i64> rates) {
    if (rates.empty()) {
        return 0;
    }
    sort(rates.begin(), rates.end());
    size_t middle = rates.size() / 2;
    if (rates.size() % 2 == 1) {
        return rates[middle];
    }
    return (rates[middle - 1] + rates[middle]) / 2;
}

string engine::metrics_report(HotelState &state) {
    if (!state.initialized) {
        return "ERR EMPTY";
    }
    vector<Booking *> active = state.registry.active();
    vector<i64> rates = active_rates(state.registry);
    i64 occupancy = static_cast<i64>(active.size()) * 10000 / state.rooms;
    return "REPORT cash=" + to_string(state.cash) + " day="
        + to_string(state.day) + " rating=" + to_string(state.rating)
        + " active=" + to_string(active.size()) + " completed="
        + to_string(state.completed) + " cancelled="
        + to_string(state.cancelled) + " revenue=" + to_string(state.revenue)
        + " occupancy_bp=" + to_string(occupancy) + " mean_rate="
        + to_string(mean_rate(rates)) + " median_rate="
        + to_string(median_rate(rates)) + " top="
        + top_booking(state.registry);
}
