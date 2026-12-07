#include "app.hpp"

std::string cmdState(const Game &game, const Tokens &tokens) {
    if (!tokens.empty()) {
        return "ERR ARGS";
    }
    std::string completed = game.completed ? "1" : "0";
    return "STATE " + std::to_string(game.level) + " " + std::to_string(game.pr) + " " +
           std::to_string(game.pc) + " " + std::to_string(game.score) + " " +
           std::to_string(game.ticks) + " " + std::to_string(game.moves) + " " +
           std::to_string(game.stars) + " " + completed;
}

std::string cmdPath(const Game &game, const Tokens &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARGS";
    }
    int r = 0;
    int c = 0;
    if (!parseIntToken(tokens[0], r) || !parseIntToken(tokens[1], c)) {
        return "ERR ARGS";
    }
    if (r < 0 || c < 0 || r >= game.rows || c >= game.cols) {
        return "ERR RANGE";
    }
    std::vector<int> field = game.distances();
    int dist = field[game.index(r, c)];
    if (dist == UNREACHABLE) {
        return "NOPATH";
    }
    return "PATH " + std::to_string(dist);
}

std::vector<StarHit> reachableStars(const Game &game) {
    std::vector<int> field = game.distances();
    std::vector<StarHit> found;
    for (int r = 0; r < game.rows; r += 1) {
        for (int c = 0; c < game.cols; c += 1) {
            if (game.cell(r, c) != STAR) {
                continue;
            }
            int dist = field[game.index(r, c)];
            if (dist == UNREACHABLE) {
                continue;
            }
            StarHit hit;
            hit.dist = dist;
            hit.r = r;
            hit.c = c;
            found.push_back(hit);
        }
    }
    return found;
}
