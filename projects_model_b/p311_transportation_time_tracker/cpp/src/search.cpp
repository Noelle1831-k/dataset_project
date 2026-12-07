#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool matches(const Trip &trip, const string &mode, const string &status,
             i64 low, i64 high) {
    if (!mode.empty() && trip.mode != mode) {
        return false;
    }
    if (!status.empty() && dom::statusName(trip.status) != status) {
        return false;
    }
    return trip.distance_m >= low && trip.distance_m <= high;
}

i64 sortValue(const Trip &trip, const string &sort_key) {
    if (sort_key == "distance") {
        return trip.distance_m;
    }
    if (sort_key == "estimate") {
        return trip.estimate_min;
    }
    if (sort_key == "actual") {
        return trip.actual_min;
    }
    return 0;
}

} // namespace

vector<Trip> srch::selectTrips(const vector<Trip> &trips, const string &mode,
                               const string &status, i64 low, i64 high,
                               const string &sortKey, const string &order, i64 limit) {
    vector<Trip> selected;
    for (const Trip &trip : trips) {
        if (matches(trip, mode, status, low, high)) {
            selected.push_back(trip);
        }
    }
    auto comparison = [&sortKey, &order](const Trip &left, const Trip &right) {
        if (sortKey == "id") {
            return order == "desc" ? left.tid > right.tid : left.tid < right.tid;
        }
        i64 a = sortValue(left, sortKey);
        i64 b = sortValue(right, sortKey);
        if (a != b) {
            return order == "desc" ? a > b : a < b;
        }
        return left.tid < right.tid;
    };
    sort(selected.begin(), selected.end(), comparison);
    if (limit > 0 && static_cast<i64>(selected.size()) > limit) {
        selected.resize(static_cast<size_t>(limit));
    }
    return selected;
}

vector<Trip> srch::bestByEstimate(const vector<Trip> &trips, size_t limit) {
    vector<Trip> ranked = trips;
    sort(ranked.begin(), ranked.end(), [](const Trip &left, const Trip &right) {
        if (left.estimate_min != right.estimate_min) {
            return left.estimate_min > right.estimate_min;
        }
        return left.tid < right.tid;
    });
    if (ranked.size() > limit) {
        ranked.resize(limit);
    }
    return ranked;
}
