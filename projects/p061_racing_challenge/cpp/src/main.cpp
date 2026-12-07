#include "app.hpp"

#include <iostream>

// Command router and stdin-to-stdout execution loop.

static std::string handle(Garage &garage, const std::vector<std::string> &tokens) {
    const std::string &name = tokens[0];
    if (name == "INIT") {
        return mutations::doInit(garage, tokens);
    }
    if (name == "ADD") {
        return mutations::doAdd(garage, tokens);
    }
    if (name == "TUNE") {
        return mutations::doTune(garage, tokens);
    }
    if (name == "BOOST") {
        return mutations::doBoost(garage, tokens);
    }
    if (name == "RUN") {
        return mutations::doRun(garage, tokens);
    }
    if (name == "DROP") {
        return mutations::doDrop(garage, tokens);
    }
    if (name == "UNDO") {
        if (tokens.size() != 1) {
            return "ERR SYNTAX";
        }
        return history::undo(garage);
    }
    if (name == "QUERY") {
        return query::doQuery(garage, tokens);
    }
    if (name == "RANK") {
        return ranking::doRank(garage, tokens);
    }
    if (name == "STATS") {
        return analytics::doStats(garage, tokens);
    }
    return "ERR UNKNOWN";
}

int main(void) {
    Garage garage = store::newGarage();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser::tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::cout << handle(garage, tokens) << "\n";
    }
    return 0;
}
