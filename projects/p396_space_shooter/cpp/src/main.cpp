#include "app.hpp"

#include <iostream>

using namespace std;

vector<string> dispatch(Game &game, History &history,
                        const vector<string> &tokens) {
    const string &cmd = tokens[0];
    if (cmd == "INIT") {
        return handle_init(game, history, tokens);
    }
    if (!game.initialized) {
        if (cmd == "SPAWN" || cmd == "MOVE" || cmd == "FIRE" ||
            cmd == "UPGRADE" || cmd == "UNDO" || cmd == "LIST" ||
            cmd == "RANK" || cmd == "STATS" || cmd == "STATE") {
            return {err("STATE")};
        }
    }
    if (cmd == "SPAWN") {
        return handle_spawn(game, history, tokens);
    }
    if (cmd == "MOVE") {
        return handle_move(game, history, tokens);
    }
    if (cmd == "FIRE") {
        return handle_fire(game, history, tokens);
    }
    if (cmd == "UPGRADE") {
        return handle_upgrade(game, history, tokens);
    }
    if (cmd == "UNDO") {
        return handle_undo(game, history, tokens);
    }
    if (cmd == "LIST") {
        return handle_list(game, tokens);
    }
    if (cmd == "RANK") {
        return handle_rank(game, tokens);
    }
    if (cmd == "STATS") {
        return handle_stats(game, tokens);
    }
    if (cmd == "STATE") {
        return handle_state(game, history, tokens);
    }
    return {err("CMD")};
}

int main(void) {
    Game game = make_game();
    History history;
    string raw;
    vector<string> out;
    while (getline(cin, raw)) {
        size_t begin = 0;
        while (begin < raw.size() && isspace((unsigned char)raw[begin])) {
            begin += 1;
        }
        size_t end = raw.size();
        while (end > begin && isspace((unsigned char)raw[end - 1])) {
            end -= 1;
        }
        string line = raw.substr(begin, end - begin);
        if (line.empty()) {
            continue;
        }
        vector<string> tokens = split_tokens(line);
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            out.push_back(err("ARGS"));
            continue;
        }
        vector<string> produced = dispatch(game, history, tokens);
        for (size_t i = 0; i < produced.size(); i += 1) {
            out.push_back(produced[i]);
        }
    }
    for (size_t i = 0; i < out.size(); i += 1) {
        cout << out[i] << "\n";
    }
    return 0;
}
