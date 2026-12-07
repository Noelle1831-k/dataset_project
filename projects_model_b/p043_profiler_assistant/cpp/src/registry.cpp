#include "common.hpp"

namespace engine {
using namespace std;

bool registry_register(Registry &registry, const Profile &profile) {
    if (registry.items.count(profile.id) > 0) return false;
    registry.items.emplace(profile.id, profile);
    return true;
}

void registry_force_insert(Registry &registry, const Profile &profile) {
    registry.items[profile.id] = profile;
}

void registry_force_remove(Registry &registry, const string &id) {
    registry.items.erase(id);
}

Profile *registry_get(Registry &registry, const string &id) {
    auto found = registry.items.find(id);
    return found == registry.items.end() ? nullptr : &found->second;
}

bool registry_remove(Registry &registry, const string &id, Profile &removed) {
    auto found = registry.items.find(id);
    if (found == registry.items.end()) return false;
    removed = found->second;
    registry.items.erase(found);
    return true;
}

void registry_replace(Registry &registry, const Profile &profile) {
    registry.items[profile.id] = profile;
}

size_t registry_count(const Registry &registry) {
    return registry.items.size();
}

vector<Profile> registry_sorted(const Registry &registry) {
    vector<Profile> records;
    records.reserve(registry.items.size());
    for (const auto &pair : registry.items) records.push_back(pair.second);
    sort(records.begin(), records.end(), [](const Profile &left, const Profile &right) {
        return left.id < right.id;
    });
    return records;
}

}  // namespace engine
