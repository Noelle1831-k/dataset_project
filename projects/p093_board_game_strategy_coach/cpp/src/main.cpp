#include "app.hpp"

#include <iostream>

using namespace std;

static void emit(ostream &output, const vector<string> &lines) {
    for (size_t index = 0; index < lines.size(); index += 1) {
        output << lines[index] << "\n";
    }
}

static void dispatch(Game &game, const vector<string> &tokens, ostream &output) {
    string verb = upper_token(tokens[0]);
    vector<string> lines;
    if (verb == "INIT") {
        lines = cmd_init(game, tokens);
    } else if (verb == "SET") {
        lines = cmd_set(game, tokens);
    } else if (verb == "MOVE") {
        lines = cmd_move(game, tokens);
    } else if (verb == "UNDO") {
        lines = cmd_undo(game, tokens);
    } else if (verb == "EVAL") {
        lines = cmd_eval(game, tokens);
    } else if (verb == "STATE") {
        lines = cmd_state(game, tokens);
    } else if (verb == "QUERY") {
        lines = cmd_query(game, tokens);
    } else if (verb == "STATS") {
        lines = cmd_stats(game, tokens);
    } else {
        lines.push_back("ERR UNKNOWN_CMD");
    }
    emit(output, lines);
}

static void run_stream(Game &game, istream &input, ostream &output) {
    string raw;
    while (getline(input, raw)) {
        vector<string> tokens = split_line(raw);
        if (tokens.empty()) {
            continue;
        }
        if (upper_token(tokens[0]) == "QUIT") {
            break;
        }
        dispatch(game, tokens, output);
    }
}

int main(void) {
    Game game;
    run_stream(game, cin, cout);
    return 0;
}
