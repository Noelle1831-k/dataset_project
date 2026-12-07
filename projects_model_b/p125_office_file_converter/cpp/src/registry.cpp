#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Record& record) {
    if (records.count(record.id) != 0) return false;
    records[record.id] = record;
    return true;
}

const Record* Registry::find(const string& id) const {
    auto it = records.find(id);
    return it == records.end() ? nullptr : &it->second;
}

Record* Registry::find(const string& id) {
    auto it = records.find(id);
    return it == records.end() ? nullptr : &it->second;
}

bool Registry::remove(const string& id) {
    return records.erase(id) != 0;
}

size_t Registry::count() const {
    return records.size();
}

vector<Record> Registry::snapshot() const {
    vector<Record> saved;
    for (const auto& entry : records) saved.push_back(entry.second);
    return saved;
}

void Registry::restore(const vector<Record>& saved) {
    records.clear();
    for (const Record& record : saved) records[record.id] = record;
}

vector<Record> Registry::all() const {
    vector<Record> values;
    for (const auto& entry : records) values.push_back(entry.second);
    return values;
}

i64 Registry::statusCount(const string& status) const {
    i64 total = 0;
    for (const auto& entry : records) {
        if (entry.second.status == status) ++total;
    }
    return total;
}

map<string, i64> Registry::kindCounts() const {
    map<string, i64> counts;
    for (const auto& entry : records) counts[entry.second.kind] += 1;
    return counts;
}
