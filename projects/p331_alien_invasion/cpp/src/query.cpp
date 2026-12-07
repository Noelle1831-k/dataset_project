#include "app.hpp"

#include <string>

std::string alienLine(const Alien &alien) {
    return "ALIEN " + alien.ident + " " + std::to_string(alien.lane) + " " +
           std::to_string(alien.distance) + " " + std::to_string(alien.hp) +
           " " + std::to_string(alien.threat) + " " +
           std::to_string(alien.speed);
}

std::string emit(const std::vector<const Alien *> &aliens) {
    std::string output;
    for (std::size_t index = 0; index < aliens.size(); ++index) {
        if (index > 0) {
            output += "\n";
        }
        output += alienLine(*aliens[index]);
    }
    if (!output.empty()) {
        output += "\n";
    }
    output += "END " + std::to_string(aliens.size());
    return output;
}

std::string query(const Game &game, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return "ERR ARG";
    }
    std::vector<std::string> modeToken(1, tokens[1]);
    std::string mode = commandName(modeToken);
    if (mode == "ALL") {
        if (tokens.size() != 2) {
            return "ERR ARG";
        }
        return emit(orderById(game.aliens));
    }
    if (mode == "TOP") {
        if (tokens.size() != 3) {
            return "ERR ARG";
        }
        int limit = 0;
        if (!parseInteger(tokens[2], 1, 50, limit)) {
            return "ERR ARG";
        }
        return emit(rankTop(game.aliens, limit));
    }
    if (mode == "LANE") {
        if (tokens.size() != 3) {
            return "ERR ARG";
        }
        int lane = 0;
        if (!parseInteger(tokens[2], 0, 7, lane)) {
            return "ERR ARG";
        }
        std::vector<const Alien *> picked;
        std::vector<const Alien *> ordered = orderById(game.aliens);
        for (std::size_t index = 0; index < ordered.size(); ++index) {
            if (ordered[index]->lane == lane) {
                picked.push_back(ordered[index]);
            }
        }
        return emit(picked);
    }
    if (mode == "RANGE") {
        if (tokens.size() != 4) {
            return "ERR ARG";
        }
        int low = 0;
        int high = 0;
        if (!parseInteger(tokens[2], 0, 100, low) ||
            !parseInteger(tokens[3], 0, 100, high) || low > high) {
            return "ERR ARG";
        }
        std::vector<const Alien *> picked;
        std::vector<const Alien *> ordered = orderById(game.aliens);
        for (std::size_t index = 0; index < ordered.size(); ++index) {
            int distance = ordered[index]->distance;
            if (distance >= low && distance <= high) {
                picked.push_back(ordered[index]);
            }
        }
        return emit(picked);
    }
    if (mode == "ID") {
        if (tokens.size() != 3) {
            return "ERR ARG";
        }
        const std::string &ident = tokens[2];
        if (!validId(ident)) {
            return "ERR ID";
        }
        const Alien *found = game.find(ident);
        std::vector<const Alien *> one;
        if (found != nullptr) {
            one.push_back(found);
        }
        return emit(one);
    }
    return "ERR ARG";
}
