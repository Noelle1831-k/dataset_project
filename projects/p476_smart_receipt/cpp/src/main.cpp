#include "app.hpp"
#include <iostream>

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens) {
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    const std::string &command = tokens[0];
    if (command == "ADD") {
        return std::vector<std::string>(1, apply_add(store, history, args));
    }
    if (command == "UPD") {
        return std::vector<std::string>(1, apply_upd(store, history, args));
    }
    if (command == "DEL") {
        return std::vector<std::string>(1, apply_del(store, history, args));
    }
    if (command == "GET") {
        return handle_get(store, args);
    }
    if (command == "LIST") {
        return handle_list(store, args);
    }
    if (command == "TOP") {
        return handle_top(store, args);
    }
    if (command == "STAT") {
        return handle_stat(store, args);
    }
    if (command == "UNDO") {
        return std::vector<std::string>(1, history.undo(store));
    }
    return std::vector<std::string>(1, "ERR CMD");
}

int run_stream() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> out = dispatch(store, history, tokens);
        for (size_t i = 0; i < out.size(); ++i) {
            std::cout << out[i] << "\n";
        }
    }
    return 0;
}

int main() {
    return run_stream();
}
