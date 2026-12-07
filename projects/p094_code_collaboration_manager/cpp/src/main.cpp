#include "app.hpp"

#include <iostream>

static std::string dispatch(Store &store, const std::vector<std::string> &tokens) {
    const std::string &cmd = tokens[0];
    if (cmd == "DEV") {
        return handleDev(store, tokens);
    } else if (cmd == "FILE") {
        return handleFile(store, tokens);
    } else if (cmd == "OPEN") {
        return handleOpen(store, tokens);
    } else if (cmd == "EDIT") {
        return handleEdit(store, tokens);
    } else if (cmd == "COMMIT") {
        return handleCommit(store, tokens);
    } else if (cmd == "UNDO") {
        return undo(store, tokens);
    } else if (cmd == "QUERY") {
        return handleQuery(store, tokens);
    } else if (cmd == "FIND") {
        return handleFind(store, tokens);
    } else if (cmd == "REVIEW") {
        return handleReview(store, tokens);
    } else if (cmd == "TOP") {
        return handleTop(store, tokens);
    } else if (cmd == "STATS") {
        return handleStats(store, tokens);
    }
    return "ERR SYNTAX";
}

static int run() {
    Store store;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = tokenize(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            break;
        }
        std::cout << dispatch(store, tokens) << "\n";
    }
    return 0;
}

int main() {
    return run();
}
