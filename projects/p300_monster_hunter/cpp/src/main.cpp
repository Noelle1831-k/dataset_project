#include "app.hpp"

using namespace std;

vector<string> handleInit(World &world, const vector<string> &tokens) {
    vector<long long> args;
    if (!parseArgs(tokens, 1, args)) {
        return err("ARGS");
    }
    if (!inRange(args[0], 1, MAX_CAPACITY)) {
        return err("RANGE");
    }
    resetWorld(world, static_cast<int>(args[0]));
    return vector<string>(1, "OK INIT " + to_string(args[0]));
}

vector<string> handleUndo(World &world, const vector<string> &tokens) {
    vector<long long> args;
    if (!parseArgs(tokens, 1, args)) {
        return err("ARGS");
    }
    if (!inRange(args[0], 0, MAX_UNDO)) {
        return err("RANGE");
    }
    return rollback(world, static_cast<int>(args[0]));
}

vector<string> dispatch(World &world, const vector<string> &tokens) {
    string command = tokens[0];
    if (command == "INIT") {
        return handleInit(world, tokens);
    }
    if (command == "QUIT") {
        return vector<string>();
    }
    if (!world.inited) {
        return err("NOINIT");
    }
    if (command == "ADD") {
        return handleAdd(world, tokens);
    }
    if (command == "TRACK") {
        return handleTrack(world, tokens);
    }
    if (command == "STRIKE") {
        return handleStrike(world, tokens);
    }
    if (command == "ESCAPE") {
        return handleEscape(world, tokens);
    }
    if (command == "UNDO") {
        return handleUndo(world, tokens);
    }
    if (command == "QUERY") {
        return handleQuery(world, tokens);
    }
    if (command == "RANK") {
        return handleRank(world, tokens);
    }
    if (command == "STATS") {
        return handleStats(world, tokens);
    }
    return err("UNKNOWN");
}

vector<string> runLines(const vector<string> &lines) {
    World world;
    initWorld(world);
    vector<string> output;
    for (size_t i = 0; i < lines.size(); i++) {
        vector<string> tokens = tokenize(lines[i]);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        vector<string> reply = dispatch(world, tokens);
        for (size_t j = 0; j < reply.size(); j++) {
            output.push_back(reply[j]);
        }
    }
    return output;
}

int main() {
    vector<string> lines;
    string line;
    while (getline(cin, line)) {
        lines.push_back(line);
    }
    vector<string> output = runLines(lines);
    for (size_t i = 0; i < output.size(); i++) {
        cout << output[i] << "\n";
    }
    return 0;
}
