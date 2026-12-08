#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const FileRecord &record) {
    if (records_.find(record.file_id) != records_.end()) {
        return false;
    }
    records_.emplace(record.file_id, record);
    return true;
}

bool Registry::update(const FileRecord &record) {
    auto position = records_.find(record.file_id);
    if (position == records_.end()) {
        return false;
    }
    position->second = record;
    return true;
}

bool Registry::remove(const string &file_id) {
    return records_.erase(file_id) > 0;
}

optional<FileRecord> Registry::find(const string &file_id) const {
    auto position = records_.find(file_id);
    if (position == records_.end()) {
        return nullopt;
    }
    return position->second;
}

size_t Registry::count() const {
    return records_.size();
}

vector<FileRecord> Registry::all() const {
    vector<FileRecord> snapshot;
    snapshot.reserve(records_.size());
    for (const auto &entry : records_) {
        snapshot.push_back(entry.second);
    }
    return snapshot;
}

pair<i64, i64> Registry::line_totals() const {
    i64 total = 0;
    i64 covered = 0;
    for (const auto &entry : records_) {
        total += entry.second.total;
        covered += entry.second.covered;
    }
    return make_pair(total, covered);
}
