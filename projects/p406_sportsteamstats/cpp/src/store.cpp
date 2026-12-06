#include "app.hpp"

Game::Game() : gid(0), team(""), goals(0), assists(0), shots(0), possession(0) {
}

Game::Game(int id, const std::string& name, long long g, long long a,
           long long s, long long p)
    : gid(id), team(name), goals(g), assists(a), shots(s), possession(p) {
}

long long Game::points() const {
    return goals * 3;
}

Game Game::clone() const {
    return Game(gid, team, goals, assists, shots, possession);
}

Store::Store() : capacity(4096) {
}

Game* Store::find(int gid) {
    std::map<int, Game>::iterator it = games.find(gid);
    if (it == games.end()) {
        return NULL;
    }
    return &it->second;
}

bool Store::has(int gid) const {
    return games.find(gid) != games.end();
}

bool Store::insert(const Game& game) {
    if (games.size() >= capacity) {
        return false;
    }
    games[game.gid] = game.clone();
    order.push_back(game.gid);
    return true;
}

bool Store::remove(int gid, Game& out) {
    std::map<int, Game>::iterator it = games.find(gid);
    if (it == games.end()) {
        return false;
    }
    out = it->second.clone();
    games.erase(it);
    std::vector<int> trimmed;
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (order[i] != gid) {
            trimmed.push_back(order[i]);
        }
    }
    order = trimmed;
    return true;
}

bool Store::replace(const Game& game) {
    if (games.find(game.gid) == games.end()) {
        return false;
    }
    games[game.gid] = game.clone();
    return true;
}

std::size_t Store::size() const {
    return games.size();
}

std::vector<Game> Store::all() const {
    std::vector<Game> rows;
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::map<int, Game>::const_iterator it = games.find(order[i]);
        if (it != games.end()) {
            rows.push_back(it->second.clone());
        }
    }
    return rows;
}

std::vector<std::string> Store::teams() const {
    std::vector<std::string> names;
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::map<int, Game>::const_iterator it = games.find(order[i]);
        if (it == games.end()) {
            continue;
        }
        bool seen = false;
        for (std::size_t j = 0; j < names.size(); ++j) {
            if (names[j] == it->second.team) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            names.push_back(it->second.team);
        }
    }
    return names;
}

std::vector<Game> Store::byTeam(const std::string& team) const {
    std::vector<Game> rows;
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::map<int, Game>::const_iterator it = games.find(order[i]);
        if (it != games.end() && it->second.team == team) {
            rows.push_back(it->second.clone());
        }
    }
    return rows;
}
