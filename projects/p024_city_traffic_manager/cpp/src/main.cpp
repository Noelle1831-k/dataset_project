#include "app.hpp"

#include <iostream>

static std::vector<std::string> cmdUndo(City &city, Recorder &rec,
                                        const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR ARG"};
    }
    std::string kind = undo(city, rec);
    if (kind.empty()) {
        return {"ERR UNDO"};
    }
    return {"UNDO " + kind};
}

std::vector<std::string> dispatch(City &city, Recorder &rec, const std::string &line) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return {};
    }
    const std::string &verb = tokens[0];
    if (verb == "QUIT" || verb == "EOF") {
        return {};
    }
    if (verb == "INIT") {
        return cmdInit(city, tokens);
    }
    if (!city.initialized) {
        return {"ERR SYNTAX"};
    }
    if (verb == "ADD") {
        return cmdAdd(city, tokens, rec);
    }
    if (verb == "DROP") {
        return cmdDrop(city, tokens, rec);
    }
    if (verb == "SIGNAL") {
        return cmdSignal(city, tokens, rec);
    }
    if (verb == "STEP") {
        return cmdStep(city, tokens, rec);
    }
    if (verb == "UNDO") {
        return cmdUndo(city, rec, tokens);
    }
    if (verb == "QUERY") {
        return cmdQuery(city, tokens);
    }
    if (verb == "RANK") {
        return cmdRank(city, tokens);
    }
    if (verb == "STATS") {
        return cmdStats(city, tokens);
    }
    return {"ERR SYNTAX"};
}

int main() {
    City city;
    Recorder rec;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> head = tokenize(line);
        if (!head.empty() && (head[0] == "QUIT" || head[0] == "EOF")) {
            break;
        }
        std::vector<std::string> reply = dispatch(city, rec, line);
        for (std::size_t index = 0; index < reply.size(); index += 1) {
            std::cout << reply[index] << "\n";
        }
    }
    return 0;
}
