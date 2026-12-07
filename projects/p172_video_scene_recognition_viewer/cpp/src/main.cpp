#include "app.hpp"

#include <iostream>
#include <string>

std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens) {
    std::string command = upperText(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "VIDEO") {
        return handleVideo(store, args);
    }
    if (command == "FRAME") {
        return handleFrame(store, args);
    }
    if (command == "SCENE") {
        return handleScene(store, args);
    }
    if (command == "QUERY") {
        return handleQuery(store, args);
    }
    if (command == "TOP") {
        return handleTop(store, args);
    }
    if (command == "STATS") {
        return handleStats(store, args);
    }
    if (command == "UNDO") {
        return handleUndo(store, args);
    }
    return {"ERR CMD"};
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (upperText(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> result = dispatch(store, tokens);
        for (const std::string &row : result) {
            std::cout << row << '\n';
        }
    }
    return 0;
}
