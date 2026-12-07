#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::clear() {
    order_.clear();
    by_id_.clear();
}

size_t Registry::count() const {
    return order_.size();
}

Player* Registry::find(const string& player_id) {
    auto found = by_id_.find(player_id);
    return found == by_id_.end() ? nullptr : &found->second;
}

const Player* Registry::find(const string& player_id) const {
    auto found = by_id_.find(player_id);
    return found == by_id_.end() ? nullptr : &found->second;
}

bool Registry::add(const Player& player) {
    if (by_id_.find(player.id) != by_id_.end()) return false;
    order_.push_back(player.id);
    by_id_.emplace(player.id, player);
    return true;
}

optional<Player> Registry::remove(const string& player_id) {
    auto found = by_id_.find(player_id);
    if (found == by_id_.end()) return nullopt;
    Player removed = found->second;
    by_id_.erase(found);
    auto position = std::find(order_.begin(), order_.end(), player_id);
    if (position != order_.end()) order_.erase(position);
    return removed;
}

vector<Player> Registry::all() const {
    vector<Player> result;
    result.reserve(order_.size());
    for (const auto& player_id : order_) {
        auto found = by_id_.find(player_id);
        if (found != by_id_.end()) result.push_back(found->second);
    }
    return result;
}

vector<Player> Registry::snapshot() const {
    return all();
}

void Registry::restore(const vector<Player>& players) {
    clear();
    for (const auto& player : players) add(player);
}

i64 Registry::total_skill() const {
    i64 total = 0;
    for (const auto& player : all()) total += player.skill;
    return total;
}

map<string, i64> Registry::role_counts() const {
    map<string, i64> counts;
    for (const auto& player : all()) counts[player.role] += 1;
    return counts;
}
