#include "common.hpp"

namespace engine {

Player* Registry::find(const std::string& pid) {
    for (Player& player : players) {
        if (player.pid == pid) {
            return &player;
        }
    }
    return nullptr;
}

const Player* Registry::find(const std::string& pid) const {
    for (const Player& player : players) {
        if (player.pid == pid) {
            return &player;
        }
    }
    return nullptr;
}

bool Registry::add(Player player) {
    if (find(player.pid) != nullptr) {
        return false;
    }
    players.push_back(std::move(player));
    return true;
}

bool Registry::remove(const std::string& pid) {
    for (std::size_t index = 0; index < players.size(); ++index) {
        if (players[index].pid == pid) {
            players.erase(players.begin() + static_cast<std::ptrdiff_t>(index));
            return true;
        }
    }
    return false;
}

std::vector<Player> Registry::snapshot() const {
    std::vector<Player> saved;
    saved.reserve(players.size());
    for (const Player& player : players) {
        saved.push_back(player.clone());
    }
    return saved;
}

void Registry::restore(const std::vector<Player>& saved) {
    players.clear();
    players.reserve(saved.size());
    for (const Player& player : saved) {
        players.push_back(player.clone());
    }
}

int Registry::active_count() const {
    int total = 0;
    for (const Player& player : players) {
        if (player.status == Status::Active) {
            ++total;
        }
    }
    return total;
}

int Registry::down_count() const {
    return static_cast<int>(players.size()) - active_count();
}

}  // namespace engine
