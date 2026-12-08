#include "common.hpp"

using namespace std;
using namespace engine;

Operations::Operations(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

string Operations::register_trip(const Pairs &pairs) {
    Trip trip = build_trip(pairs);
    if (registry_.contains(trip.id)) {
        fail("ERR DUP_ID");
    }
    journal_.record(registry_.snapshot());
    registry_.add(trip);
    return trip.id;
}

string Operations::update(const Pairs &pairs) {
    auto found = pairs.find("id");
    if (found == pairs.end()) {
        fail("ERR BAD_ARG");
    }
    const string id = parse_token(found->second);
    Trip current = registry_.get(id);
    Trip changed = apply_changes(current, pairs);
    journal_.record(registry_.snapshot());
    registry_.replace(changed);
    return id;
}

string Operations::remove(const Pairs &pairs) {
    auto found = pairs.find("id");
    if (found == pairs.end()) {
        fail("ERR BAD_ARG");
    }
    const string id = parse_token(found->second);
    registry_.get(id);
    journal_.record(registry_.snapshot());
    registry_.remove(id);
    return id;
}

i64 Operations::rollback(const Pairs &pairs) {
    auto found = pairs.find("steps");
    if (found == pairs.end()) {
        fail("ERR BAD_ARG");
    }
    const i64 steps = parse_int(found->second, 1, 500);
    vector<Trip> state = journal_.rollback(steps);
    registry_.restore(state);
    return steps;
}

Registry &Operations::registry() {
    return registry_;
}
