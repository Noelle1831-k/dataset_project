#include "app.hpp"

static std::string entityLine(const Entity &entity) {
    int alive = entity.alive ? 1 : 0;
    return "E " + entity.ident + " " + entity.name + " " + std::to_string(entity.hp) + " " +
           std::to_string(entity.atk) + " " + std::to_string(entity.tier) + " " +
           std::to_string(entity.guard) + " " + std::to_string(alive);
}

static bool matches(const Entity &entity, const std::string &mode,
                    const std::string &textArg, int intArg) {
    if (mode == "all") {
        return true;
    }
    if (mode == "alive") {
        return entity.alive;
    }
    if (mode == "tier") {
        return entity.tier == intArg;
    }
    if (mode == "hp") {
        return entity.hp >= intArg;
    }
    if (mode == "name") {
        if (entity.name.size() < textArg.size()) {
            return false;
        }
        return entity.name.compare(0, textArg.size(), textArg) == 0;
    }
    return false;
}

static bool byIdent(const Entity *left, const Entity *right) {
    return left->ident < right->ident;
}

std::vector<std::string> runQuery(World &world, const std::string &mode,
                                  const std::string &textArg, int intArg) {
    std::vector<Entity *> chosen;
    for (size_t i = 0; i < world.entities.size(); i += 1) {
        Entity &entity = world.entities[i];
        if (!entity.used) {
            continue;
        }
        if (matches(entity, mode, textArg, intArg)) {
            chosen.push_back(&entity);
        }
    }
    std::sort(chosen.begin(), chosen.end(), byIdent);
    std::vector<std::string> lines;
    lines.push_back("Q " + std::to_string(chosen.size()));
    for (size_t i = 0; i < chosen.size(); i += 1) {
        lines.push_back(entityLine(*chosen[i]));
    }
    return lines;
}
