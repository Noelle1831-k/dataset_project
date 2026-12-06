#include "app.hpp"

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

static string status_name(const Game &game) {
    if (!game.active) {
        return "IDLE";
    }
    return game.completed ? "COMPLETE" : "ACTIVE";
}

static string undo_line(Game &game) {
    if (!history_undo(game)) {
        return "ERR UNDO_EMPTY";
    }
    string status = status_name(game);
    ostringstream out;
    out << "OK UNDO level=" << game.level << " row=" << game.row << " col=" << game.col
        << " ticks=" << game.ticks << " moves=" << game.moves << " status=" << status;
    return out.str();
}

static vector<string> dispatch(Game &game, const string &name, const vector<string> &args) {
    if (name == "INIT") {
        return vector<string>{start_level(game, args[0])};
    }
    if (name == "MOVE") {
        return vector<string>{move_player(game, args[0])};
    }
    if (name == "UNDO") {
        return vector<string>{undo_line(game)};
    }
    if (name == "STATE") {
        return vector<string>{state_line(game)};
    }
    if (name == "MAP") {
        return map_region(game, args);
    }
    if (name == "RANK") {
        return rank_lines(game, args[0]);
    }
    if (name == "STATS") {
        return vector<string>{stats_line(game)};
    }
    return vector<string>();
}

int main(void) {
    Game game;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = split_line(line);
        if (tokens.empty()) {
            continue;
        }
        string name;
        string error;
        vector<string> args;
        parse_command(tokens, name, args, error);
        if (!error.empty()) {
            cout << "ERR " << error << "\n";
            continue;
        }
        if (name == "QUIT") {
            break;
        }
        vector<string> outputs = dispatch(game, name, args);
        for (const string &output : outputs) {
            cout << output << "\n";
        }
    }
    return 0;
}
