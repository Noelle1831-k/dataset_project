#include "common.hpp"

using namespace std;
using namespace engine;

void OperationEngine::online() const {
    if (!registry_.initialized) fail("no_init");
}

void OperationEngine::commit() {
    journal_.commit(registry_);
}

vector<string> OperationEngine::init(const KeyMap &pairs) {
    checkKeys(pairs, {"budget"});
    i64 budget = boundedInt(pairs.at("budget"), 0, 1000000);
    if (registry_.initialized) fail("state");
    registry_.reset(budget);
    journal_.reset(registry_);
    return {"OK INIT budget=" + to_string(budget)};
}

vector<string> OperationEngine::recruit(const KeyMap &pairs) {
    online();
    checkKeys(pairs, {"id", "skill", "stealth", "weapon"});
    string id = tokenId(pairs.at("id"));
    int skill = static_cast<int>(boundedInt(pairs.at("skill"), 0, 100));
    int stealth = static_cast<int>(boundedInt(pairs.at("stealth"), 0, 100));
    Sniper sniper = buildSniper(id, skill, stealth, pairs.at("weapon"));
    if (registry_.findSniper(id) != nullptr) fail("dup");
    i64 cost = sniperCost(skill, stealth, sniper.weapon);
    if (registry_.budget < cost) fail("budget");
    registry_.budget -= cost;
    registry_.addSniper(sniper);
    commit();
    return {"OK RECRUIT id=" + id + " cost=" + to_string(cost) +
            " budget=" + to_string(registry_.budget)};
}

vector<string> OperationEngine::mission(const KeyMap &pairs) {
    online();
    checkKeys(pairs, {"id", "threat", "difficulty", "reward"});
    string id = tokenId(pairs.at("id"));
    int threat = static_cast<int>(boundedInt(pairs.at("threat"), 10, 240));
    int difficulty = static_cast<int>(boundedInt(pairs.at("difficulty"), 1, 5));
    int reward = static_cast<int>(boundedInt(pairs.at("reward"), 0, 1000));
    Mission item = buildMission(id, threat, difficulty, reward);
    if (registry_.findMission(id) != nullptr) fail("dup");
    registry_.addMission(item);
    commit();
    return {"OK MISSION id=" + id + " target=" + to_string(missionTarget(threat, difficulty))};
}

vector<string> OperationEngine::assign(const KeyMap &pairs) {
    online();
    checkKeys(pairs, {"sniper", "mission"});
    string sniperId = tokenId(pairs.at("sniper"));
    string missionId = tokenId(pairs.at("mission"));
    Sniper *sniper = registry_.findSniper(sniperId);
    Mission *item = registry_.findMission(missionId);
    if (sniper == nullptr || item == nullptr) fail("not_found");
    if (sniper->status != SniperStatus::Ready || item->status != MissionStatus::Open) {
        fail("conflict");
    }
    sniper->status = SniperStatus::Assigned;
    item->status = MissionStatus::Assigned;
    item->sniper = sniper->id;
    item->paired = true;
    commit();
    return {"OK ASSIGN sniper=" + sniper->id + " mission=" + item->id +
            " power=" + to_string(powerOf(*sniper)) +
            " target=" + to_string(targetOf(*item))};
}

vector<string> OperationEngine::fire(const KeyMap &pairs) {
    online();
    checkKeys(pairs, {"mission"});
    string missionId = tokenId(pairs.at("mission"));
    Mission *item = registry_.findMission(missionId);
    if (item == nullptr) fail("not_found");
    if (item->status != MissionStatus::Assigned) fail("conflict");
    Sniper *sniper = registry_.findSniper(item->sniper);
    if (sniper == nullptr) fail("state");
    int power = powerOf(*sniper);
    int target = targetOf(*item);
    sniper->status = SniperStatus::Ready;
    string result;
    string extra;
    if (power >= target) {
        item->status = MissionStatus::Cleared;
        ++sniper->cleared;
        registry_.budget += item->reward;
        result = "SUCCESS";
        extra = "reward=" + to_string(item->reward);
    } else {
        item->status = MissionStatus::Failed;
        int penalty = 5 * item->difficulty;
        registry_.budget -= penalty;
        result = "FAIL";
        extra = "penalty=" + to_string(penalty);
    }
    commit();
    return {"OK FIRE mission=" + item->id + " result=" + result +
            " power=" + to_string(power) + " target=" + to_string(target) +
            " " + extra + " budget=" + to_string(registry_.budget)};
}
