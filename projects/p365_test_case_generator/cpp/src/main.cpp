#include "app.hpp"

#include <iostream>

static bool is_mutator(const std::string &cmd) {
    return cmd == "SUITE" || cmd == "ADD" || cmd == "UPD" || cmd == "DEL" || cmd == "GEN";
}

static std::string dispatch_mutation(Store &store, const std::string &cmd, const std::vector<std::string> &rest) {
    if (cmd == "SUITE") {
        return op_suite(store, rest);
    }
    if (cmd == "ADD") {
        return op_add(store, rest);
    }
    if (cmd == "UPD") {
        return op_upd(store, rest);
    }
    if (cmd == "DEL") {
        return op_del(store, rest);
    }
    return op_gen(store, rest);
}

std::string commit(Store &store, History &history, const std::vector<std::string> &tok) {
    Store trial = store;
    std::vector<std::string> rest(tok.begin() + 1, tok.end());
    std::string msg = dispatch_mutation(trial, tok[0], rest);
    if (msg.rfind("ERR", 0) == 0) {
        return msg;
    }
    history_push(history, store, tok[0]);
    store = trial;
    return msg;
}

std::string route(Store &store, History &history, const std::vector<std::string> &tok) {
    std::string cmd = tok[0];
    std::vector<std::string> rest(tok.begin() + 1, tok.end());
    if (is_mutator(cmd)) {
        return commit(store, history, tok);
    }
    if (cmd == "UNDO") {
        if (!rest.empty()) {
            return "ERR ARG";
        }
        Store restored;
        if (!history_undo(history, store, restored)) {
            return "ERR STATE";
        }
        store = restored;
        return "OK UNDO " + std::to_string(history_depth(history));
    }
    if (cmd != "QUERY") {
        return "ERR SYNTAX";
    }
    if (rest.size() < 2) {
        return "ERR ARG";
    }
    std::string sub = rest[1];
    if (sub == "LIST") {
        return op_list(store, rest);
    }
    if (sub == "FIND") {
        return op_find(store, rest);
    }
    if (sub == "TOP") {
        return op_top(store, rest);
    }
    if (sub == "STATS") {
        return op_stats(store, rest);
    }
    if (sub == "EXPORT") {
        return op_export(store, rest);
    }
    return "ERR MODE";
}

int main() {
    Store store;
    History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tok = tokenize(line);
        if (tok.empty()) {
            continue;
        }
        if (tok[0] == "QUIT") {
            break;
        }
        std::string out = route(store, history, tok);
        if (!out.empty()) {
            std::cout << out << "\n";
        }
    }
    return 0;
}
