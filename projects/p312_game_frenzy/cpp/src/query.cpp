#include "app.hpp"

#include <algorithm>

static bool matches(const Fighter &fighter, const std::string &mode,
                    long long low, long long high) {
    if (mode == "alive") {
        return fighter.alive;
    }
    if (mode == "dead") {
        return !fighter.alive;
    }
    if (mode == "hp") {
        return fighter.hp >= low && fighter.hp <= high;
    }
    return true;
}

bool queryKnownMode(const std::string &mode) {
    return mode == "all" || mode == "alive" || mode == "dead" || mode == "hp";
}

static std::vector<std::string> collect(const World &world, const std::string &mode,
                                        long long low, long long high) {
    std::vector<std::string> hits;
    for (std::size_t index = 0; index < world.fighters.size(); index += 1) {
        const Fighter &fighter = world.fighters[index];
        if (!matches(fighter, mode, low, high)) {
            continue;
        }
        hits.push_back(fighter.fid);
    }
    std::sort(hits.begin(), hits.end());
    return hits;
}

std::string queryScan(World &world, const std::string &mode, long long low, long long high) {
    std::vector<std::string> ids = collect(world, mode, low, high);
    if (ids.empty()) {
        return "OK QUERY 0";
    }
    std::string result = "OK QUERY " + std::to_string(ids.size());
    for (std::size_t index = 0; index < ids.size(); index += 1) {
        result += " " + ids[index];
    }
    return result;
}
