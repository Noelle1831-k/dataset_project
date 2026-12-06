#include "app.hpp"
#include <iostream>

std::string dispatch(Store &store, History &history, const std::string &command,
                     const std::vector<std::string> &args) {
    if (command == "ADD") {
        return cmd_add(store, history, args);
    }
    if (command == "UPDATE") {
        return cmd_update(store, history, args);
    }
    if (command == "DEL") {
        return cmd_del(store, history, args);
    }
    if (command == "ROUTE") {
        return cmd_route(store, args);
    }
    if (command == "ALT") {
        return cmd_alt(store, args);
    }
    if (command == "LIST") {
        return cmd_list(store, args);
    }
    if (command == "STATS") {
        return cmd_stats(store, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR ARGS";
        }
        return apply_undo(store, history);
    }
    return "ERR CMD";
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Store store;
    History history;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string command;
        std::vector<std::string> args;
        if (!parse_line(raw, command, args)) {
            continue;
        }
        if (command == "QUIT") {
            if (!args.empty()) {
                std::cout << "ERR ARGS\n";
                continue;
            }
            break;
        }
        std::string answer;
        try {
            answer = dispatch(store, history, command, args);
        } catch (...) {
            answer = "ERR INTERNAL";
        }
        std::cout << answer << "\n";
    }
    return 0;
}
