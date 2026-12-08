#include "common.hpp"

using namespace std;

namespace engine {
size_t GameRegistry::total() const { return games_.size(); }

bool GameRegistry::contains(const string& id) const { return games_.count(id) != 0; }

void GameRegistry::add(const Game& game) {
    if (games_.count(game.id) != 0) throw ProtocolError{"EXISTS", game.id};
    games_[game.id] = game;
}

Game GameRegistry::get(const string& id) const {
    auto found = games_.find(id);
    if (found == games_.end()) throw ProtocolError{"NOT_FOUND", id};
    return found->second;
}

void GameRegistry::replace(const Game& game) {
    if (games_.count(game.id) == 0) throw ProtocolError{"NOT_FOUND", game.id};
    games_[game.id] = game;
}

Game GameRegistry::remove(const string& id) {
    Game old = get(id);
    games_.erase(id);
    return old;
}

vector<Game> GameRegistry::all() const {
    vector<Game> games;
    for (const auto& entry : games_) games.push_back(entry.second);
    return games;
}

void GameRegistry::restore(const vector<Game>& games) {
    games_.clear();
    for (const Game& game : games) games_[game.id] = game;
}

size_t GameRegistry::theme_count() const {
    set<string> themes;
    for (const auto& entry : games_) {
        for (const string& theme : entry.second.themes) themes.insert(theme);
    }
    return themes.size();
}

int GameRegistry::max_complexity() const {
    int maximum = 0;
    for (const auto& entry : games_) maximum = max(maximum, entry.second.complexity);
    return maximum;
}
}
