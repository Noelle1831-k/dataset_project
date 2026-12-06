#include "app.hpp"

using namespace std;

void Engine::emit(const string &text) {
    this->output.push_back(text);
}

void doUndo(Engine &engine, const vector<string> &args) {
    if (!args.empty()) {
        engine.emit("ERR ARGS");
        return;
    }
    string op;
    if (!historyPop(engine.history, engine.store, op)) {
        engine.emit("ERR EMPTY");
        return;
    }
    engine.emit("UNDO " + op);
}

void dispatch(Engine &engine, const string &command, const vector<string> &args) {
    if (command == "ADD") {
        doAdd(engine, args);
    } else if (command == "SET") {
        doSet(engine, args);
    } else if (command == "DEL") {
        doDel(engine, args);
    } else if (command == "ALLOC") {
        doAlloc(engine, args);
    } else if (command == "PROGRESS") {
        doProgress(engine, args);
    } else if (command == "RECOMMEND") {
        doRecommend(engine, args);
    } else if (command == "QUERY") {
        doQuery(engine, args);
    } else if (command == "STATS") {
        doStats(engine, args);
    } else if (command == "REPORT") {
        doReport(engine, args);
    } else if (command == "UNDO") {
        doUndo(engine, args);
    } else {
        engine.emit("ERR UNKNOWN");
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    Engine engine;
    string line;
    while (getline(cin, line)) {
        vector<string> tokens = splitWs(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" || tokens[0] == "EOF") {
            break;
        }
        vector<string> args(tokens.begin() + 1, tokens.end());
        dispatch(engine, tokens[0], args);
    }
    for (size_t i = 0; i < engine.output.size(); i++) {
        cout << engine.output[i] << "\n";
    }
    return 0;
}
