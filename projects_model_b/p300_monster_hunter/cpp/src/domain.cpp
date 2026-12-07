#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
const vector<string> WEAPON_NAMES = {"bone", "iron", "steel", "crystal", "dragon"};
const vector<string> ARMOR_NAMES = {"leather", "chain", "plate", "rune", "mythic"};
const vector<string> TACTIC_NAMES = {"strike", "trap", "ambush"};
const vector<int> TACTIC_BONUS = {8, 14, 20};
const vector<Monster> MONSTERS = {
    {"M001", "forest", 40, 180},   {"M002", "forest", 75, 340},
    {"M003", "desert", 110, 520},  {"M004", "desert", 160, 760},
    {"M005", "volcano", 210, 1050}, {"M006", "volcano", 270, 1400},
};
}  // namespace

const vector<Monster> &engine::monsterCatalog() {
    return MONSTERS;
}

int engine::weaponTier(const string &name) {
    for (size_t index = 0; index < WEAPON_NAMES.size(); ++index) {
        if (name == WEAPON_NAMES[index]) {
            return static_cast<int>(index) + 1;
        }
    }
    return 0;
}

int engine::armorTier(const string &name) {
    for (size_t index = 0; index < ARMOR_NAMES.size(); ++index) {
        if (name == ARMOR_NAMES[index]) {
            return static_cast<int>(index) + 1;
        }
    }
    return 0;
}

int engine::tacticBonus(const string &name) {
    for (size_t index = 0; index < TACTIC_NAMES.size(); ++index) {
        if (name == TACTIC_NAMES[index]) {
            return TACTIC_BONUS[index];
        }
    }
    return 0;
}

string engine::tierName(const string &slot, int tier) {
    const vector<string> &names = slot == "weapon" ? WEAPON_NAMES : ARMOR_NAMES;
    if (tier >= 1 && tier <= static_cast<int>(names.size())) {
        return names[static_cast<size_t>(tier - 1)];
    }
    return "unknown";
}

i64 engine::attackPower(const Hunter &hunter, const string &tactic) {
    return 25 + static_cast<i64>(weaponTier(hunter.weapon)) * 14 +
           static_cast<i64>(armorTier(hunter.armor)) * 7 +
           static_cast<i64>(hunter.rank) * 10 + tacticBonus(tactic);
}

HuntOutcome engine::huntRewards(const Hunter &hunter, const Monster &monster,
                                const string &tactic) {
    HuntOutcome outcome;
    if (attackPower(hunter, tactic) >= monster.threat) {
        outcome.won = true;
        outcome.scoreGain = monster.reward;
        outcome.coinGain = monster.reward / 2;
    } else {
        outcome.won = false;
        outcome.scoreGain = monster.threat / 10;
        outcome.coinGain = monster.threat / 20;
    }
    return outcome;
}

int engine::rankAfterHunt(int currentRank, int hunts) {
    if (hunts % 3 != 0) {
        return currentRank;
    }
    return currentRank < 5 ? currentRank + 1 : 5;
}

Hunter engine::makeHunter(const string &id, const string &weapon,
                          const string &armor, int rank) {
    Hunter hunter;
    hunter.id = id;
    hunter.weapon = weapon;
    hunter.armor = armor;
    hunter.rank = rank;
    hunter.hunts = 0;
    hunter.score = 0;
    hunter.coins = 300;
    return hunter;
}
