#include "app.hpp"

#include <iostream>

std::vector<std::string> dispatch(Store &store, History &history,
                                  const std::vector<std::string> &tokens) {
    std::vector<std::string> out;
    std::string cmd = tokens[0];
    for (size_t i = 0; i < cmd.size(); i++) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = static_cast<char>(cmd[i] - 'a' + 'A');
        }
    }
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (cmd == "ADD") {
        return apply_add(store, history, args);
    }
    if (cmd == "UPDATE") {
        return apply_update(store, history, args);
    }
    if (cmd == "MITIGATE") {
        return apply_mitigate(store, history, args);
    }
    if (cmd == "DEL") {
        return apply_delete(store, history, args);
    }
    if (cmd == "UNDO") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        std::string action;
        std::string aid;
        if (!history_undo(history, store, action, aid)) {
            out.push_back("ERR UNDO_EMPTY");
            return out;
        }
        out.push_back("OK UNDO " + action + " " + aid);
        return out;
    }
    if (cmd == "SHOW") {
        return apply_show(store, args);
    }
    if (cmd == "QUERY") {
        return apply_query(store, args);
    }
    if (cmd == "TOP") {
        return apply_top(store, args);
    }
    if (cmd == "STATS") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        out.push_back(stats_line(store));
        return out;
    }
    if (cmd == "LOG") {
        if (!args.empty()) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return history_log(history);
    }
    out.push_back("ERR SYNTAX");
    return out;
}

void run() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens;
        tokenize(line, tokens);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0][0] == '#') {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> result = dispatch(store, history, tokens);
        for (size_t i = 0; i < result.size(); i++) {
            std::cout << result[i] << "\n";
        }
    }
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    run();
    return 0;
}
