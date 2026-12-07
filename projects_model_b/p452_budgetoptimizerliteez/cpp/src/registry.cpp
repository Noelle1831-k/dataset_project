#include "common.hpp"

using namespace std;
using namespace engine;

bool engine::reg_add(Registry &registry, const Budget &budget) {
    if (registry.items.find(budget.id) != registry.items.end()) {
        return false;
    }
    registry.items.emplace(budget.id, budget);
    return true;
}

Budget *engine::reg_get(Registry &registry, const string &id) {
    auto found = registry.items.find(id);
    if (found == registry.items.end()) {
        return nullptr;
    }
    return &found->second;
}

void engine::reg_erase(Registry &registry, const string &id) {
    registry.items.erase(id);
}

bool engine::reg_mark_removed(Registry &registry, const string &id) {
    Budget *budget = reg_get(registry, id);
    if (budget == nullptr || !budget->active) {
        return false;
    }
    budget->active = false;
    return true;
}

void engine::reg_restore(Registry &registry, const Budget &snapshot) {
    Budget restored = snapshot;
    restored.active = true;
    registry.items[restored.id] = restored;
}

vector<Budget *> engine::reg_active(Registry &registry) {
    vector<Budget *> result;
    for (auto &item : registry.items) {
        if (item.second.active) {
            result.push_back(&item.second);
        }
    }
    return result;
}

i64 engine::reg_removed_count(Registry &registry) {
    i64 count = 0;
    for (const auto &item : registry.items) {
        if (!item.second.active) {
            count += 1;
        }
    }
    return count;
}
