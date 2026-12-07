#include "common.hpp"

#include <algorithm>

namespace engine {

bool matches(const Player& player, const std::string& team,
             const std::string& status) {
    if (team != "all" && player.team != team) {
        return false;
    }
    if (status == "active" && player.status != Status::Active) {
        return false;
    }
    if (status == "down" && player.status != Status::Down) {
        return false;
    }
    return true;
}

bool sort_key_less(const Player& left, const Player& right,
                   const std::string& mode) {
    if (mode == "wins") {
        if (left.wins != right.wins) {
            return left.wins > right.wins;
        }
        if (left.score() != right.score()) {
            return left.score() > right.score();
        }
        if (left.damage != right.damage) {
            return left.damage > right.damage;
        }
        return left.pid < right.pid;
    }
    if (mode == "damage") {
        if (left.damage != right.damage) {
            return left.damage > right.damage;
        }
        if (left.score() != right.score()) {
            return left.score() > right.score();
        }
        if (left.wins != right.wins) {
            return left.wins > right.wins;
        }
        return left.pid < right.pid;
    }
    if (mode == "id") {
        return left.pid < right.pid;
    }
    if (left.score() != right.score()) {
        return left.score() > right.score();
    }
    if (left.wins != right.wins) {
        return left.wins > right.wins;
    }
    if (left.damage != right.damage) {
        return left.damage > right.damage;
    }
    return left.pid < right.pid;
}

std::vector<const Player*> rank_players(const std::vector<Player>& players,
                                        const std::string& team,
                                        const std::string& status,
                                        const std::string& mode, int limit) {
    std::vector<const Player*> eligible;
    for (const Player& player : players) {
        if (matches(player, team, status)) {
            eligible.push_back(&player);
        }
    }

    std::stable_sort(eligible.begin(), eligible.end(),
                     [&mode](const Player* left, const Player* right) {
                         return sort_key_less(*left, *right, mode);
                     });
    if (eligible.size() > static_cast<std::size_t>(limit)) {
        eligible.resize(static_cast<std::size_t>(limit));
    }
    return eligible;
}

}  // namespace engine
