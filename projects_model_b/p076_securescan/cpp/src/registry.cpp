#include "common.hpp"

using namespace std;

namespace engine {

void Registry::bump(const Entity &entity, int delta) {
    total_ += delta;
    if (entity.status == "OPEN") {
        open_ += delta;
    }
    if (entity.status == "QUARANTINED") {
        quarantined_ += delta;
    }
    if (entity.risk >= 800) {
        critical_ += delta;
    }
}

bool Registry::add(const Entity &entity) {
    if (items_.find(entity.scanId) != items_.end()) {
        return false;
    }
    items_[entity.scanId] = entity;
    bump(entity, 1);
    return true;
}

bool Registry::replace(const Entity &entity) {
    auto found = items_.find(entity.scanId);
    if (found == items_.end()) {
        return false;
    }
    bump(found->second, -1);
    found->second = entity;
    bump(entity, 1);
    return true;
}

bool Registry::remove(const string &scanId, Entity &out) {
    auto found = items_.find(scanId);
    if (found == items_.end()) {
        return false;
    }
    out = found->second;
    bump(found->second, -1);
    items_.erase(found);
    return true;
}

bool Registry::get(const string &scanId, Entity &out) const {
    auto found = items_.find(scanId);
    if (found == items_.end()) {
        return false;
    }
    out = found->second;
    return true;
}

bool Registry::exists(const string &scanId) const {
    return items_.find(scanId) != items_.end();
}

vector<Entity> Registry::all() const {
    vector<Entity> out;
    out.reserve(items_.size());
    for (const auto &entry : items_) {
        out.push_back(entry.second);
    }
    return out;
}

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

void Registry::counts(i64 &total, i64 &open, i64 &quarantined,
                      i64 &critical) const {
    total = total_;
    open = open_;
    quarantined = quarantined_;
    critical = critical_;
}

}  // namespace engine
