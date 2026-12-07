#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::reg_put(Registry &registry, const Entry &entry) {
    auto found = registry.items.find(entry.path);
    if (found == registry.items.end() && static_cast<int>(registry.items.size()) >= MAX_ENTRIES) {
        return false;
    }
    registry.items[entry.path] = entry;
    return true;
}

const Entry *engine::reg_get(const Registry &registry, const string &path) {
    auto found = registry.items.find(path);
    if (found == registry.items.end()) {
        return nullptr;
    }
    return &found->second;
}

bool engine::reg_remove(Registry &registry, const string &path) {
    return registry.items.erase(path) > 0;
}

i64 engine::reg_total(const Registry &registry) {
    i64 total = 0;
    for (const auto &item : registry.items) {
        total += item.second.size;
    }
    return total;
}
