#include "app.hpp"

using namespace std;

static string upperCommand(const string &value) {
    string command = value;
    for (int i = 0; i < static_cast<int>(command.size()); i += 1) {
        command[i] = static_cast<char>(toupper(command[i]));
    }
    return command;
}

DispatchResult dispatch(Game &game, bool &hasGame,
    const vector<string> &tokens) {
    string command = upperCommand(tokens[0]);
    if (command == "INIT") {
        hasGame = false;
        string error = tokenError(tokens, 5);
        if (!error.empty()) {
            return {error, false};
        }
        vector<int> values;
        if (!parseInts(tokens, 5, values)) {
            return {"ERR ARGS", false};
        }
        int rows = values[0];
        int cols = values[1];
        int moves = values[2];
        int level = values[3];
        int seed = values[4];
        if (!validInit(rows, cols, moves, level, seed)) {
            return {"ERR RANGE", false};
        }
        game = createGame(rows, cols, moves, level, seed);
        hasGame = true;
        ostringstream init;
        init << "OK INIT rows=" << rows << " cols=" << cols
             << " moves=" << moves << " level=" << level
             << " target=" << game.target;
        return {init.str(), false};
    }
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            return {"ERR ARGS", false};
        }
        return {"BYE", true};
    }
    if (!hasGame) {
        return {"ERR NO_STATE", false};
    }
    if (command == "SWAP") {
        string error = tokenError(tokens, 4);
        if (!error.empty()) {
            return {error, false};
        }
        vector<int> values;
        if (!parseInts(tokens, 4, values)) {
            return {"ERR ARGS", false};
        }
        SwapResult result = applySwap(game, values[0], values[1],
            values[2], values[3]);
        if (!result.ok) {
            return {result.code, false};
        }
        ostringstream swap;
        swap << "OK SWAP gain=" << result.data.gain
             << " score=" << result.data.score
             << " moves=" << result.data.moves
             << " combo=" << result.data.combo
             << " cleared=" << result.data.cleared;
        return {swap.str(), false};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR ARGS", false};
        }
        if (!undo(game)) {
            return {"ERR NO_UNDO", false};
        }
        ostringstream undoOut;
        undoOut << "OK UNDO score=" << game.score
                << " moves=" << game.moves
                << " cleared=" << game.totalCleared;
        return {undoOut.str(), false};
    }
    if (command == "CELL") {
        string error = tokenError(tokens, 2);
        if (!error.empty()) {
            return {error, false};
        }
        vector<int> values;
        if (!parseInts(tokens, 2, values)) {
            return {"ERR ARGS", false};
        }
        return {cellQuery(game, values[0], values[1]), false};
    }
    if (command == "STATE") {
        if (tokens.size() != 1) {
            return {"ERR ARGS", false};
        }
        return {stateQuery(game), false};
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return {"ERR ARGS", false};
        }
        return {statsText(game), false};
    }
    if (command == "RANK") {
        string error = tokenError(tokens, 1);
        if (!error.empty()) {
            return {error, false};
        }
        vector<int> values;
        if (!parseInts(tokens, 1, values)) {
            return {"ERR ARGS", false};
        }
        if (!validRank(values[0])) {
            return {"ERR RANK_K", false};
        }
        return {rankQuery(game, values[0]), false};
    }
    return {"ERR UNKNOWN", false};
}

int main() {
    Game game;
    bool hasGame = false;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        DispatchResult result = dispatch(game, hasGame, tokens);
        if (!result.text.empty()) {
            cout << result.text << "\n";
        }
        if (result.stop) {
            break;
        }
    }
    return 0;
}
