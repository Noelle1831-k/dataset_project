#include "common.hpp"

using namespace std;
using namespace engine;

vector<Trip> engine::filter_trips(const vector<Trip> &trips, const FilterSpec &spec) {
    vector<Trip> selected;
    for (const Trip &trip : trips) {
        if (spec.has_mode && trip.mode != spec.mode) {
            continue;
        }
        if (spec.has_origin && trip.origin != spec.origin) {
            continue;
        }
        if (spec.has_destination && trip.destination != spec.destination) {
            continue;
        }
        if (spec.has_max_duration && trip.duration_min > spec.max_duration) {
            continue;
        }
        if (spec.has_max_cost && trip.cost_cents > spec.max_cost) {
            continue;
        }
        selected.push_back(trip);
    }
    sort(selected.begin(), selected.end(), [](const Trip &left, const Trip &right) {
        if (left.duration_min != right.duration_min) {
            return left.duration_min < right.duration_min;
        }
        if (left.cost_cents != right.cost_cents) {
            return left.cost_cents < right.cost_cents;
        }
        return left.id < right.id;
    });
    return selected;
}

PlanResult engine::plan_best(const vector<Trip> &trips, const string &origin,
                             const string &destination, i64 max_duration, i64 budget) {
    struct Candidate {
        i64 score;
        string id;
        Trip trip;
    };
    vector<Candidate> candidates;
    for (const Trip &trip : trips) {
        if (trip.origin != origin || trip.destination != destination) {
            continue;
        }
        if (trip.duration_min > max_duration || trip.cost_cents > budget) {
            continue;
        }
        candidates.push_back(Candidate{score_of(trip), trip.id, trip});
    }
    PlanResult result;
    if (candidates.empty()) {
        result.status = Status::Empty;
        return result;
    }
    sort(candidates.begin(), candidates.end(), [](const Candidate &left, const Candidate &right) {
        if (left.score != right.score) {
            return left.score < right.score;
        }
        return left.id < right.id;
    });
    result.status = Status::Ok;
    result.trip = candidates.front().trip;
    result.score = candidates.front().score;
    return result;
}
