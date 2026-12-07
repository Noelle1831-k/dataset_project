#include "app.hpp"

#include <iostream>
#include <sstream>

using namespace std;

static string dispatch(Game &game, const vector<string> &tokens)
{
    string command = tokens[0];
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "INIT") {
        return cmd_init(game, args);
    }
    if (command == "SPAWN") {
        return cmd_spawn(game, args);
    }
    if (command == "FIRE") {
        return cmd_fire(game, args);
    }
    if (command == "MOVE") {
        return cmd_move(game, args);
    }
    if (command == "UPGRADE") {
        return cmd_upgrade(game, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR ARG";
        }
        return cmd_undo(game);
    }
    if (command == "STATE") {
        if (!args.empty()) {
            return "ERR ARG";
        }
        return cmd_state(game);
    }
    if (command == "RANK") {
        return cmd_rank(game, args);
    }
    if (command == "STATS") {
        if (!args.empty()) {
            return "ERR ARG";
        }
        return cmd_stats(game);
    }
    return "ERR CMD";
}

static int run()
{
    Game game;
    state_new(game);
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        istringstream stream(line);
        string token;
        while (stream >> token) {
            tokens.push_back(token);
        }
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        string output = dispatch(game, tokens);
        cout << output << "\n";
    }
    return 0;
}

int main()
{
    return run();
}
