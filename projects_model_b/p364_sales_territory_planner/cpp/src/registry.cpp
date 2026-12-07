#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::has(const string &id) const {
    return items_.count(id) != 0;
}

Territory Registry::get(const string &id) const {
    auto found = items_.find(id);
    if (found == items_.end()) throw ProtocolError("NOTFOUND");
    return found->second;
}

void Registry::add(const Territory &entity) {
    if (items_.count(entity.id) != 0) throw ProtocolError("DUP");
    items_[entity.id] = entity;
    ++totalRegistered_;
}

void Registry::replace(const Territory &entity) {
    if (items_.count(entity.id) == 0) throw ProtocolError("NOTFOUND");
    items_[entity.id] = entity;
}

Territory Registry::remove(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) throw ProtocolError("NOTFOUND");
    Territory entity = found->second;
    items_.erase(found);
    ++totalRemoved_;
    return entity;
}

vector<Territory> Registry::entities() const {
    vector<Territory> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) rows.push_back(entry.second);
    sort(rows.begin(), rows.end(),
         [](const Territory &left, const Territory &right) { return left.id < right.id; });
    return rows;
}

size_t Registry::count() const {
    return items_.size();
}

Registry::Snapshot Registry::snapshot() const {
    Snapshot state;
    state.items = items_;
    state.totalRegistered = totalRegistered_;
    state.totalRemoved = totalRemoved_;
    return state;
}

void Registry::restore(const Snapshot &state) {
    items_ = state.items;
    totalRegistered_ = state.totalRegistered;
    totalRemoved_ = state.totalRemoved;
}
