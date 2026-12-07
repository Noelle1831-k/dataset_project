#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> engine::route(OperationEngine &engineRef, const string &line, bool &stop) {
    stop = false;
    vector<string> tokens = tokenize(line);
    if (tokens.empty()) {
        return {};
    }
    bool known = false;
    string command = decodeCommand(tokens[0], known);
    if (!known) {
        return {"ERR UNKNOWN"};
    }
    if (command == "EXIT" || command == "QUIT") {
        stop = true;
        return {};
    }
    vector<string> args(tokens.begin() + 1, tokens.end());
    if (command == "REGISTER") {
        return engineRef.registerClip(args);
    }
    if (command == "REMOVE") {
        return engineRef.removeClip(args);
    }
    if (command == "GRID") {
        return engineRef.setGrid(args);
    }
    if (command == "LAYER") {
        return engineRef.layer(args);
    }
    if (command == "FILTER") {
        return engineRef.filter(args);
    }
    if (command == "RENDER") {
        return engineRef.render(args);
    }
    if (command == "ROLLBACK") {
        return engineRef.rollback(args);
    }
    return {"ERR UNKNOWN"};
}

int main() {
    Registry registry;
    Journal journal;
    OperationEngine engineRef;
    engineRef.registry = &registry;
    engineRef.journal = &journal;

    string line;
    while (getline(cin, line)) {
        bool stop = false;
        vector<string> out = route(engineRef, line, stop);
        for (size_t i = 0; i < out.size(); ++i) {
            cout << out[i] << "\n";
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
