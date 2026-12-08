#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(GameState &state, Registry &registry, JournalLog &journal)
    : state_(state), registry_(registry), journal_(journal) {}

void OperationEngine::record(const string &kind) {
    journal_.record(kind, state_, registry_.snapshot());
}

Result OperationEngine::initialize(const string &terrain, i64 supplies, i64 morale) {
    state_.reset(terrain, supplies, morale);
    registry_.clear();
    journal_.clear();
    return {true, "", {{"terrain", terrain}, {"supplies", number(supplies)},
                       {"morale", number(morale)}}};
}

Result OperationEngine::registerSquad(const string &id, const string &unit, i64 strength,
                                      i64 sector, const string &stance) {
    if (registry_.get(id) != nullptr) return {false, "DUPLICATE", {}};
    record("REGISTER");
    Squad squad;
    squad.id = id;
    squad.unit = unit;
    squad.strength = strength;
    squad.sector = sector;
    squad.stance = stance;
    registry_.add(squad);
    return {true, "", {{"id", id}, {"type", unit}, {"strength", number(strength)},
                       {"sector", number(sector)}, {"stance", stance},
                       {"total", number(static_cast<i64>(registry_.total()))}}};
}

Result OperationEngine::update(const string &id, bool hasStrength, i64 strength,
                               bool hasSector, i64 sector, bool hasStance,
                               const string &stance) {
    Squad *squad = registry_.get(id);
    if (squad == nullptr) return {false, "NOT_FOUND", {}};
    record("UPDATE");
    if (hasStrength) squad->strength = strength;
    if (hasSector) squad->sector = sector;
    if (hasStance) squad->stance = stance;
    return {true, "", {{"id", squad->id}, {"strength", number(squad->strength)},
                       {"sector", number(squad->sector)}, {"stance", squad->stance},
                       {"total", number(static_cast<i64>(registry_.total()))}}};
}

Result OperationEngine::engage(i64 sector, i64 enemy) {
    vector<Squad> engaged = registry_.inSector(sector);
    if (engaged.empty()) return {false, "EMPTY", {}};
    i64 cost = static_cast<i64>(engaged.size()) * 5 + enemy / 100;
    if (cost > state_.supplies) return {false, "SUPPLIES", {}};
    record("ENGAGE");
    i64 stanceSum = 0;
    for (const Squad &squad : engaged) stanceSum += squad.strength * STANCE_FACTOR.at(squad.stance);
    i64 force = stanceSum * TERRAIN_FACTOR.at(state_.terrain) / 100000000;
    force += state_.morale * 3 + state_.supplies / 20;
    i64 power = enemy * 10;
    string result;
    i64 rate;
    if (force > power) {
        result = "victory";
        rate = 1500 + power * 4000 / max<i64>(force, 1);
    } else if (force < power) {
        result = "defeat";
        rate = 5000 + force * 3000 / power;
    } else {
        result = "draw";
        rate = 2500;
    }
    i64 casualties = 0;
    i64 routed = 0;
    for (const Squad &snapshot : engaged) {
        Squad *squad = registry_.get(snapshot.id);
        i64 loss = squad->strength * rate / 10000;
        if (squad->strength > 0 && loss == 0) loss = 1;
        loss = min(loss, squad->strength);
        squad->strength -= loss;
        casualties += loss;
        if (squad->strength == 0) ++routed;
        ++squad->battles;
        if (result == "victory") ++squad->wins;
        else if (result == "defeat") ++squad->losses;
    }
    state_.supplies -= cost;
    ++state_.battles;
    if (result == "victory") {
        ++state_.wins;
        state_.morale = clamp(state_.morale + 4, 0, 100);
    } else if (result == "defeat") {
        ++state_.losses;
        state_.morale = clamp(state_.morale - 6, 0, 100);
    }
    return {true, "", {{"sector", number(sector)}, {"enemy", number(enemy)},
        {"result", result}, {"force", number(force)}, {"enemy_power", number(power)},
        {"casualties", number(casualties)}, {"routed", number(routed)},
        {"supplies", number(state_.supplies)}, {"morale", number(state_.morale)},
        {"battles", number(state_.battles)}}};
}

Result OperationEngine::rollback(int steps) {
    JournalEntry entry;
    if (!journal_.replay(steps, entry)) return {false, "RANGE", {}};
    state_ = entry.state;
    registry_.restore(entry.squads);
    return {true, "", {{"steps", number(steps)},
        {"depth", number(static_cast<i64>(journal_.depth()))},
        {"total", number(static_cast<i64>(registry_.total()))},
        {"supplies", number(state_.supplies)}, {"morale", number(state_.morale)}}};
}
