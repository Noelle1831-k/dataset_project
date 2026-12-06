#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {
std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens) {
    std::vector<std::string> argv(tokens.begin() + 1, tokens.end());
    const std::string &command = tokens[0];
    if (command == "ADD") {
        return std::vector<std::string>(1, cmd_add(store, history, argv));
    }
    if (command == "UPD") {
        return std::vector<std::string>(1, cmd_update(store, history, argv));
    }
    if (command == "DEL") {
        return std::vector<std::string>(1, cmd_delete(store, history, argv));
    }
    if (command == "LOG") {
        return std::vector<std::string>(1, cmd_log(store, history, argv));
    }
    if (command == "UNDO") {
        need_args(argv, 0);
        return std::vector<std::string>(1, cmd_undo(store, history));
    }
    if (command == "LIST") {
        need_args(argv, 0);
        return list_lines(store);
    }
    if (command == "TOP") {
        return std::vector<std::string>(1, cmd_top(store, argv));
    }
    if (command == "SEARCH") {
        return std::vector<std::string>(1, cmd_search(store, argv));
    }
    if (command == "PLAN") {
        return std::vector<std::string>(1, cmd_plan(store, argv));
    }
    if (command == "STATS") {
        need_args(argv, 0);
        return std::vector<std::string>(1, cmd_stats(store));
    }
    throw AppError("ERR SYNTAX");
}
}

int main(void) {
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
        try {
            std::vector<std::string> produced = dispatch(store, history, tokens);
            for (std::size_t i = 0; i < produced.size(); i += 1) {
                std::cout << produced[i] << "\n";
            }
        } catch (const AppError &err) {
            std::cout << err.code << "\n";
        }
    }
    return 0;
}
