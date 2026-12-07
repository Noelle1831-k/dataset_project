#include "app.hpp"

#include <string>

std::string initialize(Game &game, const std::vector<std::string> &tokens) {
    if (tokens.size() != 4) {
        return "ERR ARG";
    }
    int energy = 0;
    int ammo = 0;
    int capacity = 0;
    if (!parseInteger(tokens[1], 0, 10000, energy) ||
        !parseInteger(tokens[2], 0, 10000, ammo) ||
        !parseInteger(tokens[3], 1, 50, capacity)) {
        return "ERR ARG";
    }
    game.reset(energy, ammo, capacity);
    return "OK INIT base=100 energy=" + std::to_string(energy) +
           " ammo=" + std::to_string(ammo) +
           " capacity=" + std::to_string(capacity);
}

std::string deploy(Game &game, const std::vector<std::string> &tokens) {
    if (tokens.size() != 6) {
        return "ERR ARG";
    }
    const std::string &ident = tokens[1];
    if (!validId(ident)) {
        return "ERR ID";
    }
    int lane = 0;
    int distance = 0;
    int hp = 0;
    int threat = 0;
    if (!parseInteger(tokens[2], 0, 7, lane) ||
        !parseInteger(tokens[3], 1, 100, distance) ||
        !parseInteger(tokens[4], 1, 500, hp) ||
        !parseInteger(tokens[5], 1, 100, threat)) {
        return "ERR ARG";
    }
    if (game.over) {
        return "ERR OVER";
    }
    if (activeCount(game) >= static_cast<std::size_t>(game.capacity)) {
        return "ERR CAP";
    }
    if (game.find(ident) != nullptr) {
        return "ERR DUP";
    }
    int speed = 1 + threat / 20;
    if (speed > 5) {
        speed = 5;
    }
    game.add(Alien(ident, lane, distance, hp, threat, speed));
    return "OK DEPLOY " + ident + " " + std::to_string(activeCount(game));
}

std::string fire(Game &game, const std::vector<std::string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR ARG";
    }
    const std::string &ident = tokens[1];
    if (!validId(ident)) {
        return "ERR ID";
    }
    int power = 0;
    if (!parsePower(tokens[2], power)) {
        return "ERR ARG";
    }
    if (game.over) {
        return "ERR OVER";
    }
    Alien *alien = game.find(ident);
    if (alien == nullptr) {
        return "ERR NOID";
    }
    if (game.ammo <= 0) {
        return "ERR AMMO";
    }
    if (game.energy < power) {
        return "ERR ENERGY";
    }
    game.ammo -= 1;
    game.energy -= power;
    if (power >= alien->hp) {
        int gain = alien->threat * 10 + (100 - alien->distance);
        game.score += gain;
        game.kills += 1;
        game.remove(ident);
        return "OK FIRE " + ident + " KILL " + std::to_string(gain);
    }
    alien->hp -= power;
    return "OK FIRE " + ident + " HIT " + std::to_string(alien->hp);
}

std::string advance(Game &game, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARG";
    }
    int ticks = 0;
    if (!parseInteger(tokens[1], 1, 10, ticks)) {
        return "ERR ARG";
    }
    if (game.over) {
        return "ERR OVER";
    }
    int breachesNow = 0;
    int tick = 0;
    while (tick < ticks) {
        tick += 1;
        std::size_t index = 0;
        while (index < game.aliens.size()) {
            Alien &alien = game.aliens[index];
            alien.distance -= alien.speed;
            if (alien.distance <= 0) {
                game.base -= alien.threat;
                if (game.base < 0) {
                    game.base = 0;
                }
                game.breaches += 1;
                breachesNow += 1;
                game.aliens.erase(game.aliens.begin() +
                                  static_cast<std::ptrdiff_t>(index));
            } else {
                index += 1;
            }
        }
        if (game.base == 0) {
            game.over = true;
            break;
        }
    }
    return "OK ADVANCE breaches=" + std::to_string(breachesNow) +
           " active=" + std::to_string(activeCount(game)) +
           " base=" + std::to_string(game.base);
}
