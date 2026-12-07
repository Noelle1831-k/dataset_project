#include "app.hpp"

#include <sstream>

std::vector<int> color_counts(const Game &game) {
    std::vector<int> counts(game.colors, 0);
    for (int row = 0; row < game.n; ++row) {
        for (int col = 0; col < game.n; ++col) {
            int value = game.board[row][col];
            if (value >= 0 && value < game.colors) {
                counts[value] += 1;
            }
        }
    }
    return counts;
}

int mean_color(const Game &game, const std::vector<int> &counts, int total) {
    if (total == 0) {
        return 0;
    }
    int weighted = 0;
    for (int color = 0; color < game.colors; ++color) {
        weighted += color * counts[color];
    }
    return weighted / total;
}

std::vector<std::string> report_stats(const Game &game) {
    std::vector<int> counts = color_counts(game);
    int total = game.n * game.n;
    int mean = mean_color(game, counts, total);
    std::vector<std::string> lines;
    std::ostringstream out;
    out << "STATS score=" << game.score << " cleared=" << game.cleared
        << " moves_used=" << game.moves_used << " total=" << total
        << " mean=" << mean;
    lines.push_back(out.str());
    for (int color = 0; color < game.colors; ++color) {
        lines.push_back("C " + std::to_string(color) + " " +
                        std::to_string(counts[color]));
    }
    return lines;
}
