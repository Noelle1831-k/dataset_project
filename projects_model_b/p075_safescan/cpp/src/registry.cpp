#include "common.hpp"

using namespace std;

namespace engine {

size_t Registry::size() const {
    return rows_.size();
}

bool Registry::has(const string &id) const {
    return rows_.count(id) > 0;
}

const Record *Registry::find(const string &id) const {
    auto slot = rows_.find(id);
    if (slot == rows_.end()) {
        return nullptr;
    }
    return &slot->second;
}

Record *Registry::find_mut(const string &id) {
    auto slot = rows_.find(id);
    if (slot == rows_.end()) {
        return nullptr;
    }
    return &slot->second;
}

bool Registry::insert(const Record &rec) {
    if (rows_.count(rec.id) > 0 || rows_.size() >= MAX_FILES) {
        return false;
    }
    rows_.emplace(rec.id, rec);
    return true;
}

bool Registry::erase(const string &id) {
    return rows_.erase(id) > 0;
}

vector<Record> Registry::all() const {
    vector<Record> rows;
    rows.reserve(rows_.size());
    for (const auto &entry : rows_) {
        rows.push_back(entry.second);
    }
    return rows;
}

vector<Record> Registry::snapshot() const {
    return all();
}

void Registry::restore(const vector<Record> &rows) {
    rows_.clear();
    for (const Record &rec : rows) {
        rows_.emplace(rec.id, rec);
    }
}

Counts Registry::counts() const {
    Counts tally;
    for (const auto &entry : rows_) {
        const Record &rec = entry.second;
        if (rec.quarantine != 0) {
            tally.quarantined += 1;
        }
        string band = base_status(rec.risk);
        if (band == STATUS_CLEAN) {
            tally.clean += 1;
        } else if (band == STATUS_SUSPECT) {
            tally.suspect += 1;
        } else {
            tally.infected += 1;
        }
    }
    return tally;
}

}
