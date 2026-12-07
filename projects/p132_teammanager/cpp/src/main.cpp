#include "app.hpp"

#include <iostream>

std::string upperHead(const std::string& text) {
    std::string out = text;
    for (std::size_t i = 0; i < out.size(); i += 1) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 'a' + 'A');
        }
    }
    return out;
}

bool dispatch(TeamState& state, const std::string& line, std::vector<std::string>& out) {
    std::vector<std::string> tokens = tokenize(line);
    out.clear();
    if (tokens.empty()) {
        return true;
    }
    std::string head = upperHead(tokens[0]);
    if (head == "QUIT") {
        return false;
    }
    if (head == "INIT") {
        out = cmdInit(state, tokens);
    } else if (head == "SIGN") {
        out = cmdSign(state, tokens);
    } else if (head == "TRAIN") {
        out = cmdTrain(state, tokens);
    } else if (head == "RELEASE") {
        out = cmdRelease(state, tokens);
    } else if (head == "MATCH") {
        out = cmdMatch(state, tokens);
    } else if (head == "UNDO") {
        out = cmdUndo(state, tokens);
    } else if (head == "QUERY") {
        out = cmdQuery(state, tokens);
    } else if (head == "STATS") {
        out = cmdStats(state, tokens);
    } else if (head == "STATE") {
        out = cmdState(state, tokens);
    } else {
        out.push_back("ERR CMD");
    }
    return true;
}

int main(void) {
    TeamState state;
    newState(state, 0, 0);
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> out;
        bool keepGoing = dispatch(state, line, out);
        for (std::size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
        if (!keepGoing) {
            break;
        }
    }
    return 0;
}
