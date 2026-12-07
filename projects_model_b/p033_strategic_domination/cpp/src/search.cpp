#include "common.hpp"
using namespace std;
namespace engine {
namespace {
void ensureKeys(const map<string, string> &pairs, const vector<string> &allowed) {
    for (const auto &entry : pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) throw ProtocolError(StatusCode::BadArg);
    }
}
optional<i64> bound(const map<string, string> &pairs, const string &key, i64 low, i64 high) {
    if (!pairs.count(key)) return nullopt;
    const i64 value = decodeInt(pairs.at(key));
    if (value < low || value > high) throw ProtocolError(StatusCode::Range);
    return value;
}
} // namespace
vector<const Territory *> filterRows(const vector<Territory> &items, const map<string, string> &pairs) {
    const vector<string> allowed = {"faction", "terrain", "min_troops", "max_supply", "min_score", "sort", "limit"};
    ensureKeys(pairs, allowed);
    if (pairs.count("terrain")) {
        Terrain check;
        if (!terrainFromName(pairs.at("terrain"), check)) throw ProtocolError(StatusCode::BadArg);
    }
    const auto minTroops = bound(pairs, "min_troops", 0, 9999);
    const auto maxSupply = bound(pairs, "max_supply", 0, 9999);
    const auto minScore = bound(pairs, "min_score", 0, 100000);
    const i64 limit = bound(pairs, "limit", 1, 64).value_or(64);
    const string sortKey = pairs.count("sort") ? pairs.at("sort") : "id";
    if (sortKey != "id" && sortKey != "score" && sortKey != "troops") throw ProtocolError(StatusCode::BadArg);
    vector<const Territory *> rows;
    for (const Territory &item : items) {
        if (pairs.count("faction") && item.faction != pairs.at("faction")) continue;
        if (pairs.count("terrain") && terrainName(item.terrain) != pairs.at("terrain")) continue;
        if (minTroops && item.troops < *minTroops) continue;
        if (maxSupply && item.supply > *maxSupply) continue;
        if (minScore && scoreOf(item) < *minScore) continue;
        rows.push_back(&item);
    }
    sort(rows.begin(), rows.end(), [&](const Territory *a, const Territory *b) {
        if (sortKey == "score" && scoreOf(*a) != scoreOf(*b)) return scoreOf(*a) < scoreOf(*b);
        if (sortKey == "troops" && a->troops != b->troops) return a->troops < b->troops;
        return a->tid < b->tid;
    });
    if (rows.size() > static_cast<size_t>(limit)) rows.resize(static_cast<size_t>(limit));
    return rows;
}
vector<const Territory *> rankRows(const vector<Territory> &items, const map<string, string> &pairs) {
    ensureKeys(pairs, {"limit"});
    const i64 limit = bound(pairs, "limit", 1, 64).value_or(3);
    vector<const Territory *> rows;
    for (const Territory &item : items) rows.push_back(&item);
    sort(rows.begin(), rows.end(), [](const Territory *a, const Territory *b) {
        if (scoreOf(*a) != scoreOf(*b)) return scoreOf(*a) > scoreOf(*b);
        if (a->troops != b->troops) return a->troops > b->troops;
        return a->tid < b->tid;
    });
    if (rows.size() > static_cast<size_t>(limit)) rows.resize(static_cast<size_t>(limit));
    return rows;
}
} // namespace engine
