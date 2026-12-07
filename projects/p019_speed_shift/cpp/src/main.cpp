#include "app.hpp"

#include <iostream>

static std::string upperAscii(const std::string &token) {
    std::string result = token;
    for (size_t i = 0; i < result.size(); i += 1) {
        if (result[i] >= 'a' && result[i] <= 'z') {
            result[i] = static_cast<char>(result[i] - 'a' + 'A');
        }
    }
    return result;
}

static bool dispatch(Engine &engine, const std::vector<std::string> &tokens,
                     std::vector<std::string> &out) {
    std::string command = upperAscii(tokens[0]);
    if (command == "CAR") {
        out = mutations::carCommand(engine, tokens);
        return true;
    }
    if (command == "TRACK") {
        out = mutations::trackCommand(engine, tokens);
        return true;
    }
    if (command == "RUN") {
        out = mutations::runCommand(engine, tokens);
        return true;
    }
    if (command == "UNDO") {
        out = history::undoCommand(engine, tokens);
        return true;
    }
    if (command == "TOP") {
        out = ranking::topCommand(engine, tokens);
        return true;
    }
    if (command == "LIST") {
        out = query::listCommand(engine, tokens);
        return true;
    }
    if (command == "STATS") {
        out = analytics::statsCommand(engine, tokens);
        return true;
    }
    if (command == "STATE") {
        out = analytics::stateCommand(engine, tokens);
        return true;
    }
    if (command == "QUIT") {
        if (tokens.size() > 1) {
            throw parser::CliError{"EXTRA_ARGS"};
        }
        return false;
    }
    throw parser::CliError{"UNKNOWN"};
}

int main() {
    Engine engine = store::newEngine();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = parser::splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        std::vector<std::string> out;
        bool keepGoing = false;
        try {
            keepGoing = dispatch(engine, tokens, out);
        } catch (const parser::CliError &err) {
            std::cout << "ERR " << err.code << "\n";
            continue;
        }
        if (!keepGoing) {
            break;
        }
        for (size_t i = 0; i < out.size(); i += 1) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}
