#include "common.hpp"

using namespace std;
using namespace engine;

Status engine::Registry::add(const Entity &entity) {
    if (items_.count(entity.id) != 0) return Status::Duplicate;
    if (items_.size() >= 500) return Status::Full;
    items_[entity.id] = entity;
    return Status::Ok;
}

void engine::Registry::put(const Entity &entity) {
    items_[entity.id] = entity;
}

void engine::Registry::discard(const string &id) {
    items_.erase(id);
}

bool engine::Registry::remove(const string &id, Entity &out) {
    auto found = items_.find(id);
    if (found == items_.end()) return false;
    out = found->second;
    items_.erase(found);
    return true;
}

const Entity *engine::Registry::find(const string &id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

size_t engine::Registry::count() const {
    return items_.size();
}

vector<Entity> engine::Registry::values() const {
    vector<Entity> records;
    records.reserve(items_.size());
    for (const auto &item : items_) records.push_back(item.second);
    return records;
}

void engine::reg_init(Registry &registry) {
    registry = Registry{};
}

Status engine::reg_add(Registry &registry, const Entity &entity) {
    return registry.add(entity);
}

void engine::reg_put(Registry &registry, const Entity &entity) {
    registry.put(entity);
}

void engine::reg_discard(Registry &registry, const string &id) {
    registry.discard(id);
}

bool engine::reg_remove(Registry &registry, const string &id, Entity &out) {
    return registry.remove(id, out);
}

const Entity *engine::reg_find(const Registry &registry, const string &id) {
    return registry.find(id);
}

size_t engine::reg_count(const Registry &registry) {
    return registry.count();
}

vector<Entity> engine::reg_values(const Registry &registry) {
    return registry.values();
}
