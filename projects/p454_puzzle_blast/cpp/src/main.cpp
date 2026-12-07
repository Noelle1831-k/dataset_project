#include "app.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>

using namespace std;

static vector<string> error_line(const string &code) {
    return {"ERR " + code};
}

static bool setup(const vector<string> &args, Game &game, vector<string> &lines) {
    vector<int> values;
    if (!parse_ints(args, 4, values)) {
        lines = error_line("INIT_ARGS");
        return false;
    }
    int n = values[0];
    int colors = values[1];
    int moves = values[2];
    int target = values[3];
    if (!in_range(n, 3, 9) || !in_range(colors, 3, 6)) {
        lines = error_line("INIT_ARGS");
        return false;
    }
    if (!in_range(moves, 1, 200) || !in_range(target, 1, 100000)) {
        lines = error_line("INIT_ARGS");
        return false;
    }
    create_game(game, n, colors, moves, target);
    ostringstream out;
    out << "OK INIT n=" << n << " colors=" << colors << " moves=" << moves
        << " target=" << target;
    lines = {out.str()};
    return true;
}

static vector<string> move_command(Game &game, const vector<string> &args) {
    vector<int> values;
    if (!parse_ints(args, 4, values)) {
        return error_line("ARGS");
    }
    Snapshot saved = snapshot_game(game);
    MoveInfo info;
    string err;
    if (!apply_move(game, values[0], values[1], values[2], values[3], info, err)) {
        return {err};
    }
    history_record(game, &saved);
    ostringstream out;
    out << "MOVE ok score=" << game.score << " moves=" << game.moves
        << " cleared=" << info.blocks << " combo=" << info.combo;
    vector<string> lines = {out.str()};
    if (info.level_up) {
        ostringstream level;
        level << "LEVEL level=" << game.level << " target=" << game.target
              << " moves=" << game.moves;
        lines.push_back(level.str());
    }
    if (game.game_over) {
        lines.push_back("OVER");
    }
    return lines;
}

static vector<string> state_command(const Game &game) {
    ostringstream out;
    out << "STATE level=" << game.level << " score=" << game.score
        << " moves=" << game.moves << " target=" << game.target
        << " colors=" << game.colors << " n=" << game.n
        << " combo=" << game.last_combo
        << " status=" << (game.game_over ? "OVER" : "PLAY");
    return {out.str()};
}

static vector<string> query_command(const Game &game, const vector<string> &args) {
    if (args.empty()) {
        return error_line("ARGS");
    }
    string kind = args[0];
    transform(kind.begin(), kind.end(), kind.begin(),
              [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
    vector<string> tail(args.begin() + 1, args.end());
    vector<int> values;
    if (kind == "ROW" || kind == "COL" || kind == "COUNT" || kind == "FIND") {
        if (!parse_ints(tail, 1, values)) {
            return error_line("ARGS");
        }
        int number = values[0];
        string line;
        if (kind == "ROW") {
            return query_row(game, number, line) ? vector<string>{line}
                                                   : error_line("BAD_CELL");
        }
        if (kind == "COL") {
            return query_col(game, number, line) ? vector<string>{line}
                                                   : error_line("BAD_CELL");
        }
        if (kind == "COUNT") {
            int total = count_color(game, number);
            if (total < 0) {
                return error_line("BAD_COLOR");
            }
            return {"COUNT " + to_string(number) + " " + to_string(total)};
        }
        vector<string> found;
        if (!find_color(game, number, found)) {
            return error_line("BAD_COLOR");
        }
        vector<string> lines = {
            "FIND " + to_string(number) + " " + to_string(found.size())
        };
        lines.insert(lines.end(), found.begin(), found.end());
        return lines;
    }
    if (kind == "CELL") {
        if (!parse_ints(tail, 2, values)) {
            return error_line("ARGS");
        }
        string line;
        return query_cell(game, values[0], values[1], line)
                   ? vector<string>{line}
                   : error_line("BAD_CELL");
    }
    return error_line("ARGS");
}

static vector<string> best_command(const Game &game, const vector<string> &args) {
    int limit = 0;
    if (!parse_best(args, limit)) {
        return error_line("ARGS");
    }
    vector<string> lines;
    best_moves(game, limit, lines);
    return lines;
}

int main() {
    string raw;
    bool has_game = false;
    Game game;
    while (getline(cin, raw)) {
        vector<string> parts = split_words(raw);
        if (parts.empty()) {
            continue;
        }
        string verb = parts[0];
        transform(verb.begin(), verb.end(), verb.begin(),
                  [](unsigned char ch) { return static_cast<char>(toupper(ch)); });
        if (verb == "QUIT") {
            break;
        }
        vector<string> args(parts.begin() + 1, parts.end());
        vector<string> lines;
        if (verb == "INIT") {
            Game candidate;
            vector<string> init_lines;
            if (setup(args, candidate, init_lines)) {
                game = candidate;
                has_game = true;
            }
            lines = init_lines;
        } else if (verb == "MOVE") {
            lines = has_game ? move_command(game, args) : error_line("NO_GAME");
        } else if (verb == "UNDO") {
            if (!has_game) {
                lines = error_line("NO_GAME");
            } else if (!args.empty()) {
                lines = error_line("ARGS");
            } else {
                Snapshot restored;
                if (!history_undo(game, restored)) {
                    lines = error_line("NO_UNDO");
                } else {
                    lines = {"UNDO ok score=" + to_string(restored.score) +
                             " moves=" + to_string(restored.moves)};
                }
            }
        } else if (verb == "STATE") {
            lines = has_game ? state_command(game) : error_line("NO_GAME");
        } else if (verb == "QUERY") {
            lines = has_game ? query_command(game, args) : error_line("NO_GAME");
        } else if (verb == "BEST") {
            lines = has_game ? best_command(game, args) : error_line("NO_GAME");
        } else if (verb == "STATS") {
            if (!has_game) {
                lines = error_line("NO_GAME");
            } else if (!args.empty()) {
                lines = error_line("ARGS");
            } else {
                lines = report_stats(game);
            }
        } else {
            lines = error_line("UNKNOWN");
        }
        for (const string &line : lines) {
            cout << line << "\n";
        }
    }
    return 0;
}
