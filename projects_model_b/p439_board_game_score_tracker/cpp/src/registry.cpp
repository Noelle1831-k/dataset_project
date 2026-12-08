#include "common.hpp"

using namespace std;

namespace engine {

bool Registry::add(const Player& player) {
    if (players.find(player.pid) != players.end()) {
        return false;
    }
    players.emplace(player.pid, player);
    games[player.game].push_back(player.pid);
    registered += 1;
    return true;
}

Player* Registry::get(i64 pid) {
    unordered_map<i64, Player>::iterator found = players.find(pid);
    if (found == players.end()) {
        return nullptr;
    }
    return &found->second;
}

bool Registry::remove(i64 pid, Player* out) {
    unordered_map<i64, Player>::iterator found = players.find(pid);
    if (found == players.end()) {
        return false;
    }
    if (out != nullptr) {
        *out = found->second;
    }
    string game = found->second.game;
    players.erase(found);
    map<string, vector<i64>>::iterator bucket = games.find(game);
    if (bucket != games.end()) {
        vector<i64>& ids = bucket->second;
        ids.erase(std::remove(ids.begin(), ids.end(), pid), ids.end());
        if (ids.empty()) {
            games.erase(bucket);
        }
    }
    removed += 1;
    return true;
}

bool Registry::restore(const JournalEntry& entry) {
    Player player = make_player(entry.pid, entry.name, entry.game);
    player.score = entry.score;
    player.plays = entry.plays;
    players[player.pid] = player;
    games[player.game].push_back(player.pid);
    rollbacks += 1;
    return valid_player(player);
}

vector<Player> Registry::game_players(const string& game) const {
    vector<Player> rows;
    map<string, vector<i64>>::const_iterator bucket = games.find(game);
    if (bucket == games.end()) {
        return rows;
    }
    for (i64 pid : bucket->second) {
        unordered_map<i64, Player>::const_iterator found = players.find(pid);
        if (found != players.end()) {
            rows.push_back(found->second);
        }
    }
    return rows;
}

i64 Registry::total() const {
    return static_cast<i64>(players.size());
}

bool Registry::has_game(const string& game) const {
    map<string, vector<i64>>::const_iterator bucket = games.find(game);
    return bucket != games.end() && !bucket->second.empty();
}

}  // namespace engine
