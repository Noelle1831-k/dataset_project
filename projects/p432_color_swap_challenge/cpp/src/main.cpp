#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

void error(const string &code) {
    cout << "ERR " << code << "\n";
}

void cmdInit(Game &game, const vector<string> &args) {
    if (args.size() != 6) {
        error("BAD_ARGS");
        return;
    }
    vector<int> values;
    if (!parseManyInts(args, values)) {
        error("BAD_ARGS");
        return;
    }
    int w = values[0];
    int h = values[1];
    int colors = values[2];
    int seed = values[3];
    int moves = values[4];
    int target = values[5];
    if (!(w >= 3 && w <= 10 && h >= 3 && h <= 10 && colors >= 3 && colors <= 6)) {
        error("BAD_INIT");
        return;
    }
    if (!(seed >= 0 && seed <= 999999 && moves >= 1 && moves <= 100 &&
          target >= 1 && target <= 1000)) {
        error("BAD_INIT");
        return;
    }
    resetGame(game, w, h, colors, seed, moves, target);
    cout << "OK INIT " << w << " " << h << " " << colors << " " << moves << " "
         << target << "\n";
}

void cmdSwap(Game &game, const vector<string> &args) {
    if (args.size() != 4) {
        error("BAD_ARGS");
        return;
    }
    vector<int> values;
    if (!parseManyInts(args, values)) {
        error("BAD_ARGS");
        return;
    }
    SwapResult result;
    string code = attemptSwap(game, values[0], values[1], values[2], values[3], result);
    if (!code.empty()) {
        error(code);
        return;
    }
    cout << "OK SWAP " << result.removed << " " << result.gained << " "
         << result.chain << " " << result.score << " " << result.moves << " "
         << statusName(result.status) << "\n";
}

void cmdSet(Game &game, const vector<string> &args) {
    if (args.size() != 3) {
        error("BAD_ARGS");
        return;
    }
    vector<int> values;
    if (!parseManyInts(args, values)) {
        error("BAD_ARGS");
        return;
    }
    string code = paintCell(game, values[0], values[1], values[2]);
    if (!code.empty()) {
        error(code);
        return;
    }
    cout << "OK SET " << values[0] << " " << values[1] << " " << values[2] << "\n";
}

void cmdUndo(Game &game, const vector<string> &args) {
    if (!args.empty()) {
        error("BAD_ARGS");
        return;
    }
    string code = undoGame(game);
    if (!code.empty()) {
        error(code);
        return;
    }
    cout << "OK UNDO " << game.score << " " << game.movesLeft << " "
         << statusName(game.status) << "\n";
}

void cmdState(Game &game, const vector<string> &args) {
    if (!args.empty()) {
        error("BAD_ARGS");
    } else if (!game.active) {
        error("NOT_INITIALIZED");
    } else {
        vector<string> lines = stateLines(game);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    }
}

void cmdScan(Game &game, const vector<string> &args) {
    if (!args.empty()) {
        error("BAD_ARGS");
    } else if (!game.active) {
        error("NOT_INITIALIZED");
    } else {
        vector<Candidate> candidates = availableSwaps(game);
        cout << scanLine(candidates) << "\n";
    }
}

void cmdStats(Game &game, const vector<string> &args) {
    if (!args.empty()) {
        error("BAD_ARGS");
    } else if (!game.active) {
        error("NOT_INITIALIZED");
    } else {
        vector<string> lines = statsLines(game);
        for (size_t i = 0; i < lines.size(); i += 1) {
            cout << lines[i] << "\n";
        }
    }
}

bool runLine(Game &game, const string &line) {
    vector<string> parts = tokenizeLine(line);
    if (parts.empty()) {
        return true;
    }
    string command = upperText(parts[0]);
    vector<string> args(parts.begin() + 1, parts.end());
    if (command == "QUIT" || command == "EOF") {
        return false;
    }
    if (command == "INIT") {
        cmdInit(game, args);
    } else if (command == "SWAP") {
        cmdSwap(game, args);
    } else if (command == "SET") {
        cmdSet(game, args);
    } else if (command == "UNDO") {
        cmdUndo(game, args);
    } else if (command == "STATE") {
        cmdState(game, args);
    } else if (command == "SCAN") {
        cmdScan(game, args);
    } else if (command == "STATS") {
        cmdStats(game, args);
    } else {
        error("UNKNOWN_CMD");
    }
    return true;
}

int main() {
    Game game{};
    string line;
    while (getline(cin, line)) {
        if (!runLine(game, line)) {
            break;
        }
    }
    return 0;
}
