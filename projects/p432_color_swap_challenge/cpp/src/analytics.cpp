#include "app.hpp"

#include <string>

std::string statusName(int code) {
    if (code == 0) {
        return "READY";
    }
    if (code == 1) {
        return "WON";
    }
    if (code == 2) {
        return "GAMEOVER";
    }
    return "UNKNOWN";
}

std::vector<std::string> stateLines(const Game &game) {
    std::vector<std::string> lines;
    lines.push_back("STATE " + std::to_string(game.w) + " " +
                    std::to_string(game.h) + " " + std::to_string(game.movesLeft) +
                    " " + std::to_string(game.score) + " " +
                    std::to_string(game.cleared) + " " +
                    std::to_string(game.target) + " " + statusName(game.status));
    for (int r = 0; r < game.h; r += 1) {
        std::string row = "ROW " + std::to_string(r);
        for (int c = 0; c < game.w; c += 1) {
            row += " " + std::to_string(getCell(game, r, c));
        }
        lines.push_back(row);
    }
    return lines;
}

std::vector<std::string> statsLines(const Game &game) {
    std::vector<int> counts = colorCounts(game);
    int top = topColor(counts);
    std::string colors;
    for (int i = 0; i < game.colors; i += 1) {
        if (i > 0) {
            colors += " ";
        }
        colors += std::to_string(i) + ":" + std::to_string(counts[static_cast<std::size_t>(i)]);
    }
    std::vector<std::string> lines;
    lines.push_back("STATS cells=" + std::to_string(game.w * game.h) +
                    " moves=" + std::to_string(game.movesLeft) +
                    " score=" + std::to_string(game.score) +
                    " cleared=" + std::to_string(game.cleared) +
                    " combo=" + std::to_string(game.combo) +
                    " max_combo=" + std::to_string(game.maxCombo) +
                    " target=" + std::to_string(game.target) +
                    " status=" + statusName(game.status));
    lines.push_back("COLORS " + colors);
    lines.push_back("TOP " + std::to_string(top) + " " +
                    std::to_string(counts[static_cast<std::size_t>(top)]));
    return lines;
}

std::string scanLine(const std::vector<Candidate> &candidates) {
    if (candidates.empty()) {
        return "SCAN 0 -1 -1 -1 -1 0";
    }
    Candidate best = bestSwap(candidates);
    return "SCAN " + std::to_string(candidates.size()) + " " +
           std::to_string(best.r1) + " " + std::to_string(best.c1) + " " +
           std::to_string(best.r2) + " " + std::to_string(best.c2) + " " +
           std::to_string(best.matches);
}
