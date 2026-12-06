#include "app.hpp"

#include <algorithm>
#include <iostream>

Result dispatch(Store &store, History &history, const std::vector<std::string> &tokens) {
    std::string cmd = tokens[0];
    for (size_t i = 0; i < cmd.size(); ++i) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = static_cast<char>(cmd[i] - 32);
        }
    }
    if (cmd == "ADD") {
        return handleAdd(store, history, tokens);
    }
    if (cmd == "LOG") {
        return handleLog(store, history, tokens);
    }
    if (cmd == "UPDATE") {
        return handleUpdate(store, history, tokens);
    }
    if (cmd == "RESOLVE") {
        return handleResolve(store, history, tokens);
    }
    if (cmd == "DEL") {
        return handleDel(store, history, tokens);
    }
    if (cmd == "LIST") {
        return handleList(store, history, tokens);
    }
    if (cmd == "RANK") {
        return handleRank(store, history, tokens);
    }
    if (cmd == "STATS") {
        return handleStats(store, history, tokens);
    }
    if (cmd == "TREND") {
        return handleTrend(store, history, tokens);
    }
    if (cmd == "UNDO") {
        return historyUndo(store, history, tokens);
    }
    return makeErr("CMD");
}

int main(void) {
    std::ios::sync_with_stdio(false);
    std::cin.tie(NULL);
    Store store;
    storeReset(store);
    History history;
    history.limit = 4096;
    history.applied = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        std::string head = tokens[0];
        for (size_t i = 0; i < head.size(); ++i) {
            if (head[i] >= 'a' && head[i] <= 'z') {
                head[i] = static_cast<char>(head[i] - 32);
            }
        }
        if (head == "QUIT") {
            break;
        }
        Result res = dispatch(store, history, tokens);
        for (size_t i = 0; i < res.lines.size(); ++i) {
            std::cout << res.lines[i] << "\n";
        }
    }
    return 0;
}
