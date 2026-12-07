#include "common.hpp"

using namespace std;
using namespace engine;

vector<Territory> engine::filterTerritories(const Registry& registry,
                                            const string& terrain, bool hasTerrain,
                                            const string& owner, bool hasOwner) {
    vector<Territory> hits;
    for (const Territory& territory : registry.all()) {
        if (hasTerrain && territory.terrain != terrain) continue;
        if (hasOwner && territory.owner != owner) continue;
        hits.push_back(territory);
    }
    return hits;
}

vector<Territory> engine::rankByPower(const Registry& registry) {
    vector<Territory> items = registry.all();
    sort(items.begin(), items.end(), [](const Territory& left, const Territory& right) {
        if (left.power() != right.power()) return left.power() > right.power();
        return left.tid < right.tid;
    });
    return items;
}

vector<Territory> engine::takeRange(const vector<Territory>& items, i64 start, i64 stop) {
    if (start < 0) start = 0;
    if (stop > static_cast<i64>(items.size())) stop = static_cast<i64>(items.size());
    if (start >= stop) return {};
    return vector<Territory>(items.begin() + static_cast<size_t>(start),
                             items.begin() + static_cast<size_t>(stop));
}

Result engine::handleFilter(const Args& args, const Registry& registry) {
    string code;
    string terrain;
    string owner;
    bool hasTerrain = hasKey(args, "terrain");
    bool hasOwner = hasKey(args, "owner");
    if (hasTerrain) {
        vector<string> allowed;
        for (const pair<const string, i64>& entry : terrains()) {
            allowed.push_back(entry.first);
        }
        if (!tokenArg(args, "terrain", allowed, &terrain, &code)) return failure(code);
    }
    if (hasOwner) {
        if (!tokenArg(args, "owner", owners(), &owner, &code)) return failure(code);
    }
    vector<Territory> hits = filterTerritories(registry, terrain, hasTerrain,
                                               owner, hasOwner);
    return success({renderFilter(hits)});
}

Result engine::handleLeaderboard(const Args& args, const Registry& registry) {
    i64 k = 0;
    string code;
    if (!intArg(args, "k", 1, 12, &k, &code)) return failure(code);
    return success({renderBoard(k, takeRange(rankByPower(registry), 0, k))});
}
