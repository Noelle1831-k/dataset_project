#include "app.hpp"

#include <iostream>

namespace {

void handleUndo(Store &store, History &hist, const std::vector<std::string> &args) {
    if (!args.empty()) {
        fail(ERR_SYNTAX);
        return;
    }
    std::string label;
    if (!hist.undo(store, label)) {
        fail(ERR_NO_HISTORY);
        return;
    }
    std::printf("OK UNDO %s\n", label.c_str());
}

void dispatch(Store &store, History &hist, const std::vector<std::string> &tokens) {
    const std::string &command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "CREATE") {
        handleCreate(store, hist, args);
    } else if (command == "INSERT") {
        handleInsert(store, hist, args);
    } else if (command == "UPDATE") {
        handleUpdate(store, hist, args);
    } else if (command == "DELETE") {
        handleDelete(store, hist, args);
    } else if (command == "FILTER") {
        handleFilter(store, hist, args);
    } else if (command == "SORT") {
        handleSort(store, hist, args);
    } else if (command == "GROUP") {
        handleGroup(store, hist, args);
    } else if (command == "TOP") {
        handleTop(store, hist, args);
    } else if (command == "STATS") {
        handleStats(store, hist, args);
    } else if (command == "TABLES") {
        handleTables(store, hist, args);
    } else if (command == "UNDO") {
        handleUndo(store, hist, args);
    } else {
        fail(ERR_UNKNOWN_CMD);
    }
}

}  // namespace

int main() {
    Store store;
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = splitLine(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT") {
            if (tokens.size() > 1) {
                fail(ERR_SYNTAX);
            }
            break;
        }
        dispatch(store, hist, tokens);
    }
    return 0;
}
