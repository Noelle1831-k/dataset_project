#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> kCreateKeys = {"id", "name", "species", "head", "body", "wings",
                                    "tail", "pattern", "hue"};
const vector<string> kEvolveKeys = {"id", "part"};
const vector<string> kRemoveKeys = {"id"};
const vector<string> kRollbackKeys = {"steps"};
}  // namespace

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

Registry &OperationEngine::registry() {
    return registry_;
}

vector<string> OperationEngine::create(const Fields &fields) {
    require_keys(fields, kCreateKeys);
    string cid = demand_text(fields, "id");
    string name = demand_text(fields, "name");
    string species = demand_text(fields, "species");
    i64 head = demand_int(fields, "head", TIER_MIN, TIER_MAX);
    i64 body = demand_int(fields, "body", TIER_MIN, TIER_MAX);
    i64 wings = demand_int(fields, "wings", TIER_MIN, TIER_MAX);
    i64 tail = demand_int(fields, "tail", TIER_MIN, TIER_MAX);
    i64 pattern = demand_int(fields, "pattern", 0, PATTERN_MAX);
    i64 hue = demand_int(fields, "hue", 0, HUE_MAX);
    if (!token_ok(cid) || !token_ok(name)) {
        throw ProtocolError("ARG");
    }
    if (!species_known(species)) {
        throw ProtocolError("ARG");
    }
    if (registry_.has(cid)) {
        throw ProtocolError("DUP");
    }
    if (registry_.full()) {
        throw ProtocolError("FULL");
    }
    Creature creature;
    creature.cid = cid;
    creature.name = name;
    creature.species = species;
    creature.head = head;
    creature.body = body;
    creature.wings = wings;
    creature.tail = tail;
    creature.pattern = pattern;
    creature.hue = hue;
    journal_.record(registry_.snapshot());
    registry_.add(creature);
    return {"OK CREATE id=" + cid + " score=" + to_string(score_of(creature))};
}

vector<string> OperationEngine::evolve(const Fields &fields) {
    require_keys(fields, kEvolveKeys);
    string cid = demand_text(fields, "id");
    string part = demand_text(fields, "part");
    if (!token_ok(cid) || !part_known(part)) {
        throw ProtocolError("ARG");
    }
    Creature *creature = registry_.find(cid);
    if (creature == nullptr) {
        throw ProtocolError("NOTFOUND");
    }
    if (part_tier(*creature, part) >= TIER_MAX) {
        throw ProtocolError("RANGE");
    }
    journal_.record(registry_.snapshot());
    raise_tier(*creature, part);
    return {"OK EVOLVE id=" + cid + " part=" + part
        + " tier=" + to_string(part_tier(*creature, part))
        + " score=" + to_string(score_of(*creature))};
}

vector<string> OperationEngine::remove(const Fields &fields) {
    require_keys(fields, kRemoveKeys);
    string cid = demand_text(fields, "id");
    if (!token_ok(cid)) {
        throw ProtocolError("ARG");
    }
    if (!registry_.has(cid)) {
        throw ProtocolError("NOTFOUND");
    }
    journal_.record(registry_.snapshot());
    registry_.remove(cid);
    return {"OK REMOVE id=" + cid};
}

vector<string> OperationEngine::rollback(const Fields &fields) {
    require_keys(fields, kRollbackKeys);
    i64 steps = demand_int(fields, "steps", 1, 64);
    i64 undone = 0;
    vector<Snapshot> snapshots = journal_.undo(steps, &undone);
    for (const Snapshot &state : snapshots) {
        registry_.restore(state);
    }
    return {"OK ROLLBACK undone=" + to_string(undone)
        + " remaining=" + to_string(static_cast<i64>(journal_.depth()))};
}
