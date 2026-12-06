#include "app.hpp"

bool dispatch(State &state, const std::vector<std::string> &toks) {
    const std::string &command = toks[0];
    if (command == "CANVAS") {
        return cmdCanvas(state, toks);
    }
    if (command == "DEF") {
        return cmdDef(state, toks);
    }
    if (command == "APPLY") {
        return cmdApply(state, toks);
    }
    if (command == "DELETE") {
        return cmdDelete(state, toks);
    }
    if (command == "UNDO") {
        return cmdUndo(state, toks);
    }
    if (command == "QUERY") {
        return dispatchQuery(state, toks);
    }
    if (command == "REPORT") {
        if (toks.size() < 2) {
            std::cout << "ERR SYNTAX\n";
            return false;
        }
        if (toks[1] == "STATS") {
            return cmdStats(state, toks);
        }
        if (toks[1] == "RANK") {
            return cmdRank(state, toks);
        }
        std::cout << "ERR SYNTAX\n";
        return false;
    }
    std::cout << "ERR SYNTAX\n";
    return false;
}

int run(std::istream &input) {
    State state = newState(1000, 1000);
    std::string line;
    while (std::getline(input, line)) {
        if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
            continue;
        }
        std::vector<std::string> toks = tokenizeLine(line);
        if (toks.empty()) {
            continue;
        }
        if (toks[0] == "QUIT") {
            break;
        }
        dispatch(state, toks);
    }
    return 0;
}

int main() {
    return run(std::cin);
}
