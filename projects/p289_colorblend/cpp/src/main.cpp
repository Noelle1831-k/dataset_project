#include "app.hpp"

#include <exception>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<std::string> execute(Store &store, History &history,
                                const std::vector<std::string> &tokens) {
    std::string command = tokens[0];
    if (command == "ADD" || command == "SET" || command == "DEL") {
        std::vector<Stop> snapshot = store.snapshot();
        std::string reply = apply_mutation(store, tokens);
        if (reply.rfind("OK ", 0) == 0) {
            history.push(snapshot);
        }
        return {reply};
    }
    if (command == "UNDO") {
        if (tokens.size() != 1) {
            throw std::runtime_error("ARGS");
        }
        return {undo_last(store, history)};
    }
    if (command == "BLEND") {
        if (tokens.size() != 2) {
            throw std::runtime_error("ARGS");
        }
        int pos = static_cast<int>(parse_int(tokens[1], 0, 1000));
        std::vector<int> color = blend_color(store, pos);
        if (color.empty()) {
            return {"ERR EMPTY"};
        }
        return {"OK BLEND " + std::to_string(color[0]) + " " +
            std::to_string(color[1]) + " " + std::to_string(color[2]) + " " +
            std::to_string(color[3])};
    }
    if (command == "LIST") {
        if (tokens.size() != 1) {
            throw std::runtime_error("ARGS");
        }
        return format_listing(store);
    }
    if (command == "TOP") {
        if (tokens.size() != 2) {
            throw std::runtime_error("ARGS");
        }
        int count = static_cast<int>(parse_int(tokens[1], 1, 50));
        return format_top(store, count);
    }
    if (command == "STATS") {
        if (tokens.size() != 1) {
            throw std::runtime_error("ARGS");
        }
        return {format_stats(store)};
    }
    return {"ERR CMD"};
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() == 1) {
                break;
            }
            std::cout << "ERR ARGS" << '\n';
            continue;
        }
        std::vector<std::string> lines;
        try {
            lines = execute(store, history, tokens);
        } catch (const std::exception &error) {
            lines.push_back("ERR " + std::string(error.what()));
        }
        for (std::size_t index = 0; index < lines.size(); ++index) {
            std::cout << lines[index] << '\n';
        }
    }
    return 0;
}
