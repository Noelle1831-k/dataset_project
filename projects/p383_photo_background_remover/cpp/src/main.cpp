#include "app.hpp"

#include <iostream>

static std::string upper_copy(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        char ch = out[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = static_cast<char>(ch - 32);
        }
    }
    return out;
}

std::vector<std::string> dispatch(Store &store, History &history, const std::vector<std::string> &tokens) {
    std::string command = upper_copy(tokens[0]);
    std::vector<std::string> args;
    for (size_t i = 1; i < tokens.size(); ++i) {
        args.push_back(tokens[i]);
    }
    if (command == "DEF") {
        return cmd_def(store, history, args);
    }
    if (command == "BG") {
        return cmd_bg(store, history, args);
    }
    if (command == "SELECT") {
        return cmd_select(store, history, args);
    }
    if (command == "REPLACE") {
        return cmd_replace(store, history, args);
    }
    if (command == "CROP") {
        return cmd_crop(store, history, args);
    }
    if (command == "QUERY") {
        return cmd_query(store, history, args);
    }
    if (command == "TOP") {
        return cmd_top(store, history, args);
    }
    if (command == "STATS") {
        return cmd_stats(store, history, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            throw Err("ARGS");
        }
        return {"OK UNDO " + history.undo(store)};
    }
    throw Err("UNKNOWN");
}

int run(const std::vector<std::string> &lines) {
    Store store;
    History history;
    for (size_t i = 0; i < lines.size(); ++i) {
        std::vector<std::string> tokens = tokenize(lines[i]);
        if (tokens.empty()) {
            continue;
        }
        if (upper_copy(tokens[0]) == "QUIT") {
            break;
        }
        try {
            std::vector<std::string> out = dispatch(store, history, tokens);
            for (size_t j = 0; j < out.size(); ++j) {
                std::cout << out[j] << "\n";
            }
        } catch (const Err &err) {
            std::cout << err.render() << "\n";
        }
    }
    return 0;
}

int main() {
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    return run(lines);
}
