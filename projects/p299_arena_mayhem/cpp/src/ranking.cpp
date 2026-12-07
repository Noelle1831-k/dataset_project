#include "app.hpp"

#include <map>

bool rankLess(const Fighter &a, const Fighter &b) {
    int sa = a.alive ? 0 : 1;
    int sb = b.alive ? 0 : 1;
    if (sa != sb) {
        return sa < sb;
    }
    if (a.kills != b.kills) {
        return a.kills > b.kills;
    }
    if (a.hp != b.hp) {
        return a.hp > b.hp;
    }
    return a.id < b.id;
}

std::vector<const Fighter *> topK(const std::vector<Fighter> &fighters, int limit) {
    std::vector<const Fighter *> ordered;
    for (std::size_t i = 0; i < fighters.size(); i += 1) {
        ordered.push_back(&fighters[i]);
    }
    std::sort(ordered.begin(), ordered.end(), [](const Fighter *a, const Fighter *b) {
        return rankLess(*a, *b);
    });
    std::vector<const Fighter *> out;
    for (std::size_t i = 0; i < ordered.size(); i += 1) {
        if (static_cast<int>(i) >= limit) {
            break;
        }
        out.push_back(ordered[i]);
    }
    return out;
}

std::string weaponLeader(const Arena &arena) {
    std::map<std::string, int> counts;
    std::vector<const Fighter *> living = arena.living();
    for (std::size_t i = 0; i < living.size(); i += 1) {
        std::string name = living[i]->weapon;
        counts[name] += 1;
    }
    std::string best = "NONE";
    int bestCount = 0;
    for (std::map<std::string, int>::const_iterator it = counts.begin(); it != counts.end(); ++it) {
        if (it->second > bestCount) {
            best = it->first;
            bestCount = it->second;
        }
    }
    return best;
}
