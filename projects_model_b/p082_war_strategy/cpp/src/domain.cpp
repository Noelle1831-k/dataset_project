#include "common.hpp"

using namespace std;

namespace engine {

bool terrainExists(const string &terrain) {
    return TERRAIN_NAMES.find(terrain) != TERRAIN_NAMES.end();
}

i64 defenseBp(const string &terrain) {
    if (terrain == "hills") {
        return 12500;
    }
    if (terrain == "forest") {
        return 11500;
    }
    if (terrain == "coast") {
        return 10500;
    }
    return 10000;
}

i64 trainCost(const string &terrain) {
    if (terrain == "hills") {
        return 7;
    }
    if (terrain == "forest" || terrain == "coast") {
        return 6;
    }
    return 5;
}

i64 combatDefense(const Territory &territory) {
    return territory.defense + territory.troops * 100
        + territory.fort * 2000 + territory.develop * 500;
}

Territory buildTerritory(const map<string, string> &args) {
    const set<string> allowed = {
        "id", "owner", "terrain", "income", "troops", "defense", "fort",
        "develop", "gold",
    };
    allowOnly(args, allowed);
    Territory territory;
    territory.id = textArg(args, "id");
    territory.owner = textArg(args, "owner");
    const auto terrain = args.find("terrain");
    if (terrain == args.end() || !terrainExists(terrain->second)) {
        fail(Status::BadArg, "terrain");
    }
    territory.terrain = terrain->second;
    territory.income = optionalInt(args, "income", 100, 0, 10000);
    territory.troops = optionalInt(args, "troops", 100, 0, 1000000);
    territory.defense = optionalInt(args, "defense", 50, 0, 1000000);
    territory.fort = optionalInt(args, "fort", 0, 0, 5);
    territory.develop = optionalInt(args, "develop", 0, 0, 5);
    territory.gold = optionalInt(args, "gold", 1000, 0, MAX_GOLD);
    return territory;
}

}  // namespace engine
