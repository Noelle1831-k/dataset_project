#include "app.hpp"

#include <string>

int count_cells(const Level &level, char wanted) {
    int total = 0;
    for (const std::string &row : level.grid) {
        for (char ch : row) {
            if (ch == wanted) {
                total += 1;
            }
        }
    }
    return total;
}

std::string state_line(const Level &level) {
    int stars_left = count_cells(level, '*');
    int traps_left = count_cells(level, 'T');
    std::string line = "STATE " + level.id + " " + level.status;
    line += " " + std::to_string(level.moves);
    line += " " + std::to_string(level.score);
    line += " " + std::to_string(level.stars);
    line += " " + std::to_string(level.traps);
    line += " " + std::to_string(level.px);
    line += " " + std::to_string(level.py);
    line += " " + std::to_string(stars_left);
    line += " " + std::to_string(traps_left);
    return line;
}
