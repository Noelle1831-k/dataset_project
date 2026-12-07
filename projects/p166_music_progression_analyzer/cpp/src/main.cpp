#include "app.hpp"
#include <iostream>

namespace {

std::vector<std::string> analyzeCommand(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG"};
    }
    const std::string &target = args[0];
    if (target == "ALL") {
        return analyzeAll(store);
    }
    if (!validId(target)) {
        return {"ERR ID"};
    }
    Track *track = store.get(target);
    if (track == nullptr) {
        return {"ERR ID"};
    }
    return analyzeTrack(*track);
}

std::vector<std::string> rankCommand(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR ARG"};
    }
    long long k = 0;
    if (!parseIntStrict(args[0], k)) {
        return {"ERR ARG"};
    }
    return executeRank(store, k);
}

}

std::vector<std::string> dispatchCommand(Store &store, History &hist, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "LOAD") {
        return executeLoad(store, hist, args);
    }
    if (command == "APPEND") {
        return executeAppend(store, hist, args);
    }
    if (command == "SET") {
        return executeSet(store, hist, args);
    }
    if (command == "DEL") {
        return executeDel(store, hist, args);
    }
    if (command == "UNDO") {
        return executeUndo(store, hist, args);
    }
    if (command == "ANALYZE") {
        return analyzeCommand(store, args);
    }
    if (command == "RANK") {
        return rankCommand(store, args);
    }
    return {"ERR SYNTAX"};
}

int main(void) {
    Store store;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line[line.size() - 1] == '\r') {
            line.erase(line.size() - 1);
        }
        std::vector<std::string> tokens = tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        try {
            std::vector<std::string> outputs = dispatchCommand(store, hist, tokens);
            for (std::size_t i = 0; i < outputs.size(); i += 1) {
                std::cout << outputs[i] << '\n';
            }
        } catch (...) {
            std::cout << "ERR SYNTAX\n";
        }
    }
    return 0;
}
