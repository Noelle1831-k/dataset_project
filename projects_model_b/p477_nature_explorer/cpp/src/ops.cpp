#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

namespace {

OpResult failure(const string &code) {
    OpResult result;
    result.code = code;
    return result;
}

OpResult success(const string &id, i64 value) {
    OpResult result;
    result.ok = true;
    result.code = "OK";
    result.id = id;
    result.value = value;
    return result;
}

}  // namespace

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

OpResult OperationEngine::registerSpecies(const map<string, string> &kv) {
    Species species;
    if (!buildSpecies(kv, species)) {
        return failure("BAD_ARG");
    }
    if (registry_.getSpecies(species.sid) != nullptr) {
        return failure("DUP");
    }
    if (!registry_.addSpecies(species)) {
        return failure("LIMIT");
    }
    JournalEntry entry;
    entry.kind = "species_add";
    entry.id = species.sid;
    journal_.push(entry);
    return success(species.sid, species.rarity);
}

OpResult OperationEngine::observe(const map<string, string> &kv) {
    if (!hasExactKeys(kv, {"oid", "sid", "count", "conf", "weather"})) {
        return failure("BAD_ARG");
    }
    const Species *species = registry_.getSpecies(kv.at("sid"));
    if (species == nullptr) {
        return failure("NOTFOUND");
    }
    if (registry_.getObservation(kv.at("oid")) != nullptr) {
        return failure("DUP");
    }
    Observation observation;
    if (!buildObservation(kv, *species, observation)) {
        return failure("BAD_ARG");
    }
    if (!registry_.addObservation(observation)) {
        return failure("LIMIT");
    }
    JournalEntry entry;
    entry.kind = "obs_add";
    entry.id = observation.oid;
    journal_.push(entry);
    return success(observation.oid, observation.points);
}

OpResult OperationEngine::update(const map<string, string> &kv) {
    if (!hasOnlyKeys(kv, {"oid", "count", "conf", "weather"}) ||
        kv.count("oid") == 0) {
        return failure("BAD_ARG");
    }
    if (kv.size() == 1) {
        return failure("BAD_ARG");
    }
    const Observation *observation = registry_.getObservation(kv.at("oid"));
    if (observation == nullptr) {
        return failure("NOTFOUND");
    }
    Observation revised = cloneObservation(*observation);
    if (kv.count("count") > 0) {
        i64 count = 0;
        if (!toInt(kv.at("count"), COUNT_LOW, COUNT_HIGH, count)) {
            return failure("BAD_ARG");
        }
        revised.count = count;
    }
    if (kv.count("conf") > 0) {
        i64 conf = 0;
        if (!toInt(kv.at("conf"), CONF_LOW, CONF_HIGH, conf)) {
            return failure("BAD_ARG");
        }
        revised.conf = conf;
    }
    if (kv.count("weather") > 0) {
        if (!isWeather(kv.at("weather"))) {
            return failure("BAD_ARG");
        }
        revised.weather = kv.at("weather");
    }
    const Species *species = registry_.getSpecies(revised.sid);
    if (species == nullptr) {
        return failure("NOTFOUND");
    }
    revised.points = scorePoints(species->rarity, revised.count, revised.conf);
    JournalEntry entry;
    entry.kind = "obs_update";
    entry.id = revised.oid;
    entry.saved = cloneObservation(*observation);
    journal_.push(entry);
    registry_.replaceObservation(revised);
    return success(revised.oid, revised.points);
}

OpResult OperationEngine::remove(const map<string, string> &kv) {
    if (!hasExactKeys(kv, {"oid"})) {
        return failure("BAD_ARG");
    }
    const Observation *observation = registry_.getObservation(kv.at("oid"));
    if (observation == nullptr) {
        return failure("NOTFOUND");
    }
    JournalEntry entry;
    entry.kind = "obs_remove";
    entry.id = observation->oid;
    entry.saved = cloneObservation(*observation);
    string oid = observation->oid;
    journal_.push(entry);
    registry_.dropObservation(oid);
    return success(oid, 0);
}

OpResult OperationEngine::rollback(const map<string, string> &kv) {
    if (!hasExactKeys(kv, {"n"})) {
        return failure("BAD_ARG");
    }
    i64 count = 0;
    if (!toInt(kv.at("n"), 1, MAX_JOURNAL, count)) {
        return failure("BAD_ARG");
    }
    if (count > journal_.depth()) {
        return failure("RANGE");
    }
    for (i64 step = 0; step < count; ++step) {
        JournalEntry entry;
        if (journal_.popLast(entry)) {
            revert(entry);
        }
    }
    OpResult result = success("", 0);
    result.undone = count;
    result.depth = journal_.depth();
    return result;
}

void OperationEngine::revert(const JournalEntry &entry) {
    if (entry.kind == "species_add") {
        registry_.dropSpecies(entry.id);
    } else if (entry.kind == "obs_add") {
        registry_.dropObservation(entry.id);
    } else if (entry.kind == "obs_update") {
        registry_.replaceObservation(entry.saved);
    } else if (entry.kind == "obs_remove") {
        registry_.addObservation(entry.saved);
    }
}

}  // namespace engine
