#include "app.hpp"

int terrain_bonus(const std::string &name) {
    if (name == "MOUNTAIN") {
        return 5;
    } else if (name == "FOREST") {
        return 3;
    } else if (name == "COAST") {
        return 2;
    } else if (name == "PLAIN") {
        return 1;
    }
    return 0;
}

Game new_game(int scenario) {
    Game game;
    game.scenario = scenario;
    game.turn = 1;
    game.maxTurns = 20;
    game.regions = {
        {1, "Aegean", "PLAIN", "P1", 28, 8, 12, {2, 3}},
        {2, "Balkan", "FOREST", "P1", 21, 10, 10, {1, 3, 4}},
        {3, "Anatolia", "MOUNTAIN", "A1", 35, 16, 14, {1, 2, 4, 5}},
        {4, "Levant", "COAST", "A1", 24, 9, 11, {2, 3, 5, 6}},
        {5, "Mesopotamia", "PLAIN", "A2", 31, 7, 16, {3, 4, 6, 7}},
        {6, "Arabia", "FOREST", "A2", 18, 12, 9, {4, 5, 7}},
        {7, "Nile", "COAST", "P1", 26, 11, 13, {5, 6}}
    };
    int gold[3] = {240, 180, 160};
    if (scenario == 2) {
        gold[0] = 265;
        for (Region &region : game.regions) {
            region.troops += region.owner == "P1" ? 5 : 4;
        }
    } else if (scenario == 3) {
        gold[0] = 190;
        for (Region &region : game.regions) {
            region.income += 2;
            if (region.owner == "P1") {
                region.defense += 2;
            }
        }
    }
    const std::string owners[3] = {"P1", "A1", "A2"};
    for (int index = 0; index < 3; ++index) {
        game.factions.push_back({owners[index], gold[index], 0, 0, 0});
    }
    recount(game);
    return game;
}

Region *find_region(Game &game, int regionId) {
    for (Region &region : game.regions) {
        if (region.id == regionId) {
            return &region;
        }
    }
    return nullptr;
}

Faction *get_faction(Game &game, const std::string &name) {
    for (Faction &faction : game.factions) {
        if (faction.name == name) {
            return &faction;
        }
    }
    return nullptr;
}

std::vector<int> neighbor_ids(Game &game, int regionId) {
    Region *region = find_region(game, regionId);
    if (region == nullptr) {
        return {};
    }
    return region->neighbors;
}

void recount(Game &game) {
    for (Faction &faction : game.factions) {
        faction.territories = 0;
        faction.troops = 0;
        faction.income = 0;
    }
    for (const Region &region : game.regions) {
        Faction *faction = get_faction(game, region.owner);
        if (faction != nullptr) {
            faction->territories += 1;
            faction->troops += region.troops;
            faction->income += region.income;
        }
    }
}
