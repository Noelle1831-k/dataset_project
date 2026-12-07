#include "app.hpp"

#include <algorithm>

static bool uidLessPtr(const Unit *left, const Unit *right) {
    return left->uid < right->uid;
}

std::vector<std::string> cmdList(Arena &arena,
                                 const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    if (!arena.initialized) {
        out.push_back("ERR NO_STATE");
        return out;
    }
    if (tokens.size() != 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    char team = tokens[1][0];
    if (tokens[1].size() != 1) {
        team = '?';
    }
    if (team >= 'a' && team <= 'z') {
        team = static_cast<char>(team - 32);
    }
    if (team != 'A' && team != 'B') {
        out.push_back("ERR ARG");
        return out;
    }
    std::vector<const Unit *> rows;
    for (std::size_t i = 0; i < arena.order.size(); i += 1) {
        const Unit &unit = arena.order[i];
        if (unit.team == team && isAliveUnit(unit)) {
            rows.push_back(&unit);
        }
    }
    std::sort(rows.begin(), rows.end(), uidLessPtr);
    out.push_back("OK LIST " + std::string(1, team) + " " + std::to_string(rows.size()));
    for (std::size_t i = 0; i < rows.size(); i += 1) {
        out.push_back(rows[i]->uid + " " + std::to_string(rows[i]->hp) + " "
                      + std::to_string(rows[i]->atk) + " " + std::to_string(rows[i]->kills));
    }
    return out;
}

std::vector<std::string> cmdState(Arena &arena,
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
    out.push_back("OK STATE " + std::to_string(arena.order.size()));
    for (std::size_t i = 0; i < arena.order.size(); i += 1) {
        const Unit &unit = arena.order[i];
        std::string status = "DEAD";
        if (isAliveUnit(unit)) {
            status = "ALIVE";
        }
        out.push_back(unit.uid + " " + std::string(1, unit.team) + " "
                      + std::to_string(unit.hp) + " " + std::to_string(unit.maxHp) + " "
                      + std::to_string(unit.atk) + " " + std::to_string(unit.kills)
                      + " " + status);
    }
    return out;
}
