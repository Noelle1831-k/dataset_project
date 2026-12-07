#include "app.hpp"

#include <exception>
#include <iostream>
#include <string>

bool handleLine(Store &store, const std::string &line) {
    std::vector<std::string> tokens = splitLine(line);
    if (tokens.empty()) {
        return true;
    }
    const std::string command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT") {
        return false;
    }
    if (command == "INIT") {
        if (!args.empty()) {
            std::cout << "ERR BAD_ARGS\n";
        } else {
            store.reset();
            historyReset();
            std::cout << "OK INIT\n";
        }
    } else if (command == "ADD") {
        cmdAdd(store, args);
    } else if (command == "UPDATE") {
        cmdUpdate(store, args);
    } else if (command == "DELETE") {
        cmdDelete(store, args);
    } else if (command == "RATE") {
        cmdRate(store, args);
    } else if (command == "QUERY") {
        cmdQuery(store, args);
    } else if (command == "UNDO") {
        cmdUndo(store, args);
    } else if (command == "STATS") {
        cmdStats(store, args);
    } else {
        std::cout << "ERR UNKNOWN_CMD\n";
    }
    return true;
}

int runApp() {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        bool keepGoing = true;
        try {
            keepGoing = handleLine(store, line);
        } catch (const std::exception &) {
            std::cout << "ERR INTERNAL\n";
            keepGoing = true;
        }
        if (!keepGoing) {
            break;
        }
    }
    return 0;
}

int main() {
    return runApp();
}
