#include "app.hpp"

#include <iostream>

std::string report_command(Store &store, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        return "ERR ARG";
    }
    std::string mode = tokens[1];
    for (std::size_t i = 0; i < mode.size(); i += 1) {
        mode[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(mode[i])));
    }
    if (mode == "TOP") {
        return top_report(store, tokens);
    }
    if (mode == "HERO") {
        return hero_report(store, tokens);
    }
    if (mode == "RANGE") {
        return range_report(store, tokens);
    }
    if (mode == "STATS") {
        return tokens.size() == 2 ? stats_report(store) : "ERR ARG";
    }
    if (mode == "FIND") {
        return find_by_name(store, tokens);
    }
    return "ERR MODE";
}

std::string undo_command(Store &store, History &history,
                         const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return "ERR ARG";
    }
    ParseResult steps = parse_bounded(tokens[1], 0, 512);
    if (!steps.ok()) {
        return "ERR " + steps.code;
    }
    int restored = history_undo(history, store, static_cast<int>(steps.value));
    return "OK UNDO " + std::to_string(restored);
}

std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &tokens) {
    std::string command = tokens[0];
    for (std::size_t i = 0; i < command.size(); i += 1) {
        command[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(command[i])));
    }
    if (command == "INIT") {
        if (tokens.size() != 1) {
            return "ERR ARG";
        }
        reset_store(store);
        history_clear(history);
        return "OK INIT";
    }
    if (command == "ADD") {
        return add_command(store, history, tokens);
    }
    if (command == "TRAIN") {
        return train_command(store, history, tokens);
    }
    if (command == "FIGHT") {
        return fight_command(store, history, tokens);
    }
    if (command == "UNDO") {
        return undo_command(store, history, tokens);
    }
    if (command == "REPORT") {
        return report_command(store, tokens);
    }
    return "ERR CMD";
}

int run() {
    Store store = make_store();
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string command = tokens[0];
        for (std::size_t i = 0; i < command.size(); i += 1) {
            command[i] = static_cast<char>(
                std::toupper(static_cast<unsigned char>(command[i])));
        }
        if (command == "QUIT") {
            break;
        }
        std::string reply;
        try {
            reply = dispatch(store, history, tokens);
        } catch (...) {
            reply = "ERR CMD";
        }
        std::cout << reply << "\n";
    }
    return 0;
}

int main() {
    return run();
}
