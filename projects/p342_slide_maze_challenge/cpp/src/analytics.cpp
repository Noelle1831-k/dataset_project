#include "app.hpp"

#include <string>

int trunc_div(int value, int divisor) {
    if (divisor <= 0) {
        return 0;
    }
    if (value >= 0) {
        return value / divisor;
    }
    return -((-value) / divisor);
}

std::string stats_line(Store &store) {
    int total = store_count(store);
    int solved = 0;
    int stars = 0;
    int traps = 0;
    int score_sum = 0;
    int moves_sum = 0;
    for (const Level &level : store.levels) {
        if (level.status == "SOLVED") {
            solved += 1;
        }
        stars += level.stars;
        traps += level.traps;
        score_sum += level.score;
        moves_sum += level.moves;
    }
    std::string best = "-";
    if (total > 0) {
        best = ordered_levels(store)[0]->id;
    }
    std::string line = "STATS levels=" + std::to_string(total);
    line += " solved=" + std::to_string(solved);
    line += " playing=" + std::to_string(total - solved);
    line += " stars=" + std::to_string(stars);
    line += " traps=" + std::to_string(traps);
    line += " score_sum=" + std::to_string(score_sum);
    line += " moves_sum=" + std::to_string(moves_sum);
    line += " avg_score=" + std::to_string(trunc_div(score_sum, total));
    line += " avg_moves=" + std::to_string(trunc_div(moves_sum, total));
    line += " best=" + best;
    return line;
}
