#include "common.hpp"
using namespace std;
using namespace engine;

static bool id_less(const ScaleEntity &left, const ScaleEntity &right) {
    return left.id < right.id;
}

void Registry::link(const ScaleEntity &entity) {
    scales_[entity.scale].insert(entity.id);
}

void Registry::unlink(const ScaleEntity &entity) {
    auto found = scales_.find(entity.scale);
    if (found == scales_.end()) {
        return;
    }
    found->second.erase(entity.id);
    if (found->second.empty()) {
        scales_.erase(found);
    }
}

void Registry::add(const ScaleEntity &entity) {
    if (!validate_entity(entity)) {
        throw CommandError("ARG");
    }
    if (items_.find(entity.id) != items_.end()) {
        throw CommandError("DUPLICATE");
    }
    items_[entity.id] = entity;
    link(entity);
}

void Registry::replace(const ScaleEntity &entity) {
    auto found = items_.find(entity.id);
    if (found == items_.end()) {
        throw CommandError("NOT_FOUND");
    }
    if (!validate_entity(entity)) {
        throw CommandError("ARG");
    }
    unlink(found->second);
    found->second = entity;
    link(entity);
}

ScaleEntity Registry::remove(const string &id) {
    auto found = items_.find(id);
    if (found == items_.end()) {
        throw CommandError("NOT_FOUND");
    }
    ScaleEntity prior = found->second;
    unlink(prior);
    items_.erase(found);
    return prior;
}

const ScaleEntity *Registry::get(const string &id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

ScaleEntity Registry::require(const string &id) const {
    const ScaleEntity *entity = get(id);
    if (entity == nullptr) {
        throw CommandError("NOT_FOUND");
    }
    return *entity;
}

vector<ScaleEntity> Registry::all_entities() const {
    vector<ScaleEntity> result;
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    sort(result.begin(), result.end(), id_less);
    return result;
}

vector<ScaleEntity> Registry::by_scale(const string &scale) const {
    vector<ScaleEntity> result;
    auto index = scales_.find(scale);
    if (index == scales_.end()) {
        return result;
    }
    for (const string &id : index->second) {
        auto item = items_.find(id);
        if (item != items_.end()) {
            result.push_back(item->second);
        }
    }
    sort(result.begin(), result.end(), id_less);
    return result;
}

size_t Registry::count() const {
    return items_.size();
}

map<string, int> Registry::scale_counts() const {
    map<string, int> result;
    for (const auto &entry : scales_) {
        result[entry.first] = static_cast<int>(entry.second.size());
    }
    return result;
}

Snapshot Registry::snapshot() const {
    return items_;
}

void Registry::restore(const Snapshot &snapshot) {
    items_ = snapshot;
    scales_.clear();
    for (const auto &entry : items_) {
        link(entry.second);
    }
}
