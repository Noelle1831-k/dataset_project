#include "app.hpp"

std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    if (command == "RESET") {
        return reset(store, history, tokens);
    }
    if (command == "PLACE") {
        return place(store, history, tokens);
    }
    if (command == "REMOVE") {
        return remove(store, history, tokens);
    }
    if (command == "UNDO") {
        if (!store.hasCanvas()) {
            return "ERR NO_CANVAS";
        }
        if (tokens.size() != 1) {
            return "ERR ARG";
        }
        return history.undo(store);
    }
    if (command == "SHOW") {
        return show(store, tokens);
    }
    if (command == "TOP") {
        return top(store, tokens);
    }
    if (command == "STATS") {
        if (!store.hasCanvas()) {
            return "ERR NO_CANVAS";
        }
        if (tokens.size() != 1) {
            return "ERR ARG";
        }
        return stats(store);
    }
    return "ERR UNKNOWN_COMMAND";
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens.size() == 1 &&
            (tokens[0] == "QUIT" || tokens[0] == "EOF")) {
            break;
        }
        std::string result = dispatch(store, history, tokens);
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}
