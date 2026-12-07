#include "app.hpp"

#include <iostream>

static std::string toUpper(const std::string &text) {
    std::string result;
    for (std::size_t i = 0; i < text.size(); i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            result.push_back(static_cast<char>(ch - 32));
        } else {
            result.push_back(ch);
        }
    }
    return result;
}

static std::vector<std::string> dispatch(const std::vector<std::string> &tokens,
                                         Arena &arena, History &history) {
    std::string command = toUpper(tokens[0]);
    if (command == "INIT") {
        return cmdInit(arena, history, tokens);
    }
    if (command == "ADD") {
        return cmdAdd(arena, history, tokens);
    }
    if (command == "ACT") {
        return cmdAct(arena, history, tokens);
    }
    if (command == "STEP") {
        return cmdStep(arena, history, tokens);
    }
    if (command == "UNDO") {
        return cmdUndo(arena, history, tokens);
    }
    if (command == "LIST") {
        return cmdList(arena, tokens);
    }
    if (command == "RANK") {
        return cmdRank(arena, tokens);
    }
    if (command == "STATS") {
        return cmdStats(arena, tokens);
    }
    if (command == "STATE") {
        return cmdState(arena, tokens);
    }
    return std::vector<std::string>(1, "ERR SYNTAX");
}

int main(void) {
    Arena arena;
    arena.capacity = 0;
    arena.damageTotal = 0;
    arena.initialized = false;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitTokens(line);
        if (tokens.empty()) {
            continue;
        }
        if (toUpper(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(tokens, arena, history);
        for (std::size_t i = 0; i < lines.size(); i += 1) {
            std::cout << lines[i] << "\n";
        }
    }
    return 0;
}
