#include "app.hpp"

static bool byThreat(const Entity *left, const Entity *right) {
    int a = threatOf(*left);
    int b = threatOf(*right);
    if (a != b) {
        return a > b;
    }
    return left->ident < right->ident;
}

std::vector<Entity *> orderEntities(World &world) {
    std::vector<Entity *> chosen = aliveEntities(world);
    std::sort(chosen.begin(), chosen.end(), byThreat);
    return chosen;
}

std::vector<std::string> rank(World &world, int k) {
    std::vector<Entity *> chosen = orderEntities(world);
    int count = k;
    if (count > static_cast<int>(chosen.size())) {
        count = static_cast<int>(chosen.size());
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(count));
    for (int i = 0; i < count; i += 1) {
        Entity *entity = chosen[static_cast<size_t>(i)];
        lines.push_back("R " + std::to_string(i + 1) + " " + entity->ident + " " +
                        std::to_string(threatOf(*entity)));
    }
    return lines;
}

Entity *topEntity(World &world) {
    std::vector<Entity *> chosen = orderEntities(world);
    if (chosen.empty()) {
        return NULL;
    }
    return chosen[0];
}
