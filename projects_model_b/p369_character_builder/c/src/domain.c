#include "common.h"

const char *const RACE_NAMES[4] = {"HUMAN", "ELF", "DWARF", "ORC"};
const char *const CLASS_NAMES[4] = {"WARRIOR", "MAGE", "ROGUE", "CLERIC"};
const char *const STAT_NAMES[4] = {"STR", "AGI", "INT", "VIT"};
const char *const SLOT_NAMES[3] = {"WEAPON", "ARMOR", "TRINKET"};

static const int64_t RACE_BASE[4][4] = {
    {5, 5, 5, 5}, {3, 7, 7, 3}, {7, 3, 3, 7}, {8, 4, 2, 6}
};
static const int64_t CLASS_BONUS[4][4] = {
    {3, 0, 0, 1}, {0, 1, 5, 0}, {2, 2, 0, 0}, {0, 0, 2, 4}
};
static const char *const ITEM_NAMES[7] = {
    "SWORD", "BOW", "STAFF", "SHIELD", "ROBE", "CHARM", "AMULET"
};
static const int ITEM_SLOTS[7] = {0, 0, 0, 1, 1, 2, 2};
static const int ITEM_STATS[7] = {0, 1, 2, 3, 2, 1, 3};
static const int64_t ITEM_BONUSES[7] = {4, 3, 5, 3, 2, 2, 1};

static int find_name(const char *token, const char *const *choices, int count) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(token, choices[index]) == 0) return index;
    }
    return -1;
}

int dom_race_index(const char *token) { return find_name(token, RACE_NAMES, 4); }
int dom_class_index(const char *token) { return find_name(token, CLASS_NAMES, 4); }
int dom_stat_index(const char *token) { return find_name(token, STAT_NAMES, 4); }
int dom_slot_index(const char *token) { return find_name(token, SLOT_NAMES, 3); }

int dom_item_find(const char *name) { return find_name(name, ITEM_NAMES, 7); }
const char *dom_item_name(int item) {
    return (item >= 0 && item < 7) ? ITEM_NAMES[item] : "NONE";
}
int dom_item_slot(int item) { return (item >= 0 && item < 7) ? ITEM_SLOTS[item] : -1; }
int dom_item_stat(int item) { return (item >= 0 && item < 7) ? ITEM_STATS[item] : -1; }
int64_t dom_item_bonus(int item) {
    return (item >= 0 && item < 7) ? ITEM_BONUSES[item] : 0;
}

Character dom_build(const char *id, const char *name, int race, int klass) {
    Character character;
    memset(&character, 0, sizeof(character));
    snprintf(character.id, sizeof(character.id), "%s", id);
    snprintf(character.name, sizeof(character.name), "%s", name);
    character.race = race;
    character.klass = klass;
    character.level = 1;
    character.points = 3;
    for (int index = 0; index < 4; ++index) {
        character.stats[index] = RACE_BASE[race][index] + CLASS_BONUS[klass][index];
    }
    for (int slot = 0; slot < 3; ++slot) character.equipment[slot] = -1;
    return character;
}

int64_t dom_score(const Character *character) {
    const int64_t weights[4] = {8, 6, 7, 5};
    int64_t total = character->level * 100 + character->xp / 10;
    for (int index = 0; index < 4; ++index) {
        total += character->stats[index] * weights[index];
    }
    return total;
}

int64_t dom_apply_experience(Character *character, int64_t gain) {
    character->xp += gain;
    while (character->level < 20 && character->xp >= 100 * character->level) {
        character->xp -= 100 * character->level;
        character->level += 1;
        character->points += 2;
    }
    if (character->level >= 20 && character->xp > 10000) character->xp = 10000;
    return character->level;
}
