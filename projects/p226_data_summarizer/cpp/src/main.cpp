#include "app.hpp"
#include <iostream>
#include <string>

namespace dsx {

namespace {

const char *QUIT_SIGNAL = "__QUIT__";

std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &tokens) {
    std::string command = commandOf(tokens);
    if (command.empty()) {
        return "";
    }
    if (command == "QUIT") {
        if (tokens.size() != 1) {
            return "ERR SYNTAX";
        }
        return QUIT_SIGNAL;
    }
    if (command == "CREATE") {
        return doCreate(store, tokens);
    }
    if (command == "ADD") {
        return doAdd(store, tokens, history);
    }
    if (command == "UPDATE") {
        return doUpdate(store, tokens, history);
    }
    if (command == "DEL") {
        return doDelete(store, tokens, history);
    }
    if (command == "UNDO") {
        return doUndo(store, tokens, history);
    }
    if (command == "LIST") {
        return doList(store, tokens);
    }
    if (command == "RANK") {
        return doRank(store, tokens);
    }
    if (command == "SUMMARY") {
        return doSummary(store, tokens);
    }
    if (command == "GROUPS") {
        return doGroups(store, tokens);
    }
    return "ERR SYNTAX";
}

}  // namespace

}  // namespace dsx

int main(void) {
    dsx::Store store;
    dsx::History history;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> tokens = dsx::tokenize(line);
        std::string output = dsx::dispatch(store, history, tokens);
        if (output == dsx::QUIT_SIGNAL) {
            break;
        }
        if (!output.empty()) {
            std::cout << output << "\n";
        }
    }
    return 0;
}
