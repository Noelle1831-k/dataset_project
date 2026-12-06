#include "app.hpp"

using namespace std;

static bool needsInit(const string &name) {
    return name == "CONFIG" || name == "DROP" || name == "UNDO" || name == "QUERY" ||
           name == "LIST" || name == "RANK" || name == "STATS" || name == "STATE";
}

static string upperName(const string &text) {
    string name = text;
    for (size_t i = 0; i < name.size(); i += 1) {
        if (name[i] >= 'a' && name[i] <= 'z') {
            name[i] = static_cast<char>(name[i] - 32);
        }
    }
    return name;
}

vector<string> dispatch(State &state, const vector<string> &tokens) {
    string name = upperName(tokens[0]);
    vector<long long> values;
    if (name == "INIT") {
        bool ok = parseArgs(tokens, 4, values);
        return cmdInit(state, values, ok);
    }
    if (needsInit(name) && !state.inited) {
        return vector<string>{"ERR NOT_INIT"};
    }
    if (name == "CONFIG") {
        bool ok = parseArgs(tokens, 3, values);
        return cmdConfig(state, values, ok);
    }
    if (name == "DROP") {
        return cmdDrop(state, tokens);
    }
    if (name == "UNDO") {
        Snapshot snapshot;
        if (!undo(state, snapshot)) {
            return vector<string>{"ERR HISTORY_EMPTY"};
        }
        return vector<string>{"OK UNDO " + snapshot.kind + " " + to_string(snapshot.ref)};
    }
    if (name == "QUERY") {
        return cmdQuery(state, tokens);
    }
    if (name == "LIST") {
        return cmdList(state, tokens);
    }
    if (name == "RANK") {
        return cmdRank(state, tokens);
    }
    if (name == "STATS") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        return cmdStats(state);
    }
    if (name == "STATE") {
        if (tokens.size() != 1) {
            return vector<string>{"ERR BAD_ARGS"};
        }
        return cmdState(state);
    }
    return vector<string>{"ERR UNKNOWN_CMD"};
}

vector<string> runLines(vector<string> &lines, State &state) {
    vector<string> out;
    for (size_t i = 0; i < lines.size(); i += 1) {
        string line = trimText(lines[i]);
        if (line.empty()) {
            continue;
        }
        vector<string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperName(tokens[0]) == "QUIT") {
            break;
        }
        vector<string> replies = dispatch(state, tokens);
        for (size_t j = 0; j < replies.size(); j += 1) {
            out.push_back(replies[j]);
        }
    }
    return out;
}

int main(void) {
    State state = makeStore(6, 2, 3, 1);
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        lines.push_back(line);
    }
    vector<string> out = runLines(lines, state);
    for (size_t i = 0; i < out.size(); i += 1) {
        cout << out[i] << "\n";
    }
    return 0;
}
