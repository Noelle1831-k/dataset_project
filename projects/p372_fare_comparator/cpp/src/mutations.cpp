#include "app.hpp"

static std::string read_values(const std::vector<std::string> &tokens, int start, Plan &plan) {
    long long base = 0;
    long long per_km = 0;
    long long per_min = 0;
    long long discount = 0;
    if (!parse_ll(tokens[start], 0, 100000, base) ||
        !parse_ll(tokens[start + 1], 0, 100000, per_km) ||
        !parse_ll(tokens[start + 2], 0, 100000, per_min) ||
        !parse_ll(tokens[start + 3], 0, 9000, discount)) {
        return "RANGE";
    }
    plan.base = base;
    plan.per_km = per_km;
    plan.per_min = per_min;
    plan.discount = discount;
    return "";
}

static std::string parse_add(const std::vector<std::string> &tokens, Plan &plan) {
    if (tokens.size() != 7) {
        return "ARGS";
    }
    if (!valid_id(tokens[1])) {
        return "ID";
    }
    std::string mode = normalize_mode(tokens[2]);
    if (mode.empty() || mode == "ALL") {
        return "MODE";
    }
    plan.id = tokens[1];
    plan.mode = mode;
    return read_values(tokens, 3, plan);
}

std::string add_plan(Store &store, History &history, const std::vector<std::string> &tokens) {
    Plan plan;
    std::string error = parse_add(tokens, plan);
    if (!error.empty()) {
        return error;
    }
    if (has_plan(store, plan.id)) {
        return "DUPLICATE";
    }
    error = put_plan(store, plan);
    if (!error.empty()) {
        return error;
    }
    history.record("ADD", plan.id, nullptr);
    return "";
}

std::string update_plan(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return "ARGS";
    }
    if (!valid_id(tokens[1])) {
        return "ID";
    }
    Plan *current = find_plan(store, tokens[1]);
    if (current == nullptr) {
        return "NOT_FOUND";
    }
    Plan replacement = *current;
    std::string error = read_values(tokens, 2, replacement);
    if (!error.empty()) {
        return error;
    }
    Plan previous = *current;
    error = put_plan(store, replacement);
    if (!error.empty()) {
        return error;
    }
    history.record("UPDATE", replacement.id, &previous);
    return "";
}

std::string delete_plan(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ARGS";
    }
    if (!valid_id(tokens[1])) {
        return "ID";
    }
    Plan *current = find_plan(store, tokens[1]);
    if (current == nullptr) {
        return "NOT_FOUND";
    }
    Plan previous = *current;
    history.record("DEL", tokens[1], &previous);
    remove_plan(store, tokens[1]);
    return "";
}

std::string add_trip_command(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 5) {
        return "ARGS";
    }
    if (!valid_id(tokens[1])) {
        return "ID";
    }
    Trip trip;
    trip.id = tokens[1];
    if (!parse_ll(tokens[2], 0, 10000000, trip.distance) ||
        !parse_ll(tokens[3], 0, 86400, trip.duration) ||
        !parse_ll(tokens[4], 1, 8, trip.passengers)) {
        return "RANGE";
    }
    if (find_trip(store, trip.id) != nullptr) {
        return "DUPLICATE";
    }
    std::string error = add_trip(store, trip);
    if (!error.empty()) {
        return error;
    }
    history.record("TRIP", trip.id, nullptr);
    return "";
}
