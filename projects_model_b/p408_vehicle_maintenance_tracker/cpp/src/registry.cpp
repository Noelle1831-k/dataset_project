#include "common.hpp"

using namespace std;
using namespace engine;

int engine::Registry::count() const {
    return static_cast<int>(items_.size());
}

Vehicle* engine::Registry::find(const string& id) {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

const Vehicle* engine::Registry::find(const string& id) const {
    auto found = items_.find(id);
    return found == items_.end() ? nullptr : &found->second;
}

void engine::Registry::add(Vehicle vehicle) {
    if (items_.count(vehicle.id) > 0) {
        throw EngineError(Status::Exists);
    }
    if (static_cast<int>(items_.size()) >= MAX_VEHICLES) {
        throw EngineError(Status::Capacity);
    }
    const string id = vehicle.id;
    order_.push_back(id);
    items_.emplace(id, std::move(vehicle));
}

bool engine::Registry::remove(const string& id) {
    auto found = items_.find(id);
    if (found == items_.end()) {
        return false;
    }
    items_.erase(found);
    auto position = std::find(order_.begin(), order_.end(), id);
    if (position != order_.end()) {
        order_.erase(position);
    }
    return true;
}

void engine::Registry::replace(Vehicle vehicle) {
    items_[vehicle.id] = std::move(vehicle);
}

vector<Vehicle*> engine::Registry::values() {
    vector<Vehicle*> result;
    result.reserve(order_.size());
    for (const string& id : order_) {
        result.push_back(&items_.at(id));
    }
    return result;
}

vector<const Vehicle*> engine::Registry::const_values() const {
    vector<const Vehicle*> result;
    result.reserve(order_.size());
    for (const string& id : order_) {
        result.push_back(&items_.at(id));
    }
    return result;
}

int engine::registry_size(const Registry& registry) {
    return registry.count();
}

Vehicle* engine::registry_lookup(Registry& registry, const string& id) {
    return registry.find(id);
}

const Vehicle* engine::registry_lookup_const(const Registry& registry, const string& id) {
    return registry.find(id);
}

Status engine::registry_insert(Registry& registry, Vehicle vehicle) {
    try {
        registry.add(std::move(vehicle));
        return Status::Ok;
    } catch (const EngineError& error) {
        return error.code();
    }
}

bool engine::registry_erase(Registry& registry, const string& id) {
    return registry.remove(id);
}

bool engine::registry_restore(Registry& registry, const Vehicle& vehicle) {
    registry.replace(vehicle);
    return true;
}

vector<const Vehicle*> engine::registry_visible(const Registry& registry) {
    return registry.const_values();
}

int engine::registry_totals(const Registry& registry, int* services, i64* cost) {
    *services = 0;
    *cost = 0;
    for (const Vehicle* vehicle : registry.const_values()) {
        *services += vehicle->services;
        *cost += vehicle->cost;
    }
    return registry.count();
}
