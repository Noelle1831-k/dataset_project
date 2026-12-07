#include "app.hpp"
#include <cctype>
#include <iostream>

static std::string upperCommand(const std::string &token) {
    std::string result = token;
    for (std::size_t i = 0; i < result.size(); i += 1) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = static_cast<char>(result[i] - 'a' + 'A');
        }
    }
    return result;
}

static std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                         TripStore &store,
                                         TripHistory &history) {
    std::string command = upperCommand(tokens[0]);
    if (command == "ADD") {
        return addRoute(store, history, tokens);
    }
    if (command == "UPDATE") {
        return updateRoute(store, history, tokens);
    }
    if (command == "DEL") {
        return deleteRoute(store, history, tokens);
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        return historyUndo(history, store);
    }
    if (command == "LIST") {
        return listRoutes(store, tokens);
    }
    if (command == "PLAN") {
        return planTrip(store, tokens);
    }
    if (command == "RANK") {
        return rankRoutes(store, tokens);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            return {"ERR ARG"};
        }
        return statsReport(store);
    }
    return {"ERR UNKNOWN"};
}

int main() {
    TripStore store;
    TripHistory history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperCommand(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> output = dispatch(tokens, store, history);
        for (std::size_t i = 0; i < output.size(); i += 1) {
            std::cout << output[i] << "\n";
        }
    }
    return 0;
}
