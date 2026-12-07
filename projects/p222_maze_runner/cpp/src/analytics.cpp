#include "app.hpp"

int averageTicks(const Game &game) {
    if (game.level < 1) {
        return 0;
    }
    return game.totTicks / game.level;
}

int starsLeft(const Game &game) {
    return game.countStars();
}

std::string formatStats(const Game &game) {
    return "STATS " + std::to_string(game.level) + " " + std::to_string(game.score) + " " +
           std::to_string(game.totTicks) + " " + std::to_string(game.totMoves) + " " +
           std::to_string(game.totBlocked) + " " + std::to_string(game.totStars) + " " +
           std::to_string(starsLeft(game)) + " " + std::to_string(averageTicks(game));
}

std::string cmdStats(const Game &game, const Tokens &tokens) {
    if (!tokens.empty()) {
        return "ERR ARGS";
    }
    return formatStats(game);
}
