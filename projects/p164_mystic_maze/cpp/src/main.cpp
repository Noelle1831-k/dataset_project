#include "app.hpp"

vector<string> cmdUndo(GameState &state, History &hist, const vector<string> &args) {
    vector<string> out;
    int count = 1;
    if (args.size() > 1) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    if (args.size() == 1) {
        int value = 0;
        if (!parseInteger(args[0], value)) {
            out.push_back("ERR INT");
            return out;
        }
        if (value < 1 || value > MAX_HISTORY) {
            out.push_back("ERR RANGE");
            return out;
        }
        count = value;
    }
    int applied = rollback(hist, state, count);
    if (applied == 0) {
        out.push_back("ERR NOTHING_TO_UNDO");
        return out;
    }
    out.push_back("UNDO " + to_string(applied) + " left=" + to_string(hist.count));
    return out;
}

vector<string> dispatch(GameState &state, History &hist, const string &name,
                        const vector<string> &args) {
    if (name == "INIT") {
        return cmdInit(state, args);
    }
    if (name == "SPAWN") {
        return cmdSpawn(state, hist, args);
    }
    if (name == "MOVE") {
        return cmdMove(state, hist, args);
    }
    if (name == "FIGHT") {
        return cmdFight(state, hist, args);
    }
    if (name == "USE") {
        return cmdUse(state, hist, args);
    }
    if (name == "UNDO") {
        return cmdUndo(state, hist, args);
    }
    if (name == "RANK") {
        return cmdRank(state, args);
    }
    if (name == "STATS") {
        return cmdStats(state, args);
    }
    vector<string> unknown;
    unknown.push_back("ERR UNKNOWN_CMD");
    return unknown;
}

int main(void) {
    GameState state;
    History hist;
    initState(state);
    hist.count = 0;
    vector<string> output;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens;
        splitTokens(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        string name;
        vector<string> args;
        if (!parseCommand(tokens, name, args)) {
            continue;
        }
        if (name == "QUIT") {
            break;
        }
        if (name != "INIT" && !state.inited) {
            output.push_back("ERR NOT_INIT");
            continue;
        }
        vector<string> produced = dispatch(state, hist, name, args);
        for (size_t i = 0; i < produced.size(); ++i) {
            output.push_back(produced[i]);
        }
    }
    for (size_t i = 0; i < output.size(); ++i) {
        cout << output[i] << "\n";
    }
    return 0;
}
