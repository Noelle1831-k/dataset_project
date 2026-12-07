#include "common.hpp"
#include <algorithm>
using namespace std;
using namespace engine;

namespace engine {

const unordered_map<string, PlanetInfo> &planetTable() {
    static const unordered_map<string, PlanetInfo> table = {
        {"luna", {5, 2}}, {"mars", {10, 3}}, {"europa", {15, 4}}};
    return table;
}

const PlanetInfo *planetInfo(const string &name) {
    auto it = planetTable().find(name);
    return it == planetTable().end() ? nullptr : &it->second;
}

const unordered_map<string, StructureInfo> &structureTable() {
    static const unordered_map<string, StructureInfo> table = {
        {"habitat", {50, 10}}, {"farm", {40, 10}}, {"extractor", {60, 15}},
        {"lab", {70, 20}}, {"solar", {30, 5}}};
    return table;
}

const StructureInfo *structureInfo(const string &kind) {
    auto it = structureTable().find(kind);
    return it == structureTable().end() ? nullptr : &it->second;
}

Colony createColony(const string &id, const string &planet) {
    Colony colony;
    colony.id = id;
    colony.planet = planet;
    return colony;
}

i64 structureLevel(const Colony &colony, const string &kind) {
    for (const Structure &entry : colony.structures) {
        if (entry.type == kind) {
            return entry.level;
        }
    }
    return 0;
}

i64 colonyCapacity(const Colony &colony) {
    return 80 + structureLevel(colony, "habitat") * 50;
}

i64 colonyScore(const Colony &colony) {
    i64 levels = 0;
    for (const Structure &entry : colony.structures) {
        levels += entry.level;
    }
    const PlanetInfo *info = planetInfo(colony.planet);
    i64 bonus = info == nullptr ? 0 : info->bonus;
    return colony.pop * 5 + colony.credits / 10 + colony.minerals / 4
        + colony.food / 5 + colony.oxygen / 5 + colony.research * 3
        + levels * 20 + bonus;
}

bool invariantsHold(const Colony &colony) {
    i64 lowest = min({colony.pop, colony.credits, colony.minerals,
                      colony.food, colony.oxygen, colony.research});
    if (lowest < 0) {
        return false;
    }
    for (const Structure &entry : colony.structures) {
        if (entry.level <= 0 || entry.level > 5) {
            return false;
        }
    }
    return true;
}

} // namespace engine
