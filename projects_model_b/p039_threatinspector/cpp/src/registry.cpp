#include "common.hpp"

using namespace std;
using namespace engine;

Registry::Registry() {
    for (const string &kind : kind_values()) kind_counts[kind] = 0;
    for (const string &verdict : verdict_values()) verdict_counts[verdict] = 0;
}

size_t Registry::size() const {
    return records.size();
}

bool Registry::contains(const string &id) const {
    return records.find(id) != records.end();
}

const ThreatRecord *Registry::get(const string &id) const {
    const auto found = records.find(id);
    return found == records.end() ? nullptr : &found->second;
}

void Registry::adjust(const ThreatRecord &record, i64 delta) {
    kind_counts[record.kind] += delta;
    verdict_counts[record.verdict] += delta;
    alerts += is_alert(record) ? delta : 0;
}

Status Registry::insert(const ThreatRecord &record) {
    if (records.count(record.id) != 0) return Status::Duplicate;
    if (records.size() >= 1000) return Status::Capacity;
    records.emplace(record.id, record);
    adjust(record, 1);
    return Status::Ok;
}

Status Registry::replace(const ThreatRecord &record) {
    const auto found = records.find(record.id);
    if (found == records.end()) return Status::NotFound;
    adjust(found->second, -1);
    found->second = record;
    adjust(record, 1);
    return Status::Ok;
}

Status Registry::remove(const string &id) {
    const auto found = records.find(id);
    if (found == records.end()) return Status::NotFound;
    adjust(found->second, -1);
    records.erase(found);
    return Status::Ok;
}

vector<ThreatRecord> Registry::ordered() const {
    vector<ThreatRecord> result;
    result.reserve(records.size());
    for (const auto &entry : records) result.push_back(entry.second);
    sort(result.begin(), result.end(),
         [](const ThreatRecord &a, const ThreatRecord &b) { return a.id < b.id; });
    return result;
}

vector<ThreatRecord> Registry::snapshot() const {
    return ordered();
}

void Registry::restore(const vector<ThreatRecord> &detached) {
    records.clear();
    kind_counts.clear();
    verdict_counts.clear();
    for (const string &kind : kind_values()) kind_counts[kind] = 0;
    for (const string &verdict : verdict_values()) verdict_counts[verdict] = 0;
    alerts = 0;
    for (const ThreatRecord &record : detached) {
        records.emplace(record.id, record);
        adjust(record, 1);
    }
}
