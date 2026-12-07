#include "app.hpp"

Plan *find_plan(Store &store, const std::string &id) {
    auto found = store.plans.find(id);
    if (found == store.plans.end()) {
        return nullptr;
    }
    return &found->second;
}

Trip *find_trip(Store &store, const std::string &id) {
    auto found = store.trips.find(id);
    if (found == store.trips.end()) {
        return nullptr;
    }
    return &found->second;
}

bool has_plan(Store &store, const std::string &id) {
    return store.plans.find(id) != store.plans.end();
}

std::string put_plan(Store &store, const Plan &plan) {
    if (store.plans.find(plan.id) == store.plans.end() &&
        static_cast<int>(store.plans.size()) >= MAX_PLANS) {
        return "FULL";
    }
    store.plans[plan.id] = plan;
    return "";
}

std::string remove_plan(Store &store, const std::string &id) {
    if (store.plans.erase(id) == 0) {
        return "NOT_FOUND";
    }
    return "";
}

std::vector<Plan> all_plans(Store &store) {
    std::vector<Plan> plans;
    for (const auto &entry : store.plans) {
        plans.push_back(entry.second);
    }
    return plans;
}

std::string add_trip(Store &store, const Trip &trip) {
    if (store.trips.find(trip.id) != store.trips.end()) {
        return "DUPLICATE";
    }
    if (static_cast<int>(store.trips.size()) >= MAX_TRIPS) {
        return "FULL";
    }
    store.trips[trip.id] = trip;
    return "";
}

std::string remove_trip(Store &store, const std::string &id) {
    if (store.trips.erase(id) == 0) {
        return "NOT_FOUND";
    }
    return "";
}

std::vector<Trip> all_trips(Store &store) {
    std::vector<Trip> trips;
    for (const auto &entry : store.trips) {
        trips.push_back(entry.second);
    }
    return trips;
}
