#include "app.hpp"
using namespace std;

static const char *COMMANDS[] = {"INIT", "RECRUIT", "DEVELOP", "ATTACK", "MOVE", "UNDO",
                                 "STEP", "STATE", "QUERY", "RANK", "STATS", "SCORE", "QUIT"};
static const int COMMAND_COUNT = 13;

static bool is_command(const string &name) {
    for (int index = 0; index < COMMAND_COUNT; index += 1) {
        if (name == COMMANDS[index]) {
            return true;
        }
    }
    return false;
}

static bool build_init(const vector<string> &tokens, Game &game, string &line) {
    vector<int> values;
    string code;
    if (!arg_numbers(tokens, 2, values, code)) {
        line = error_line(code);
        return false;
    }
    if (values[0] < 1 || values[0] > 64) {
        line = error_line("BAD_TERRITORY");
        return false;
    }
    if (values[1] < 0 || values[1] > 1000000) {
        line = error_line("BAD_GOLD");
        return false;
    }
    game = init_game(values[0], values[1]);
    clear(game);
    line = ok_line("INIT " + to_string(values[0]) + " " + to_string(values[1]));
    return true;
}

static int arg_count(const string &name) {
    if (name == "RECRUIT") {
        return 2;
    }
    if (name == "ATTACK" || name == "MOVE") {
        return 3;
    }
    return 1;
}

static void emit(const string &text) {
    cout << text << "\n";
}

static void emit_lines(const vector<string> &lines) {
    for (size_t index = 0; index < lines.size(); index += 1) {
        cout << lines[index] << "\n";
    }
}

static void dispatch(Game &game, const vector<string> &tokens) {
    string name = tokens[0];
    if (!is_command(name)) {
        emit(error_line("BAD_COMMAND"));
        return;
    }
    if (name == "STEP" || name == "UNDO" || name == "STATS" || name == "SCORE") {
        if (tokens.size() != 1) {
            emit(error_line("BAD_ARGC"));
            return;
        }
        if (name == "STEP") {
            emit(step(game));
        } else if (name == "UNDO") {
            string undone;
            if (!undo(game, undone)) {
                emit(error_line("NOTHING_TO_UNDO"));
            } else {
                emit(ok_line("UNDO " + undone));
            }
        } else if (name == "STATS") {
            emit(stats_text(game));
        } else {
            emit(report_line(game));
        }
        return;
    }
    vector<int> values;
    string code;
    if (!arg_numbers(tokens, arg_count(name), values, code)) {
        emit(error_line(code));
        return;
    }
    if (name == "RECRUIT") {
        emit(recruit(game, values[0], values[1]));
    } else if (name == "DEVELOP") {
        emit(develop(game, values[0]));
    } else if (name == "MOVE") {
        emit(move_army(game, values[0], values[1], values[2]));
    } else if (name == "ATTACK") {
        emit(attack(game, values[0], values[1], values[2]));
    } else if (name == "STATE") {
        emit(state_text(game, values[0]));
    } else if (name == "QUERY") {
        emit_lines(owner_lines(game, values[0]));
    } else {
        emit_lines(rank_lines(game, values[0]));
    }
}

int main(void) {
    Game game;
    game.n = 0;
    game.gold = 0;
    game.turn = 0;
    bool ready = false;
    string raw;
    while (getline(cin, raw)) {
        vector<string> tokens = tokenize(raw);
        if (tokens.empty()) {
            continue;
        }
        string name = tokens[0];
        if (name == "QUIT") {
            break;
        }
        if (!ready && name != "INIT") {
            emit(error_line("NO_INIT"));
            continue;
        }
        if (name == "INIT") {
            string line;
            Game fresh;
            if (build_init(tokens, fresh, line)) {
                game = fresh;
                ready = true;
            }
            emit(line);
            continue;
        }
        dispatch(game, tokens);
    }
    return 0;
}
