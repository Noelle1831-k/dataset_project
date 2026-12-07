#include "common.hpp"
using namespace std;
using namespace engine;

Status engine::regAdd(Registry& registry, const Kingdom& kingdom) {
    if (registry.byId.count(kingdom.kid) != 0U) return Status::Duplicate;
    if (static_cast<int>(registry.items.size()) >= registry.capacity) return Status::Limit;
    registry.byId[kingdom.kid] = static_cast<int>(registry.items.size());
    registry.items.push_back(kingdom);
    return Status::Ok;
}

Kingdom* engine::regGet(Registry& registry, const string& kid) {
    auto found = registry.byId.find(kid);
    if (found == registry.byId.end()) return nullptr;
    return &registry.items[static_cast<size_t>(found->second)];
}

const Kingdom* engine::regGet(const Registry& registry, const string& kid) {
    auto found = registry.byId.find(kid);
    if (found == registry.byId.end()) return nullptr;
    return &registry.items[static_cast<size_t>(found->second)];
}

const vector<Kingdom>& engine::regAll(const Registry& registry) {
    return registry.items;
}

void engine::regRelationSet(Registry& registry, const string& left,
                            const string& right, const string& stance) {
    auto key = left < right ? make_pair(left, right) : make_pair(right, left);
    if (stance == "neutral") registry.relations.erase(key);
    else registry.relations[key] = stance;
}

string engine::regRelationGet(const Registry& registry, const string& left,
                              const string& right) {
    auto key = left < right ? make_pair(left, right) : make_pair(right, left);
    auto found = registry.relations.find(key);
    return found == registry.relations.end() ? "neutral" : found->second;
}

pair<int, int> engine::regRelationCounts(const Registry& registry, const string& kid) {
    int allies = 0;
    int wars = 0;
    for (const auto& entry : registry.relations) {
        if (entry.first.first == kid || entry.first.second == kid) {
            if (entry.second == "ally") ++allies;
            if (entry.second == "war") ++wars;
        }
    }
    return {allies, wars};
}

pair<int, int> engine::regPairCounts(const Registry& registry) {
    int allies = 0;
    int wars = 0;
    for (const auto& entry : registry.relations) {
        if (entry.second == "ally") ++allies;
        if (entry.second == "war") ++wars;
    }
    return {allies, wars};
}

Snapshot engine::regSnapshot(const Registry& registry) {
    Snapshot snapshot;
    snapshot.items = registry.items;
    snapshot.relations = registry.relations;
    return snapshot;
}

void engine::regRestore(Registry& registry, const Snapshot& snapshot) {
    registry.items = snapshot.items;
    registry.byId.clear();
    for (size_t i = 0; i < registry.items.size(); ++i) {
        registry.byId[registry.items[i].kid] = static_cast<int>(i);
    }
    registry.relations = snapshot.relations;
}
