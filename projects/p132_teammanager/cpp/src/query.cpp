#include "app.hpp"

#include <algorithm>

std::string renderPlayer(const Player& player) {
    return "PLAYER " + player.id + " " + player.role + " " +
           std::to_string(player.skill) + " " + std::to_string(player.fatigue) +
           " " + std::to_string(player.salary) + " " +
           std::to_string(playerPower(player));
}

std::vector<std::string> listing(const std::vector<Player>& players) {
    std::vector<Player> arr = players;
    std::sort(arr.begin(), arr.end(), [](const Player& left, const Player& right) {
        return left.id < right.id;
    });
    std::vector<std::string> lines;
    for (std::size_t i = 0; i < arr.size(); i += 1) {
        lines.push_back(renderPlayer(arr[i]));
    }
    lines.push_back("END " + std::to_string(players.size()));
    return lines;
}

std::vector<std::string> cmdQuery(TeamState& state, const std::vector<std::string>& tokens) {
    if (tokens.size() == 2 && tokens[1] == "all") {
        return listing(state.players);
    }
    if (tokens.size() == 3 && tokens[1] == "role") {
        std::string role;
        if (!parseRole(tokens[2], role)) {
            return {"ERR ARG"};
        }
        std::vector<Player> picked;
        for (std::size_t i = 0; i < state.players.size(); i += 1) {
            if (state.players[i].role == role) {
                picked.push_back(state.players[i]);
            }
        }
        return listing(picked);
    }
    if (tokens.size() == 3 && tokens[1] == "min") {
        int floor = 0;
        if (!parseArg(tokens[2], 0, 99, floor)) {
            return {"ERR ARG"};
        }
        std::vector<Player> picked;
        for (std::size_t i = 0; i < state.players.size(); i += 1) {
            if (state.players[i].skill >= floor) {
                picked.push_back(state.players[i]);
            }
        }
        return listing(picked);
    }
    if (tokens.size() == 3 && tokens[1] == "top") {
        int limit = 0;
        if (!parseArg(tokens[2], 1, 30, limit)) {
            return {"ERR ARG"};
        }
        return rankingView(state, limit);
    }
    return {"ERR ARG"};
}

std::vector<std::string> cmdState(TeamState& state, const std::vector<std::string>& tokens) {
    if (!arity(tokens, 1)) {
        return {"ERR ARG"};
    }
    int used = static_cast<int>(state.players.size());
    std::vector<std::string> lines;
    lines.push_back("STATE tick=" + std::to_string(state.tick) +
                    " budget=" + std::to_string(state.budget) +
                    " roster=" + std::to_string(used) + "/" +
                    std::to_string(state.rosterLimit) +
                    " points=" + std::to_string(state.points));
    lines.push_back("STATE record w=" + std::to_string(state.wins) +
                    " d=" + std::to_string(state.draws) +
                    " l=" + std::to_string(state.losses) +
                    " matches=" + std::to_string(state.matches));
    std::vector<std::string> body = listing(state.players);
    for (std::size_t i = 0; i < body.size(); i += 1) {
        lines.push_back(body[i]);
    }
    return lines;
}
