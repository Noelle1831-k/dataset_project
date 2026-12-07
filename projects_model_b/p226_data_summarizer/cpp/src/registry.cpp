#include "common.hpp"
using namespace std;
using namespace engine;

namespace {
constexpr size_t kMaxRecords = 300;
}

const Record* Registry::get(i64 id) const {
    const auto found = records_.find(id);
    return found == records_.end() ? nullptr : &found->second;
}

void Registry::add(const Record& record) {
    if (records_.size() >= kMaxRecords) throw ProtocolError{Status::Capacity};
    records_[record.id] = record;
    ++revision_;
}

void Registry::update(const Record& record) {
    records_[record.id] = record;
    ++revision_;
}

void Registry::remove(i64 id) {
    records_.erase(id);
    ++revision_;
}

vector<Record> Registry::ordered() const {
    vector<Record> rows;
    rows.reserve(records_.size());
    for (const auto& entry : records_) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(), [](const Record& left, const Record& right) {
        return left.id < right.id;
    });
    return rows;
}

Snapshot Registry::snapshot() const {
    Snapshot state;
    state.records = records_;
    state.revision = revision_;
    return state;
}

void Registry::restore(const Snapshot& state) {
    records_ = state.records;
    revision_ = state.revision;
}

i64 Registry::revision() const {
    return revision_;
}

size_t Registry::size() const {
    return records_.size();
}
