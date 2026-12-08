#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Plan& plan) {
    return items_.emplace(plan.id, plan).second;
}

Plan* Registry::get(const string& id) {
    auto found = items_.find(id);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

const Plan* Registry::get(const string& id) const {
    auto found = items_.find(id);
    if (found == items_.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::remove(const string& id) {
    auto found = items_.find(id);
    if (found == items_.end()) {
        return false;
    }
    items_.erase(found);
    return true;
}

vector<Plan*> Registry::all_plans() {
    vector<Plan*> plans;
    plans.reserve(items_.size());
    for (auto& item : items_) {
        plans.push_back(&item.second);
    }
    return plans;
}

vector<Plan*> Registry::by_sport(const string& sport) {
    vector<Plan*> plans;
    for (auto& item : items_) {
        if (item.second.sport == sport) {
            plans.push_back(&item.second);
        }
    }
    return plans;
}

size_t Registry::count() const {
    return items_.size();
}

void Registry::clear() {
    items_.clear();
}
