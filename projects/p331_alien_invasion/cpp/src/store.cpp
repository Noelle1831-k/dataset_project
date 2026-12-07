#include "app.hpp"

#include <algorithm>

Alien::Alien(const std::string &id, int lane_value, int dist_value,
             int hp_value, int threat_value, int speed_value)
    : ident(id), lane(lane_value), distance(dist_value), hp(hp_value),
      threat(threat_value), speed(speed_value) {
}

Game::Game() {
    initialized = false;
    base = 100;
    energy = 0;
    ammo = 0;
    capacity = 0;
    kills = 0;
    breaches = 0;
    score = 0;
    over = false;
}

void Game::reset(int energy_value, int ammo_value, int capacity_value) {
    initialized = true;
    base = 100;
    energy = energy_value;
    ammo = ammo_value;
    capacity = capacity_value;
    aliens.clear();
    kills = 0;
    breaches = 0;
    score = 0;
    over = false;
}

Alien *Game::find(const std::string &ident) {
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        if (aliens[index].ident == ident) {
            return &aliens[index];
        }
    }
    return nullptr;
}

const Alien *Game::find(const std::string &ident) const {
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        if (aliens[index].ident == ident) {
            return &aliens[index];
        }
    }
    return nullptr;
}

void Game::add(const Alien &alien) {
    aliens.push_back(alien);
}

bool Game::remove(const std::string &ident) {
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        if (aliens[index].ident == ident) {
            aliens.erase(aliens.begin() + static_cast<long>(index));
            return true;
        }
    }
    return false;
}

std::size_t activeCount(const Game &game) {
    return game.aliens.size();
}

std::vector<const Alien *> findLane(const Game &game, int lane) {
    std::vector<const Alien *> selected;
    for (std::size_t index = 0; index < game.aliens.size(); ++index) {
        if (game.aliens[index].lane == lane) {
            selected.push_back(&game.aliens[index]);
        }
    }
    return selected;
}
