#include "app.hpp"

#include <sstream>

using namespace std;

string start_level(Game &game, const string &token) {
    int level = 0;
    if (!parse_level(token, level)) {
        return "ERR ARG";
    }
    history_clear(game);
    history_push(game);
    game.level = level;
    game.active = true;
    game.completed = false;
    const Maze &maze = game.levels[level - 1];
    game.row = maze.start.first;
    game.col = maze.start.second;
    game.ticks = 0;
    game.moves = 0;
    ostringstream out;
    out << "OK INIT level=" << level << " rows=" << maze.rows << " cols=" << maze.cols
        << " start=1,1 exit=" << maze.exit_cell.first << "," << maze.exit_cell.second;
    return out.str();
}

string move_player(Game &game, const string &token) {
    string direction;
    if (!parse_direction(token, direction)) {
        return "ERR ARG";
    }
    if (!game.active) {
        return "ERR STATE";
    }
    if (game.completed) {
        return "ERR DONE";
    }
    history_push(game);
    game.ticks += 1;
    int dr = 0;
    int dc = 0;
    if (direction == "N") {
        dr = -1;
    } else if (direction == "S") {
        dr = 1;
    } else if (direction == "E") {
        dc = 1;
    } else {
        dc = -1;
    }
    int nr = game.row + dr;
    int nc = game.col + dc;
    const Maze &maze = game.levels[game.level - 1];
    if (nr < 0 || nr >= maze.rows || nc < 0 || nc >= maze.cols) {
        return "ERR BLOCKED";
    }
    if (maze.grid[nr][nc] == '#') {
        return "ERR BLOCKED";
    }
    game.row = nr;
    game.col = nc;
    game.moves += 1;
    string status;
    if (nr == maze.exit_cell.first && nc == maze.exit_cell.second) {
        game.completed = true;
        status = "COMPLETE";
        game.runs.push_back(Run(static_cast<int>(game.runs.size()) + 1, game.level,
                                game.ticks, game.moves));
    } else {
        status = "ACTIVE";
    }
    ostringstream out;
    out << "OK MOVE dir=" << direction << " row=" << game.row << " col=" << game.col
        << " ticks=" << game.ticks << " moves=" << game.moves << " status=" << status;
    return out.str();
}
