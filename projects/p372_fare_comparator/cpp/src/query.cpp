#include "app.hpp"

std::vector<Plan> visible_plans(Store &store, const std::string &mode) {
    std::vector<Plan> plans = all_plans(store);
    std::vector<Plan> selected;
    for (const Plan &plan : plans) {
        if (mode.empty() || mode == "ALL" || plan.mode == mode) {
            selected.push_back(plan);
        }
    }
    std::sort(selected.begin(), selected.end(), [](const Plan &a, const Plan &b) {
        return a.id < b.id;
    });
    return selected;
}

std::vector<Trip> visible_trips(Store &store) {
    std::vector<Trip> trips = all_trips(store);
    std::sort(trips.begin(), trips.end(), [](const Trip &a, const Trip &b) {
        return a.id < b.id;
    });
    return trips;
}

ModeCounts mode_counts(const std::vector<Plan> &plans) {
    ModeCounts counts;
    for (const Plan &plan : plans) {
        if (plan.mode == "PUBLIC") {
            counts.public_count += 1;
        } else if (plan.mode == "RIDESHARE") {
            counts.rideshare_count += 1;
        } else if (plan.mode == "TAXI") {
            counts.taxi_count += 1;
        }
    }
    return counts;
}

std::string parse_stats_mode(const std::vector<std::string> &tokens, std::string &mode) {
    mode = "";
    if (tokens.size() == 1) {
        return "";
    }
    if (tokens.size() != 2) {
        return "ARGS";
    }
    std::string normalized = normalize_mode(tokens[1]);
    if (normalized.empty()) {
        return "MODE";
    }
    if (normalized != "ALL") {
        mode = normalized;
    }
    return "";
}
