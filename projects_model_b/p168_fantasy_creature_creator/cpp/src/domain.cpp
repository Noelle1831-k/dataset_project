#include "common.hpp"

using namespace std;
using namespace engine;

const map<string, SpeciesInfo> &engine::species_table() {
    static const map<string, SpeciesInfo> table = {
        {"dragon", {0, "head"}},
        {"sylph", {120, "wings"}},
        {"kraken", {200, "body"}},
        {"wyrm", {300, "tail"}},
        {"sprite", {90, "pattern"}},
    };
    return table;
}

bool engine::species_known(const string &name) {
    return species_table().find(name) != species_table().end();
}

bool engine::part_known(const string &part) {
    return part == "head" || part == "body" || part == "wings" || part == "tail";
}

i64 engine::part_tier(const Creature &creature, const string &part) {
    if (part == "head") {
        return creature.head;
    }
    if (part == "body") {
        return creature.body;
    }
    if (part == "wings") {
        return creature.wings;
    }
    return creature.tail;
}

void engine::raise_tier(Creature &creature, const string &part) {
    if (part == "head") {
        creature.head += 1;
    } else if (part == "body") {
        creature.body += 1;
    } else if (part == "wings") {
        creature.wings += 1;
    } else if (part == "tail") {
        creature.tail += 1;
    }
    creature.gen += 1;
}

Creature engine::clone_creature(const Creature &creature) {
    return creature;
}

i64 engine::symmetry_bp(const Creature &creature) {
    i64 penalty = 900 * labs(creature.head - creature.tail);
    penalty += 700 * labs(creature.body - creature.wings);
    return 10000 - min(static_cast<i64>(10000), penalty);
}

i64 engine::hue_bp(const Creature &creature) {
    i64 base = species_table().at(creature.species).base_hue;
    i64 distance = labs(creature.hue - base);
    distance = min(distance, 360 - distance);
    return 10000 - min(static_cast<i64>(10000), 25 * distance);
}

i64 engine::power(const Creature &creature) {
    const string &favored = species_table().at(creature.species).favored;
    i64 bonus = favored == "pattern" ? 3 * creature.pattern : 3 * part_tier(creature, favored);
    return 7 * creature.head + 5 * creature.body + 6 * creature.wings
        + 4 * creature.tail + 2 * creature.pattern
        + (creature.hue % 11) + bonus;
}

i64 engine::rarity(const Creature &creature) {
    i64 tiers = creature.head + creature.body + creature.wings + creature.tail;
    return 11 * tiers + 7 * creature.pattern + (creature.hue % 13) + 5 * creature.gen;
}

i64 engine::score_of(const Creature &creature) {
    return power(creature) * 100 + symmetry_bp(creature) / 10
        + hue_bp(creature) / 20 + rarity(creature);
}

string engine::describe(const Creature &creature) {
    string line = "CREATURE id=" + creature.cid + " name=" + creature.name
        + " species=" + creature.species
        + " score=" + to_string(score_of(creature))
        + " rarity=" + to_string(rarity(creature))
        + " gen=" + to_string(creature.gen)
        + " head=" + to_string(creature.head)
        + " body=" + to_string(creature.body)
        + " wings=" + to_string(creature.wings)
        + " tail=" + to_string(creature.tail)
        + " pattern=" + to_string(creature.pattern)
        + " hue=" + to_string(creature.hue);
    return line;
}
