#include "common.hpp"

using namespace std;
using namespace engine;

Layer *reg::find(Registry &registry, const string &id) {
    auto it = registry.layers.find(id);
    if (it == registry.layers.end()) {
        return nullptr;
    }
    return &it->second;
}

bool reg::add(Registry &registry, const Layer &layer) {
    if (registry.layers.find(layer.id) != registry.layers.end()) {
        return false;
    }
    registry.layers.emplace(layer.id, layer);
    return true;
}

bool reg::drop(Registry &registry, const string &id) {
    auto it = registry.layers.find(id);
    if (it == registry.layers.end()) {
        return false;
    }
    registry.layers.erase(it);
    return true;
}

i64 reg::count(const Registry &registry) {
    return static_cast<i64>(registry.layers.size());
}

i64 reg::liveCount(const Registry &registry) {
    i64 total = 0;
    for (const auto &entry : registry.layers) {
        if (isLive(entry.second)) {
            total += 1;
        }
    }
    return total;
}
