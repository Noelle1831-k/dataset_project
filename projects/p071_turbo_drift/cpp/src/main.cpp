#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> dispatch(const std::vector<std::string> &tokens, Store &store) {
    std::vector<std::string> lines;
    const std::string &command = tokens[0];
    if (command == "INIT") {
        lines.push_back(cmdInit(tokens, store));
    } else if (command == "CAR") {
        lines.push_back(cmdCar(tokens, store));
    } else if (command == "SELECT") {
        lines.push_back(cmdSelect(tokens, store));
    } else if (command == "DRIFT") {
        lines.push_back(cmdDrift(tokens, store));
    } else if (command == "UNDO") {
        lines.push_back(cmdUndo(tokens, store));
    } else if (command == "QUERY") {
        lines = cmdQuery(tokens, store);
    } else if (command == "STATS") {
        lines = cmdStats(tokens, store);
    } else {
        lines.push_back("ERR UNKNOWN_CMD");
    }
    return lines;
}

int main(void) {
    Store store;
    initStore(store);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            std::cout << "ERR SYNTAX\n";
            continue;
        }
        std::vector<std::string> output = dispatch(tokens, store);
        for (std::size_t i = 0; i < output.size(); ++i) {
            std::cout << output[i] << "\n";
        }
    }
    return 0;
}
