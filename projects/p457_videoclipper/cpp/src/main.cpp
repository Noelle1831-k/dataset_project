#include "app.hpp"
#include <iostream>

static bool dispatch(Store &store, const std::vector<std::string> &tokens,
    std::vector<std::string> &lines) {
    if (tokens.empty()) {
        return true;
    }
    std::string command = command_name(tokens[0]);
    if (command == "ADD") {
        if (tokens.size() != 5u) {
            lines.push_back("ERR ARG");
            return true;
        }
        lines.push_back(add_clip(store, tokens[1], tokens[2], tokens[3], tokens[4]));
        return true;
    }
    if (command == "TRIM") {
        if (tokens.size() != 4u) {
            lines.push_back("ERR ARG");
            return true;
        }
        lines.push_back(trim_clip(store, tokens[1], tokens[2], tokens[3]));
        return true;
    }
    if (command == "DELETE") {
        if (tokens.size() != 2u) {
            lines.push_back("ERR ARG");
            return true;
        }
        lines.push_back(delete_clip(store, tokens[1]));
        return true;
    }
    if (command == "UNDO") {
        long long steps = 0;
        if (tokens.size() != 2u || !parse_int(tokens[1], steps)) {
            lines.push_back("ERR ARG");
            return true;
        }
        if (undo(store, steps)) {
            lines.push_back("OK " + std::to_string(steps));
        } else {
            lines.push_back("ERR UNDO");
        }
        return true;
    }
    if (command == "LIST") {
        if (tokens.size() != 3u) {
            lines.push_back("ERR ARG");
            return true;
        }
        lines = list_clips(store, tokens[1], tokens[2]);
        return true;
    }
    if (command == "RANK") {
        if (tokens.size() != 2u) {
            lines.push_back("ERR ARG");
            return true;
        }
        lines = ranked_lines(store, tokens[1]);
        return true;
    }
    if (command == "STATS") {
        if (tokens.size() != 1u) {
            lines.push_back("ERR ARG");
            return true;
        }
        lines.push_back(stats_line(store));
        return true;
    }
    if (command == "QUIT") {
        if (tokens.size() != 1u) {
            lines.push_back("ERR ARG");
            return true;
        }
        return false;
    }
    lines.push_back("ERR CMD");
    return true;
}

int main(void) {
    Store store;
    std::string raw_line;
    while (std::getline(std::cin, raw_line)) {
        std::vector<std::string> tokens = tokenize(raw_line);
        if (tokens.empty()) {
            continue;
        }
        std::vector<std::string> lines;
        bool alive = dispatch(store, tokens, lines);
        for (std::size_t index = 0; index < lines.size(); index += 1) {
            std::cout << lines[index] << '\n';
        }
        if (!alive) {
            break;
        }
    }
    return 0;
}
