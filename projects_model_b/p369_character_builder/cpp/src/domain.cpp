#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

const char *const STAT_NAMES[4] = {"STR", "AGI", "INT", "VIT"};
const char *const SLOT_NAMES[3] = {"WEAPON", "ARMOR", "TRINKET"};
const char *const RACE_NAMES[4] = {"HUMAN", "ELF", "DWARF", "ORC"};
const char *const CLASS_NAMES[4] = {"WARRIOR", "MAGE", "ROGUE", "CLERIC"};

namespace {

const i64 RACE_BASE[4][4] = {
    {5, 5, 5, 5}, {3, 7, 7, 3}, {7, 3, 3, 7}, {8, 4, 2, 6},
};
const i64 CLASS_BONUS[4][4] = {
    {3, 0, 0, 1}, {0, 1, 5, 0}, {2, 2, 0, 0}, {0, 0, 2, 4},
};

int index_of(const string &token, const char *const *choices, int count) {
    for (int index = 0; index < count; ++index) {
        if (token == choices[index]) return index;
    }
    return -1;
}

} // namespace

bool dom_race(const string &token) { return index_of(token, RACE_NAMES, 4) >= 0; }
bool dom_class(const string &token) { return index_of(token, CLASS_NAMES, 4) >= 0; }
bool dom_stat(const string &token) { return index_of(token, STAT_NAMES, 4) >= 0; }
bool dom_slot(const string &token) { return index_of(token, SLOT_NAMES, 3) >= 0; }

Character dom_build(const string &id, const string &name, const string &race,
                    const string &klass) {
    Character character;
    character.id = id;
    character.name = name;
    character.race = race;
    character.klass = klass;
    int raceIndex = index_of(race, RACE_NAMES, 4);
    int classIndex = index_of(klass, CLASS_NAMES, 4);
    for (int index = 0; index < 4; ++index) {
        character.stats[STAT_NAMES[index]] =
            RACE_BASE[raceIndex][index] + CLASS_BONUS[classIndex][index];
    }
    for (const char *slot : SLOT_NAMES) character.equipment[slot] = "NONE";
    return character;
}

i64 Character::score() const {
    i64 total = level * 100 + xp / 10;
    int weights[4] = {8, 6, 7, 5};
    for (int index = 0; index < 4; ++index) {
        total += stats.at(STAT_NAMES[index]) * weights[index];
    }
    return total;
}

Character Character::clone() const { return *this; }

bool dom_item(const string &item, string &slot, string &stat, i64 &amount) {
    if (item == "SWORD") { slot = "WEAPON"; stat = "STR"; amount = 4; return true; }
    if (item == "BOW") { slot = "WEAPON"; stat = "AGI"; amount = 3; return true; }
    if (item == "STAFF") { slot = "WEAPON"; stat = "INT"; amount = 5; return true; }
    if (item == "SHIELD") { slot = "ARMOR"; stat = "VIT"; amount = 3; return true; }
    if (item == "ROBE") { slot = "ARMOR"; stat = "INT"; amount = 2; return true; }
    if (item == "CHARM") { slot = "TRINKET"; stat = "AGI"; amount = 2; return true; }
    if (item == "AMULET") { slot = "TRINKET"; stat = "VIT"; amount = 1; return true; }
    return false;
}

i64 dom_apply_experience(Character &character, i64 gain) {
    character.xp += gain;
    while (character.level < 20 && character.xp >= 100 * character.level) {
        character.xp -= 100 * character.level;
        character.level += 1;
        character.points += 2;
    }
    if (character.level >= 20) character.xp = min<i64>(character.xp, 10000);
    return character.level;
}

} // namespace engine
