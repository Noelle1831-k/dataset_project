#include "app.hpp"

int totalHp(World &world) {
    std::vector<Entity *> alive = aliveEntities(world);
    int total = 0;
    for (size_t i = 0; i < alive.size(); i += 1) {
        total += alive[i]->hp;
    }
    return total;
}

int averageHp(World &world) {
    std::vector<Entity *> alive = aliveEntities(world);
    if (alive.empty()) {
        return 0;
    }
    return totalHp(world) / static_cast<int>(alive.size());
}

std::vector<std::string> buildStats(World &world) {
    std::vector<Entity *> alive = aliveEntities(world);
    Entity *leader = topEntity(world);
    std::string leaderId = "none";
    if (leader != NULL) {
        leaderId = leader->ident;
    }
    std::string line = "STATS " + std::to_string(alive.size()) + " " +
                       std::to_string(world.defeated) + " " + std::to_string(totalHp(world)) + " " +
                       std::to_string(averageHp(world)) + " " + leaderId + " " +
                       std::to_string(world.damage) + " " + std::to_string(world.hits) + " " +
                       std::to_string(world.energy) + " " + std::to_string(world.score);
    std::vector<std::string> lines;
    lines.push_back(line);
    return lines;
}
