#include "app.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {

std::vector<std::string> handle(const std::string &command,
                                const std::vector<std::string> &args,
                                Store &store, History &history) {
    if (command == "STATS") {
        return Analytics::stats(store, args);
    }
    if (command == "LIST") {
        return Query::list_threats(store, args);
    }
    if (command == "RANK") {
        return Ranking::rank(store, args);
    }
    bool handled = false;
    std::string response = Mutations::dispatch(store, history, command, args, handled);
    if (handled) {
        return {response};
    }
    return {"ERR UNKNOWN_CMD"};
}

bool execute(const std::string &line, Store &store, History &history,
             std::vector<std::string> &output) {
    std::vector<std::string> tokens = Parser::tokenize(line);
    if (tokens.empty()) {
        return true;
    }
    std::string command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "QUIT") {
        if (!args.empty()) {
            output.push_back("ERR ARGS");
            return true;
        }
        return false;
    }
    std::vector<std::string> result = handle(command, args, store, history);
    for (const std::string &item : result) {
        output.push_back(item);
    }
    return true;
}

}

int main() {
    Store store;
    History history;
    std::string raw_line;
    while (std::getline(std::cin, raw_line)) {
        if (!raw_line.empty() && raw_line.back() == '\r') {
            raw_line.pop_back();
        }
        std::vector<std::string> output;
        if (!execute(raw_line, store, history, output)) {
            break;
        }
        for (const std::string &line : output) {
            std::cout << line << '\n';
        }
    }
    return 0;
}
