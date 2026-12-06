#include "app.hpp"

#include <iostream>

std::vector<std::string> normalize_result(const std::string &text) {
    std::vector<std::string> lines;
    if (text.empty()) {
        return lines;
    }
    lines.push_back(text);
    return lines;
}

std::vector<std::string> dispatch(Store &store, const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    if (tokens.empty()) {
        return lines;
    }
    std::string name = to_upper(tokens[0]);
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (name == "CREATE") {
        return normalize_result(handle_create(store, args));
    }
    if (name == "SET") {
        return normalize_result(handle_set(store, args));
    }
    if (name == "FILTER") {
        return normalize_result(handle_filter(store, args));
    }
    if (name == "PALETTE") {
        return normalize_result(handle_palette(store, args));
    }
    if (name == "STATS") {
        return handle_stats(store, args);
    }
    if (name == "RANK") {
        return handle_rank(store, args);
    }
    if (name == "UNDO") {
        return normalize_result(handle_undo(store, args));
    }
    if (name == "DEL") {
        return normalize_result(handle_del(store, args));
    }
    lines.push_back("ERR UNKNOWN_CMD");
    return lines;
}

int run_stream() {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (to_upper(tokens[0]) == "QUIT") {
            break;
        }
        std::vector<std::string> lines = dispatch(store, tokens);
        for (size_t index = 0; index < lines.size(); index += 1) {
            std::cout << lines[index] << "\n";
        }
    }
    return 0;
}

int main(void) {
    return run_stream();
}
