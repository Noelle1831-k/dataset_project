#include "app.hpp"

std::vector<std::string> dispatch(Engine &state, const std::string &line) {
    std::vector<std::string> tokens = tokenize(line);
    if (tokens.empty()) {
        return {};
    }
    std::string command = upperText(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "CANVAS") {
        return commandCanvas(state, args);
    }
    if (command == "TILE") {
        return commandTile(state, args);
    }
    if (command == "PLACE") {
        return commandPlace(state, args);
    }
    if (command == "ERASE") {
        return commandErase(state, args);
    }
    if (command == "UNDO") {
        return commandUndo(state, args);
    }
    if (command == "RANK") {
        return commandRank(state, args);
    }
    if (command == "STATS") {
        return commandStats(state, args);
    }
    return {"ERR UNKNOWN_CMD"};
}

void run(std::istream &input) {
    Engine state;
    std::string raw;
    while (std::getline(input, raw)) {
        std::string line = trimText(raw);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        if (upperText(line) == "QUIT") {
            break;
        }
        std::vector<std::string> output;
        try {
            output = dispatch(state, line);
        } catch (...) {
            output = {"ERR INTERNAL"};
        }
        for (std::size_t index = 0; index < output.size(); index += 1) {
            std::cout << output[index] << '\n';
        }
    }
}

int main() {
    run(std::cin);
    return 0;
}
