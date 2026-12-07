#include "common.hpp"

using namespace std;
using namespace engine;

namespace engine {

bool Registry::has(const string &ident) const {
    return players.find(ident) != players.end();
}

Athlete *Registry::get(const string &ident) {
    auto found = players.find(ident);
    if (found == players.end()) return nullptr;
    return &found->second;
}

bool Registry::add(const Athlete &athlete) {
    if (players.find(athlete.ident) != players.end()) return false;
    players.emplace(athlete.ident, athlete);
    return true;
}

bool Registry::remove(const string &ident) {
    auto found = players.find(ident);
    if (found == players.end()) return false;
    players.erase(found);
    return true;
}

vector<Athlete> Registry::all() const {
    vector<Athlete> roster;
    roster.reserve(players.size());
    for (const auto &entry : players) roster.push_back(entry.second);
    return roster;
}

Snapshot Registry::snapshot() const {
    return Snapshot{budget, all()};
}

void Registry::restore(const Snapshot &snapshot) {
    budget = snapshot.budget;
    players.clear();
    for (const Athlete &athlete : snapshot.players) players.emplace(athlete.ident, athlete);
}

int Registry::size() const {
    return static_cast<int>(players.size());
}

}  // namespace engine
