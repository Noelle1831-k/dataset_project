#include "common.hpp"

namespace engine {

void Registry::reset() {
    players_.clear();
    tick_ = 0;
}

bool Registry::add(const Player& player, std::string& error) {
    if (players_.count(player.pid) != 0) {
        error = "DUP_ID";
        return false;
    }
    players_[player.pid] = player;
    return true;
}

const Player* Registry::find(const std::string& pid) const {
    auto found = players_.find(pid);
    return found == players_.end() ? nullptr : &found->second;
}

Player* Registry::find(const std::string& pid) {
    auto found = players_.find(pid);
    return found == players_.end() ? nullptr : &found->second;
}

std::size_t Registry::count() const {
    return players_.size();
}

std::size_t Registry::alive_count() const {
    std::size_t total = 0;
    for (const auto& pair : players_) {
        if (is_alive(pair.second)) {
            ++total;
        }
    }
    return total;
}

i64 Registry::total_kos() const {
    i64 total = 0;
    for (const auto& pair : players_) {
        total += pair.second.kos;
    }
    return total;
}

std::vector<Player> Registry::ordered() const {
    std::vector<Player> entries;
    entries.reserve(players_.size());
    for (const auto& pair : players_) {
        entries.push_back(pair.second);
    }
    return entries;
}

Snapshot Registry::snapshot() const {
    Snapshot saved;
    saved.tick = tick_;
    saved.players = players_;
    return saved;
}

void Registry::restore(const Snapshot& snapshot) {
    tick_ = snapshot.tick;
    players_ = snapshot.players;
}

i64 Registry::tick() const {
    return tick_;
}

void Registry::advance(i64 amount) {
    tick_ += amount;
}

}  // namespace engine
