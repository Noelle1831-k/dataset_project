#include "app.hpp"

static std::vector<std::string> dispatch(Store &st, const std::vector<std::string> &tokens) {
    if (tokens.empty()) {
        return {};
    }
    const std::string &cmd = tokens[0];
    if (cmd == "ADD") {
        return handleAdd(st, tokens);
    }
    if (cmd == "UPD") {
        return handleUpd(st, tokens);
    }
    if (cmd == "DEL") {
        return handleDel(st, tokens);
    }
    if (cmd == "GOAL") {
        return handleGoal(st, tokens);
    }
    if (cmd == "LIST") {
        return handleList(st, tokens);
    }
    if (cmd == "RANK") {
        return handleRank(st, tokens);
    }
    if (cmd == "STATS") {
        return handleStats(st);
    }
    if (cmd == "UNDO") {
        return handleUndo(st);
    }
    return {"ERR SYNTAX"};
}

int main(void) {
    std::ios::sync_with_stdio(false);
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenizeLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens.size() == 1 && tokens[0] == "QUIT") {
            break;
        }
        std::vector<std::string> produced = dispatch(store, tokens);
        for (size_t i = 0; i < produced.size(); i += 1) {
            std::cout << produced[i] << "\n";
        }
    }
    return 0;
}
