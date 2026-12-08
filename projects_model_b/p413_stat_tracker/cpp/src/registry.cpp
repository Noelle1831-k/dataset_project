#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Player& player) {
    auto inserted = players_.emplace(player.pid, player);
    return inserted.second;
}

Player* Registry::get(const string& pid) {
    auto found = players_.find(pid);
    if (found == players_.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::remove(const string& pid) {
    return players_.erase(pid) > 0;
}

vector<Player*> Registry::allPlayers() {
    vector<Player*> result;
    result.reserve(players_.size());
    for (auto& item : players_) {
        result.push_back(&item.second);
    }
    return result;
}

int Registry::count() const {
    return static_cast<int>(players_.size());
}

Snapshot Registry::snapshot() const {
    Snapshot copy;
    copy.players.reserve(players_.size());
    for (const auto& item : players_) {
        copy.players.push_back(item.second);
    }
    return copy;
}

void Registry::restore(const Snapshot& snapshot) {
    players_.clear();
    for (const Player& player : snapshot.players) {
        players_.emplace(player.pid, player);
    }
}

}  // namespace engine
