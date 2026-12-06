#include "app.hpp"

#include <iostream>

class Engine {
public:
    Store store;
    UndoStack undo;

    std::string predict(const std::vector<std::string> &tokens);
    std::string route(const std::vector<std::string> &tokens);
    std::vector<std::string> handle(const std::vector<std::string> &tokens);
};

std::string Engine::predict(const std::vector<std::string> &tokens) {
    if (!checkArity(tokens, 3)) {
        return "ERR ARG";
    }
    const std::string &sid = tokens[1];
    if (!validId(sid)) {
        return "ERR BADID";
    }
    const Segment *segment = store.get(sid);
    if (segment == nullptr) {
        return "ERR NOID";
    }
    int hour = 0;
    if (!parseBounded(tokens[2], 0, 23, hour)) {
        return "ERR RANGE";
    }
    return "PRED " + sid + " " + std::to_string(predictScore(*segment, hour));
}

std::string Engine::route(const std::vector<std::string> &tokens) {
    if (!checkArity(tokens, 4)) {
        return "ERR ARG";
    }
    const std::string &source = tokens[1];
    const std::string &target = tokens[2];
    if (!validId(source) || !validId(target)) {
        return "ERR BADID";
    }
    int hour = 0;
    if (!parseBounded(tokens[3], 0, 23, hour)) {
        return "ERR RANGE";
    }
    long long cost = 0;
    int hops = 0;
    std::vector<std::string> path;
    if (!shortestPath(store, source, target, hour, cost, hops, path)) {
        return "ROUTE NOPATH";
    }
    std::string joined;
    for (std::size_t i = 0; i < path.size(); i += 1) {
        if (i > 0) {
            joined += "-";
        }
        joined += path[i];
    }
    return "ROUTE " + std::to_string(cost) + " " + std::to_string(hops) + " " + joined;
}

std::vector<std::string> Engine::handle(const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    const std::string &command = tokens[0];
    if (command == "ADD" || command == "OBS" || command == "INC") {
        std::string reply;
        if (command == "ADD") {
            reply = cmdAdd(store, undo, tokens);
        } else if (command == "OBS") {
            reply = cmdObs(store, undo, tokens);
        } else {
            reply = cmdInc(store, undo, tokens);
        }
        lines.push_back(reply);
        return lines;
    }
    if (command == "PRED") {
        lines.push_back(predict(tokens));
        return lines;
    }
    if (command == "ROUTE") {
        lines.push_back(route(tokens));
        return lines;
    }
    if (command == "RANK") {
        if (!checkArity(tokens, 3)) {
            lines.push_back("ERR ARG");
            return lines;
        }
        int k = 0;
        int hour = 0;
        if (!parseBounded(tokens[1], 1, 1000, k) ||
            !parseBounded(tokens[2], 0, 23, hour)) {
            lines.push_back("ERR RANGE");
            return lines;
        }
        return formatRank(store, k, hour);
    }
    if (command == "STATS") {
        if (!checkArity(tokens, 2)) {
            lines.push_back("ERR ARG");
            return lines;
        }
        int hour = 0;
        if (!parseBounded(tokens[1], 0, 23, hour)) {
            lines.push_back("ERR RANGE");
            return lines;
        }
        lines.push_back(formatStats(store, hour));
        return lines;
    }
    if (command == "UNDO") {
        if (!checkArity(tokens, 1)) {
            lines.push_back("ERR ARG");
            return lines;
        }
        Store restored;
        if (!undo.undo(restored)) {
            lines.push_back("ERR STATE");
            return lines;
        }
        store = restored;
        lines.push_back("OK UNDO");
        return lines;
    }
    lines.push_back("ERR PARSE");
    return lines;
}

int main() {
    std::ios::sync_with_stdio(false);
    Engine engine;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> output = engine.handle(tokens);
        for (std::size_t i = 0; i < output.size(); i += 1) {
            std::cout << output[i] << "\n";
        }
    }
    return 0;
}
