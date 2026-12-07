#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::registerHunter(const Args &args) {
    requireKeys(args, {"id", "weapon", "armor", "rank"});
    const string hunterId = parseId(args.at("id"));
    const string weapon = literal(args.at("weapon"),
                                  {"bone", "iron", "steel", "crystal", "dragon"});
    const string armor = literal(args.at("armor"),
                                 {"leather", "chain", "plate", "rune", "mythic"});
    const int rank = static_cast<int>(parseInteger(args.at("rank"), 0, 5));
    if (registry_.hasHunter(hunterId)) {
        throw ProtocolError{Status::DupId};
    }
    const Hunter hunter = makeHunter(hunterId, weapon, armor, rank);
    registry_.addHunter(hunter);
    return {"REGISTER " + hunterId + " OK weapon=" + weapon + " armor=" + armor +
            " rank=" + to_string(rank) + " score=0 coins=" +
            to_string(hunter.coins)};
}

vector<string> OperationEngine::hunt(const Args &args) {
    requireKeys(args, {"id", "monster", "tactic"});
    const string hunterId = parseId(args.at("id"));
    const string monsterId = parseId(args.at("monster"));
    const string tactic = literal(args.at("tactic"), {"strike", "trap", "ambush"});
    Hunter *hunter = registry_.findHunter(hunterId);
    if (hunter == nullptr) {
        throw ProtocolError{Status::NoHunter};
    }
    const Monster *monster = registry_.findMonster(monsterId);
    if (monster == nullptr) {
        throw ProtocolError{Status::NoMonster};
    }
    const i64 attack = attackPower(*hunter, tactic);
    const HuntOutcome outcome = huntRewards(*hunter, *monster, tactic);
    journal_.record(*hunter, "HUNT", outcome.scoreGain);
    hunter->score += outcome.scoreGain;
    hunter->coins += outcome.coinGain;
    hunter->hunts += 1;
    hunter->rank = rankAfterHunt(hunter->rank, hunter->hunts);
    const string verdict = outcome.won ? "WIN" : "LOSS";
    return {"HUNT " + hunterId + " " + verdict + " monster=" + monsterId +
            " attack=" + to_string(attack) + " threat=" +
            to_string(monster->threat) + " gain=" + to_string(outcome.scoreGain) +
            " score=" + to_string(hunter->score) + " coins=" +
            to_string(hunter->coins) + " hunts=" + to_string(hunter->hunts) +
            " rank=" + to_string(hunter->rank)};
}

vector<string> OperationEngine::craft(const Args &args) {
    requireKeys(args, {"id", "slot", "tier"});
    const string hunterId = parseId(args.at("id"));
    const string slot = literal(args.at("slot"), {"weapon", "armor"});
    const int tier = static_cast<int>(parseInteger(args.at("tier"), 1, 5));
    Hunter *hunter = registry_.findHunter(hunterId);
    if (hunter == nullptr) {
        throw ProtocolError{Status::NoHunter};
    }
    const int current =
        slot == "weapon" ? weaponTier(hunter->weapon) : armorTier(hunter->armor);
    if (tier <= current) {
        throw ProtocolError{Status::Tier};
    }
    const i64 cost = static_cast<i64>(tier - current) * 150;
    if (hunter->coins < cost) {
        throw ProtocolError{Status::Coins};
    }
    journal_.record(*hunter, "CRAFT");
    hunter->coins -= cost;
    if (slot == "weapon") {
        hunter->weapon = tierName("weapon", tier);
    } else {
        hunter->armor = tierName("armor", tier);
    }
    return {"CRAFT " + hunterId + " OK slot=" + slot + " tier=" + to_string(tier) +
            " cost=" + to_string(cost) + " coins=" + to_string(hunter->coins)};
}

vector<string> OperationEngine::replay(const Args &args) {
    requireKeys(args, {"id", "steps"});
    const string hunterId = parseId(args.at("id"));
    const int steps = static_cast<int>(parseInteger(args.at("steps"), 1, 1000));
    Hunter *hunter = registry_.findHunter(hunterId);
    if (hunter == nullptr) {
        throw ProtocolError{Status::NoHunter};
    }
    const RollbackInfo info = journal_.rollback(*hunter, steps);
    return {"ROLLBACK " + hunterId + " OK steps=" + to_string(info.actual) +
            " removed=" + to_string(info.removed) + " weapon=" + hunter->weapon +
            " armor=" + hunter->armor + " rank=" + to_string(hunter->rank) +
            " hunts=" + to_string(hunter->hunts) + " score=" +
            to_string(hunter->score) + " coins=" + to_string(hunter->coins)};
}
