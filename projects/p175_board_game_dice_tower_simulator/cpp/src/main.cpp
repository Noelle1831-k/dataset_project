#include "app.hpp"

using namespace std;
using namespace app;

struct Engine {
    bool ready;
    Game game;
    History hist;
};

static string engineInit(Engine &engine, const vector<string> &args) {
    if (args.size() != 1) {
        return ERR_ARGS;
    }
    long long seed = 0;
    if (!requireRange(args[0], 1, 2147483647, seed)) {
        return ERR_NUM;
    }
    engine.game = Game();
    engine.game.seed = seed;
    clearFrames(engine.hist);
    engine.ready = true;
    return "OK INIT " + to_string(seed);
}

static string dispatch(Engine &engine, const string &cmd, const vector<string> &args) {
    if (cmd == "INIT") {
        return engineInit(engine, args);
    }
    if (!engine.ready) {
        return ERR_NO_INIT;
    }
    if (cmd == "TIER") {
        return cmdTier(engine.game, engine.hist, args);
    }
    if (cmd == "ADD") {
        return cmdAdd(engine.game, engine.hist, args);
    }
    if (cmd == "ROLL") {
        return cmdRoll(engine.game, engine.hist, args);
    }
    if (cmd == "STEP") {
        return cmdStep(engine.game, engine.hist, args);
    }
    if (cmd == "UNDO") {
        if (args.size() != 0) {
            return ERR_ARGS;
        }
        return undoCommand(engine.hist, engine.game);
    }
    if (cmd == "QUERY") {
        return cmdQuery(engine.game, args);
    }
    if (cmd == "RANK") {
        return cmdRank(engine.game, args);
    }
    if (cmd == "STATS") {
        if (args.size() != 0) {
            return ERR_ARGS;
        }
        return statsLine(engine.game);
    }
    if (cmd == "STATE") {
        if (args.size() != 0) {
            return ERR_ARGS;
        }
        return reportState(engine.game, engine.hist);
    }
    return ERR_UNKNOWN;
}

int main(void) {
    Engine engine;
    engine.ready = false;
    string line;
    while (getline(cin, line)) {
        if (isBlank(line)) {
            continue;
        }
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        string cmd = upperCopy(tokens[0]);
        if (cmd == "QUIT") {
            break;
        }
        vector<string> args;
        for (size_t i = 1; i < tokens.size(); i += 1) {
            args.push_back(tokens[i]);
        }
        cout << dispatch(engine, cmd, args) << "\n";
    }
    cout.flush();
    return 0;
}
