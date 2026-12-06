#include "app.hpp"

#include <sstream>

using namespace std;

string state_line(const Game &game) {
    ostringstream out;
    if (!game.active) {
        out << "STATE level=0 row=0 col=0 moves=0 ticks=0 status=IDLE history=0 runs="
            << game.runs.size();
        return out.str();
    }
    const char *status = game.completed ? "COMPLETE" : "ACTIVE";
    out << "STATE level=" << game.level << " row=" << game.row << " col=" << game.col
        << " moves=" << game.moves << " ticks=" << game.ticks << " status=" << status
        << " history=" << history_depth(game) << " runs=" << game.runs.size();
    return out.str();
}

vector<string> map_region(Game &game, const vector<string> &args) {
    vector<string> lines;
    if (!game.active) {
        lines.push_back("ERR STATE");
        return lines;
    }
    long long values[4] = {0, 0, 0, 0};
    for (int index = 0; index < 4; ++index) {
        if (!parse_integer(args[index], values[index])) {
            lines.push_back("ERR ARG");
            return lines;
        }
    }
    const Maze &maze = game.levels[game.level - 1];
    if (values[0] < 0 || values[1] < 0 || values[2] >= maze.rows || values[3] >= maze.cols) {
        lines.push_back("ERR BOUNDS");
        return lines;
    }
    if (values[0] > values[2] || values[1] > values[3]) {
        lines.push_back("ERR BOUNDS");
        return lines;
    }
    int r1 = static_cast<int>(values[0]);
    int c1 = static_cast<int>(values[1]);
    int r2 = static_cast<int>(values[2]);
    int c2 = static_cast<int>(values[3]);
    for (int row = r1; row <= r2; ++row) {
        string strip;
        for (int col = c1; col <= c2; ++col) {
            strip.push_back(game.cell_char(row, col));
        }
        lines.push_back(strip);
    }
    return lines;
}
