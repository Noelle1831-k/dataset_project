#include "app.hpp"

#include <algorithm>

int meanHp(const std::vector<Unit *> &units) {
    if (units.empty()) {
        return 0;
    }
    int total = 0;
    for (std::size_t i = 0; i < units.size(); i += 1) {
        total += units[i]->hp;
    }
    return total / static_cast<int>(units.size());
}

int medianHp(const std::vector<Unit *> &units) {
    if (units.empty()) {
        return 0;
    }
    std::vector<int> values;
    for (std::size_t i = 0; i < units.size(); i += 1) {
        values.push_back(units[i]->hp);
    }
    std::sort(values.begin(), values.end());
    int last = static_cast<int>(values.size()) - 1;
    return values[static_cast<std::size_t>(last / 2)];
}

std::string topKiller(const Arena &arena, int &kills) {
    const Unit *best = nullptr;
    for (std::size_t i = 0; i < arena.order.size(); i += 1) {
        const Unit &unit = arena.order[i];
        if (best == nullptr) {
            best = &unit;
        } else if (unit.kills > best->kills) {
            best = &unit;
        } else if (unit.kills == best->kills && unit.uid < best->uid) {
            best = &unit;
        }
    }
    if (best == nullptr) {
        kills = 0;
        return "-";
    }
    kills = best->kills;
    return best->uid;
}

std::string teamLine(const Arena &arena, char team) {
    int alive = 0;
    int hpTotal = 0;
    int atkTotal = 0;
    for (std::size_t i = 0; i < arena.order.size(); i += 1) {
        const Unit &unit = arena.order[i];
        if (unit.team == team && isAliveUnit(unit)) {
            alive += 1;
            hpTotal += unit.hp;
            atkTotal += unit.atk;
        }
    }
    return "TEAM " + std::string(1, team) + " " + std::to_string(alive) + " "
           + std::to_string(hpTotal) + " " + std::to_string(atkTotal);
}

std::vector<std::string> cmdStats(Arena &arena,
                                  const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!arena.initialized) {
        out.push_back("ERR NO_STATE");
        return out;
    }
    if (tokens.size() != 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::vector<Unit *> living;
    for (std::size_t i = 0; i < arena.order.size(); i += 1) {
        if (isAliveUnit(arena.order[i])) {
            living.push_back(&arena.order[i]);
        }
    }
    int eliminated = static_cast<int>(arena.order.size()) - static_cast<int>(living.size());
    int killerKills = 0;
    std::string killerId = topKiller(arena, killerKills);
    out.push_back("OK STATS " + std::to_string(living.size()) + " "
                  + std::to_string(eliminated) + " " + std::to_string(arena.damageTotal)
                  + " " + std::to_string(meanHp(living)) + " "
                  + std::to_string(medianHp(living)) + " " + killerId + " "
                  + std::to_string(killerKills));
    out.push_back(teamLine(arena, 'A'));
    out.push_back(teamLine(arena, 'B'));
    return out;
}
