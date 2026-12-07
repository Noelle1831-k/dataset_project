#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::add(const Threat& threat) {
    if (records.find(threat.ident) != records.end()) {
        throw ProtocolError{"DUPLICATE"};
    }
    records[threat.ident] = threat;
    revision += 1;
}

const Threat& Registry::get(const string& ident) const {
    const auto found = records.find(ident);
    if (found == records.end()) {
        throw ProtocolError{"NOT_FOUND"};
    }
    return found->second;
}

void Registry::replace(const Threat& threat) {
    const auto found = records.find(threat.ident);
    if (found == records.end()) {
        throw ProtocolError{"NOT_FOUND"};
    }
    found->second = threat;
    revision += 1;
}

void Registry::remove(const string& ident) {
    if (records.find(ident) == records.end()) {
        throw ProtocolError{"NOT_FOUND"};
    }
    records.erase(ident);
    revision += 1;
}

Registry Registry::clone() const {
    return Registry(*this);
}

vector<Threat> Registry::ordered() const {
    vector<Threat> values;
    values.reserve(records.size());
    for (const auto& entry : records) {
        values.push_back(entry.second);
    }
    return values;
}

void Registry::restore(const Registry& snapshot) {
    records = snapshot.records;
    revision = snapshot.revision;
}

Aggregates engine::count_records(const Registry& registry) {
    Aggregates totals;
    totals.total = static_cast<i64>(registry.records.size());
    for (const auto& entry : registry.records) {
        const Threat& threat = entry.second;
        if (threat.status == "OPEN") {
            totals.open += 1;
        } else if (threat.status == "MITIGATED") {
            totals.mitigated += 1;
        } else if (threat.status == "IGNORED") {
            totals.ignored += 1;
        }
        if (threat.alert()) {
            totals.alerts += 1;
        }
    }
    return totals;
}
