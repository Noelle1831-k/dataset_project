#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::has(const string &player_id) const {
    return positions_.find(player_id) != positions_.end();
}

Player *Registry::find(const string &player_id) {
    auto it = positions_.find(player_id);
    if (it == positions_.end()) {
        return nullptr;
    }
    return &players_[it->second];
}

const Player *Registry::find(const string &player_id) const {
    auto it = positions_.find(player_id);
    if (it == positions_.end()) {
        return nullptr;
    }
    return &players_[it->second];
}

Player *Registry::add(const string &player_id, const string &game_code,
                      i64 skill_bp, Strategy strategy) {
    if (has(player_id)) {
        return nullptr;
    }
    Player player;
    player.player_id = player_id;
    player.game_code = game_code;
    player.skill_bp = skill_bp;
    player.strategy = strategy;
    positions_[player_id] = players_.size();
    players_.push_back(player);
    if (ledger_.find(game_code) == ledger_.end()) {
        ledger_[game_code] = vector<i64>();
    }
    return &players_.back();
}

bool Registry::remove(const string &player_id) {
    auto it = positions_.find(player_id);
    if (it == positions_.end()) {
        return false;
    }
    size_t position = it->second;
    if (position + 1 != players_.size()) {
        return false;
    }
    Player removed = players_.back();
    players_.pop_back();
    positions_.erase(it);
    auto bucket = ledger_.find(removed.game_code);
    if (removed.matches == 0 && bucket != ledger_.end() && bucket->second.empty()) {
        ledger_.erase(bucket);
    }
    return true;
}

vector<Player> Registry::players_for_game(const string &game_code) const {
    vector<Player> selected;
    for (const Player &player : players_) {
        if (player.game_code == game_code) {
            selected.push_back(player);
        }
    }
    sort(selected.begin(), selected.end(), [](const Player &left, const Player &right) {
        return left.player_id < right.player_id;
    });
    return selected;
}

void Registry::append_score(const string &game_code, i64 score) {
    ledger_[game_code].push_back(score);
}

i64 Registry::pop_score(const string &game_code) {
    auto it = ledger_.find(game_code);
    if (it == ledger_.end() || it->second.empty()) {
        return -1;
    }
    i64 score = it->second.back();
    it->second.pop_back();
    return score;
}

vector<i64> Registry::scores_for(const string &game_code) const {
    auto it = ledger_.find(game_code);
    if (it == ledger_.end()) {
        return vector<i64>();
    }
    return it->second;
}

size_t Registry::count() const {
    return players_.size();
}
