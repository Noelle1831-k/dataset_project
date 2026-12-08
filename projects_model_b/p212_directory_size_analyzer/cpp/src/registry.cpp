#include "common.hpp"

using namespace std;

namespace engine {

i64 Registry::count() const {
    return static_cast<i64>(items_.size());
}

const Entity *Registry::get(const string &id) const {
    auto it = items_.find(id);
    return it == items_.end() ? nullptr : &it->second;
}

const Entity &Registry::require(const string &id) const {
    auto it = items_.find(id);
    if (it == items_.end()) {
        throw CliError{Status::NotFound, "unknown id " + id};
    }
    return it->second;
}

void Registry::add(const Entity &entity) {
    if (items_.count(entity.id) != 0) {
        throw CliError{Status::Existing, "duplicate id " + entity.id};
    }
    if (items_.size() >= MAX_ENTITIES) {
        throw CliError{Status::Limit, "registry is full"};
    }
    items_[entity.id] = entity;
    total_ += entity.bytes;
}

void Registry::replace(const Entity &entity) {
    const Entity &old = require(entity.id);
    total_ = total_ - old.bytes + entity.bytes;
    items_[entity.id] = entity;
}

Entity Registry::remove(const string &id) {
    const Entity &entity = require(id);
    total_ -= entity.bytes;
    Entity copy = entity;
    items_.erase(id);
    return copy;
}

vector<Entity> Registry::snapshot() const {
    vector<Entity> copy;
    copy.reserve(items_.size());
    for (const auto &entry : items_) {
        copy.push_back(entry.second);
    }
    return copy;
}

void Registry::restore(const vector<Entity> &snapshot) {
    items_.clear();
    total_ = 0;
    for (const Entity &entity : snapshot) {
        items_[entity.id] = entity;
        total_ += entity.bytes;
    }
}

vector<Entity> Registry::sorted_entities() const {
    vector<Entity> rows;
    rows.reserve(items_.size());
    for (const auto &entry : items_) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Entity &left, const Entity &right) {
        return left.id < right.id;
    });
    return rows;
}

i64 Registry::total_bytes() const {
    return total_;
}

}  // namespace engine
