#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add(const Entity &entity) {
    if (items_.find(entity.ident) != items_.end()) {
        throw Failure("EXISTS");
    }
    items_[entity.ident] = entity;
}

const Entity &Registry::get(const string &ident) const {
    auto it = items_.find(ident);
    if (it == items_.end()) {
        throw Failure("NOT_FOUND");
    }
    return it->second;
}

void Registry::replace(const Entity &entity) {
    auto it = items_.find(entity.ident);
    if (it == items_.end()) {
        throw Failure("NOT_FOUND");
    }
    it->second = entity;
}

Entity Registry::remove(const string &ident) {
    auto it = items_.find(ident);
    if (it == items_.end()) {
        throw Failure("NOT_FOUND");
    }
    Entity prior = it->second;
    items_.erase(it);
    return prior;
}

void Registry::restore(const Entity &entity) {
    items_[entity.ident] = entity;
}

void Registry::drop(const string &ident) {
    items_.erase(ident);
}

vector<Entity> Registry::values() const {
    vector<Entity> result;
    for (const auto &entry : items_) {
        result.push_back(entry.second);
    }
    return result;
}

vector<i64> Registry::opacities() const {
    vector<i64> result;
    for (const auto &entry : items_) {
        result.push_back(entry.second.opacity);
    }
    return result;
}

size_t Registry::size() const {
    return items_.size();
}
