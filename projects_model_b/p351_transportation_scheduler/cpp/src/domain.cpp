#include "common.hpp"

using namespace std;
using namespace engine;

const vector<string> &engine::modes() {
    static const vector<string> values{"bus", "car", "rail", "walk"};
    return values;
}

const vector<string> &engine::register_keys() {
    static const vector<string> values{
        "id", "origin", "destination", "mode", "distance_m",
        "duration_min", "cost_cents", "seats",
    };
    return values;
}

bool engine::is_mode(const string &value) {
    return find(modes().begin(), modes().end(), value) != modes().end();
}

i64 engine::mode_penalty(const string &mode) {
    if (mode == "bus") {
        return 0;
    }
    if (mode == "rail") {
        return 50;
    }
    if (mode == "car") {
        return 150;
    }
    return 400;
}

Trip engine::build_trip(const Pairs &pairs) {
    Trip trip;
    trip.id = parse_token(pairs.at("id"));
    trip.origin = parse_token(pairs.at("origin"));
    trip.destination = parse_token(pairs.at("destination"));
    trip.mode = pairs.at("mode");
    if (!is_mode(trip.mode)) {
        fail("ERR BAD_ARG");
    }
    trip.distance_m = parse_int(pairs.at("distance_m"), 0, 2000000);
    trip.duration_min = parse_int(pairs.at("duration_min"), 1, 10000);
    trip.cost_cents = parse_int(pairs.at("cost_cents"), 0, 10000000);
    trip.seats = parse_int(pairs.at("seats"), 0, 1000);
    return trip;
}

Trip engine::apply_changes(const Trip &trip, const Pairs &pairs) {
    bool changed = false;
    for (const auto &entry : pairs) {
        if (entry.first == "id") {
            continue;
        }
        if (entry.first != "mode" && entry.first != "duration_min"
            && entry.first != "cost_cents" && entry.first != "seats") {
            fail("ERR BAD_FIELD");
        }
        changed = true;
    }
    if (!changed) {
        fail("ERR BAD_FIELD");
    }
    Trip next = trip;
    auto found = pairs.find("mode");
    if (found != pairs.end()) {
        if (!is_mode(found->second)) {
            fail("ERR BAD_ARG");
        }
        next.mode = found->second;
    }
    found = pairs.find("duration_min");
    if (found != pairs.end()) {
        next.duration_min = parse_int(found->second, 1, 10000);
    }
    found = pairs.find("cost_cents");
    if (found != pairs.end()) {
        next.cost_cents = parse_int(found->second, 0, 10000000);
    }
    found = pairs.find("seats");
    if (found != pairs.end()) {
        next.seats = parse_int(found->second, 0, 1000);
    }
    return next;
}

i64 engine::score_of(const Trip &trip) {
    return trip.duration_min * 100 + trip.cost_cents / 100 + mode_penalty(trip.mode);
}
