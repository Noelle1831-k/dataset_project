#include <iostream>
#include "app.hpp"

static std::string upperWord(const std::string &text) {
    std::string out;
    for (size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 32);
        }
        out.push_back(ch);
    }
    return out;
}

class Engine {
public:
    Store store;
    History history;

    std::vector<std::string> dispatch(const std::string &cmd, const std::vector<std::string> &args);
    std::vector<std::string> doInit(const std::vector<std::string> &args);
    std::vector<std::string> doUndo(const std::vector<std::string> &args);
    std::vector<std::string> runMutation(const std::string &cmd, const std::vector<std::string> &args);
};

std::vector<std::string> Engine::doInit(const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (args.size() != 1) {
        lines.push_back("ERR ARG");
        return lines;
    }
    long long budget = 0;
    if (!parseInteger(args[0], budget)) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (!inRange(budget, 0, 1000000000)) {
        lines.push_back("ERR RANGE");
        return lines;
    }
    store.reset(budget);
    history.clear();
    lines.push_back("OK INIT");
    return lines;
}

std::vector<std::string> Engine::doUndo(const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    if (!args.empty()) {
        lines.push_back("ERR ARG");
        return lines;
    }
    if (!history.undo(store)) {
        lines.push_back("ERR EMPTY");
        return lines;
    }
    lines.push_back("OK UNDO");
    return lines;
}

std::vector<std::string> Engine::runMutation(const std::string &cmd, const std::vector<std::string> &args) {
    std::vector<std::string> lines;
    Snapshot snap = capture(store);
    std::string result;
    if (cmd == "ADD") {
        result = opAdd(store, args);
    } else if (cmd == "UPDATE") {
        result = opUpdate(store, args);
    } else if (cmd == "DELETE") {
        result = opDelete(store, args);
    } else {
        result = opStep(store, args);
    }
    if (result.size() >= 3 && result.substr(0, 3) == "ERR") {
        lines.push_back(result);
        return lines;
    }
    history.push(snap);
    lines.push_back(result);
    return lines;
}

std::vector<std::string> Engine::dispatch(const std::string &cmd, const std::vector<std::string> &args) {
    if (cmd == "INIT") {
        return doInit(args);
    }
    if (cmd == "UNDO") {
        return doUndo(args);
    }
    if (cmd == "ADD" || cmd == "UPDATE" || cmd == "DELETE" || cmd == "STEP") {
        return runMutation(cmd, args);
    }
    if (cmd == "LIST") {
        return opList(store, args);
    }
    if (cmd == "QUERY") {
        return opQuery(store, args);
    }
    if (cmd == "TOP") {
        return opTop(store, args);
    }
    if (cmd == "EVAL") {
        return opEval(store, args);
    }
    if (cmd == "STATS") {
        return opStats(store, args);
    }
    std::vector<std::string> lines;
    lines.push_back("ERR CMD");
    return lines;
}

int main(void) {
    Engine engine;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::vector<std::string> parts = splitWs(raw);
        if (parts.empty()) {
            continue;
        }
        std::string cmd = upperWord(parts[0]);
        std::vector<std::string> args;
        for (size_t i = 1; i < parts.size(); i += 1) {
            args.push_back(parts[i]);
        }
        if (cmd == "QUIT") {
            break;
        }
        std::vector<std::string> lines = engine.dispatch(cmd, args);
        for (size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
