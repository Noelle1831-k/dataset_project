#include "common.hpp"
using namespace std;
namespace engine {
namespace {
bool hasKey(const map<string, string> &pairs, const string &key) { return pairs.count(key) != 0; }
void ensureKeys(const map<string, string> &pairs, const vector<string> &required, const vector<string> &allowed) {
    for (const auto &entry : pairs) {
        if (find(allowed.begin(), allowed.end(), entry.first) == allowed.end()) throw ProtocolError(StatusCode::BadArg);
    }
    for (const string &key : required) if (!hasKey(pairs, key)) throw ProtocolError(StatusCode::BadArg);
}
i64 number(const map<string, string> &pairs, const string &key, i64 low, i64 high,
           optional<i64> fallback = nullopt) {
    if (!hasKey(pairs, key)) {
        if (!fallback.has_value()) throw ProtocolError(StatusCode::BadArg);
        return *fallback;
    }
    const i64 value = decodeInt(pairs.at(key));
    if (value < low || value > high) throw ProtocolError(StatusCode::Range);
    return value;
}
Terrain terrain(const string &name) {
    Terrain value;
    if (!terrainFromName(name, value)) throw ProtocolError(StatusCode::BadArg);
    return value;
}
} // namespace
Engine::Engine() { journal_.push(registry_.all(), round_); }
void Engine::commit() { journal_.push(registry_.all(), round_); }
string Engine::init(const map<string, string> &pairs) {
    const vector<string> allowed = {"name"};
    ensureKeys(pairs, {}, allowed);
    const string next = hasKey(pairs, "name") ? pairs.at("name") : "frontier";
    if (!validFaction(next)) throw ProtocolError(StatusCode::BadArg);
    name_ = next;
    round_ = 1;
    registry_.clear();
    journal_.clear();
    journal_.push(registry_.all(), round_);
    return "OK INIT name=" + name_ + " round=1 count=0";
}
string Engine::registerTerritory(const map<string, string> &pairs) {
    const vector<string> required = {"id", "faction", "terrain", "troops", "supply"};
    const vector<string> allowed = {"id", "faction", "terrain", "troops", "supply", "intel"};
    ensureKeys(pairs, required, allowed);
    if (!validId(pairs.at("id")) || !validFaction(pairs.at("faction"))) throw ProtocolError(StatusCode::BadArg);
    Territory item;
    item.tid = pairs.at("id");
    item.faction = pairs.at("faction");
    item.terrain = terrain(pairs.at("terrain"));
    item.troops = number(pairs, "troops", 0, kMaxTroops);
    item.supply = number(pairs, "supply", 0, kMaxSupply);
    item.intel = number(pairs, "intel", 0, kMaxIntel, 0);
    if (registry_.has(item.tid)) throw ProtocolError(StatusCode::Duplicate);
    if (!registry_.add(item)) throw ProtocolError(StatusCode::Full);
    commit();
    return "OK REGISTER id=" + item.tid + " count=" + to_string(registry_.count());
}
string Engine::update(const map<string, string> &pairs) {
    const vector<string> allowed = {"id", "troops", "supply", "intel", "terrain"};
    ensureKeys(pairs, {"id"}, allowed);
    Territory *item = registry_.get(pairs.at("id"));
    if (!item) throw ProtocolError(StatusCode::NotFound);
    if (pairs.size() == 1) throw ProtocolError(StatusCode::BadArg);
    i64 troops = item->troops, supply = item->supply, intel = item->intel;
    Terrain nextTerrain = item->terrain;
    if (hasKey(pairs, "troops")) troops = number(pairs, "troops", 0, kMaxTroops);
    if (hasKey(pairs, "supply")) supply = number(pairs, "supply", 0, kMaxSupply);
    if (hasKey(pairs, "intel")) intel = number(pairs, "intel", 0, kMaxIntel);
    if (hasKey(pairs, "terrain")) nextTerrain = terrain(pairs.at("terrain"));
    item->troops = troops; item->supply = supply; item->intel = intel; item->terrain = nextTerrain;
    commit();
    return "OK UPDATE id=" + item->tid + " score=" + to_string(scoreOf(*item)) + " status=" + statusName(statusOf(*item));
}
string Engine::advance(const map<string, string> &pairs) {
    ensureKeys(pairs, {"id", "op"}, {"id", "op", "amount"});
    Territory *item = registry_.get(pairs.at("id"));
    if (!item) throw ProtocolError(StatusCode::NotFound);
    const string op = pairs.at("op");
    const i64 amount = number(pairs, "amount", 10, 500, 100);
    if (op == "assault") {
        if (item->troops < amount) throw ProtocolError(StatusCode::State);
        item->troops -= amount;
        item->supply = min(kMaxSupply, item->supply + amount * 2);
    } else if (op == "recon") {
        const i64 cost = amount / 2;
        if (item->supply < cost) throw ProtocolError(StatusCode::State);
        item->supply -= cost;
        item->intel = min(kMaxIntel, item->intel + amount / 3);
    } else if (op == "fortify") {
        const i64 cost = amount * 2;
        if (item->supply < cost) throw ProtocolError(StatusCode::State);
        item->supply -= cost;
        item->troops = min(kMaxTroops, item->troops + amount * 3);
    } else throw ProtocolError(StatusCode::BadArg);
    ++round_;
    commit();
    return "OK ADVANCE id=" + item->tid + " op=" + op + " amount=" + to_string(amount) + " round=" + to_string(round_) + " score=" + to_string(scoreOf(*item)) + " status=" + statusName(statusOf(*item));
}
string Engine::remove(const map<string, string> &pairs) {
    ensureKeys(pairs, {"id"}, {"id"});
    if (!registry_.remove(pairs.at("id"))) throw ProtocolError(StatusCode::NotFound);
    commit();
    return "OK REMOVE id=" + pairs.at("id") + " count=" + to_string(registry_.count());
}
string Engine::rollback(const map<string, string> &pairs) {
    ensureKeys(pairs, {}, {"steps"});
    const i64 steps = number(pairs, "steps", 1, 64, 1);
    auto restored = journal_.rollback(static_cast<int>(steps));
    if (!restored.has_value()) throw ProtocolError(StatusCode::Empty);
    round_ = restored->round;
    registry_.clear();
    for (const Territory &item : restored->items) registry_.add(item);
    return "OK ROLLBACK steps=" + to_string(steps) + " round=" + to_string(round_) + " count=" + to_string(registry_.count());
}
} // namespace engine
