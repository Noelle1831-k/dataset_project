#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch(Store &store, History &history,
                                  const Tokens &tokens) {
    if (tokens.cmd == "ADD") {
        return do_add(store, history, tokens.args);
    }
    if (tokens.cmd == "OBSERVE") {
        return do_observe(store, history, tokens.args);
    }
    if (tokens.cmd == "QUARANTINE") {
        return do_quarantine(store, history, tokens.args);
    }
    if (tokens.cmd == "PURGE") {
        return do_purge(store, history, tokens.args);
    }
    if (tokens.cmd == "UNDO") {
        std::vector<std::string> out;
        if (!tokens.args.empty()) {
            out.push_back("ERR ARGS");
            return out;
        }
        std::string action = history.undo(store);
        if (action.empty()) {
            out.push_back("ERR NOHIST");
            return out;
        }
        out.push_back("OK UNDO " + action);
        return out;
    }
    if (tokens.cmd == "LIST") {
        return do_list(store, tokens.args);
    }
    if (tokens.cmd == "TOP") {
        return do_top(store, tokens.args);
    }
    if (tokens.cmd == "HEALTH") {
        return do_health(store, tokens.args);
    }
    std::vector<std::string> unknown;
    unknown.push_back("ERR UNKNOWN");
    return unknown;
}

std::vector<std::string> run(const std::vector<std::string> &lines) {
    Store store;
    History history;
    std::vector<std::string> output;
    for (std::size_t i = 0; i < lines.size(); ++i) {
        Tokens tokens = tokenize(lines[i]);
        if (tokens.cmd.empty()) {
            continue;
        }
        if (tokens.cmd == "QUIT") {
            break;
        }
        std::vector<std::string> produced = dispatch(store, history, tokens);
        for (std::size_t j = 0; j < produced.size(); ++j) {
            output.push_back(produced[j]);
        }
    }
    return output;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    std::vector<std::string> output = run(lines);
    for (std::size_t i = 0; i < output.size(); ++i) {
        std::cout << output[i] << "\n";
    }
    return 0;
}
