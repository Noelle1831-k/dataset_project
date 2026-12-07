#include "common.hpp"

using namespace std;
using namespace engine;

size_t Registry::count() const {
    return items_.size();
}

const Entity *Registry::find(const string &id) const {
    for (const Entity &entity : items_) {
        if (entity.id == id) {
            return &entity;
        }
    }
    return nullptr;
}

bool Registry::contains(const string &id) const {
    return find(id) != nullptr;
}

bool Registry::add(const Entity &entity) {
    if (contains(entity.id)) {
        return false;
    }
    items_.push_back(entity);
    return true;
}

bool Registry::replace(const Entity &entity) {
    for (Entity &existing : items_) {
        if (existing.id == entity.id) {
            existing = entity;
            return true;
        }
    }
    return false;
}

bool Registry::remove(const string &id) {
    for (auto item = items_.begin(); item != items_.end(); ++item) {
        if (item->id == id) {
            items_.erase(item);
            return true;
        }
    }
    return false;
}

const vector<Entity> &Registry::all() const {
    return items_;
}

void Registry::totals(i64 &revenue, i64 &cost) const {
    revenue = 0;
    cost = 0;
    for (const Entity &entity : items_) {
        revenue += entity.revenue;
        cost += entity.cost;
    }
}

size_t Registry::lossCount() const {
    size_t losses = 0;
    for (const Entity &entity : items_) {
        if (entity.profit() < 0) {
            losses += 1;
        }
    }
    return losses;
}
