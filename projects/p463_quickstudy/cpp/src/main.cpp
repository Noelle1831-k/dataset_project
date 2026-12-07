#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch_command(const std::string &command, const std::string &payload) {
    if (command == "ADD") {
        return do_add(payload);
    }
    if (command == "UPDATE") {
        return do_update(payload);
    }
    if (command == "DELETE") {
        return do_delete(payload);
    }
    if (command == "SEARCH") {
        return query_search(payload);
    }
    if (command == "TOP") {
        return ranking_top(payload);
    }
    if (command == "PLAN") {
        return ranking_plan(payload);
    }
    if (command == "STATS") {
        if (!payload.empty()) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return analytics_stats();
    }
    if (command == "UNDO") {
        if (!payload.empty()) {
            return std::vector<std::string>{"ERR SYNTAX"};
        }
        return history_undo();
    }
    return std::vector<std::string>{"ERR UNKNOWN"};
}

int main(void) {
    store_reset();
    history_clear();
    std::string line;
    while (std::getline(std::cin, line)) {
        std::string command;
        std::string payload;
        command_split(line, command, payload);
        if (command.empty()) {
            continue;
        }
        if (command == "QUIT") {
            break;
        }
        std::vector<std::string> result = dispatch_command(command, payload);
        for (std::size_t index = 0; index < result.size(); ++index) {
            std::cout << result[index] << '\n';
        }
    }
    return 0;
}
