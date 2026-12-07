#include <iostream>
#include "app.hpp"

namespace {

string cmdInit(Game &game, const vector<string> &tokens) {
    if (tokens.size() != 3) {
        return "ERR SYNTAX";
    }
    int credits = 0;
    int fuel = 0;
    if (!parseInt(tokens[1], 0, 1000000, credits) ||
        !parseInt(tokens[2], 0, 1000000, fuel)) {
        return "ERR ARG";
    }
    resetGame(game, credits, fuel);
    return "OK INIT credits=" + to_string(credits) + " fuel=" + to_string(fuel);
}

vector<string> dispatch(Game &game, const vector<string> &tokens, bool &quit) {
    string verb = toUpper(tokens[0]);
    if (verb == "QUIT") {
        quit = true;
        return {};
    }
    if (verb == "INIT") {
        return {cmdInit(game, tokens)};
    }
    bool known = verb == "BUILD" || verb == "RESEARCH" || verb == "COLONY" ||
                 verb == "RAID" || verb == "UNDO" || verb == "QUERY" || verb == "STATS";
    if (!known) {
        return {"ERR SYNTAX"};
    }
    if (!game.ready) {
        return {"ERR STATE"};
    }
    if (verb == "BUILD") {
        return {cmdBuild(game, tokens)};
    }
    if (verb == "RESEARCH") {
        return {cmdResearch(game, tokens)};
    }
    if (verb == "COLONY") {
        return {cmdColony(game, tokens)};
    }
    if (verb == "RAID") {
        return {cmdRaid(game, tokens)};
    }
    if (verb == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR SYNTAX"};
        }
        return {cmdUndo(game)};
    }
    if (verb == "QUERY") {
        return cmdQuery(game, tokens);
    }
    if (tokens.size() != 1) {
        return {"ERR SYNTAX"};
    }
    return {statsLine(game)};
}

}  // namespace

int main(void) {
    Game game;
    game.ready = false;
    game.credits = 0;
    game.fuel = 0;
    game.tick = 0;
    for (int i = 0; i < 4; ++i) {
        game.tech[i] = 0;
    }
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        bool quit = false;
        vector<string> out = dispatch(game, tokens, quit);
        if (quit) {
            break;
        }
        for (size_t i = 0; i < out.size(); ++i) {
            cout << out[i] << "\n";
        }
    }
    return 0;
}
