#include "app.hpp"

std::string dispatch(const std::vector<std::string> &tokens, Store &store, History &history) {
    const std::string &command = tokens[0];
    std::vector<std::string> args(tokens.begin() + 1, tokens.end());
    if (command == "ADD") {
        return addDocument(store, history, args);
    }
    if (command == "UPDATE") {
        return updateDocument(store, history, args);
    }
    if (command == "DELETE") {
        return deleteDocument(store, history, args);
    }
    if (command == "UNDO") {
        if (!args.empty()) {
            return "ERR SYNTAX";
        }
        return history.undo(store);
    }
    if (command == "LIST") {
        std::vector<std::string> rows = listDocuments(store, args);
        for (const std::string &row : rows) {
            std::cout << row << "\n";
        }
        return "";
    }
    if (command == "TOP") {
        std::vector<std::string> rows = topDocuments(store, args);
        for (const std::string &row : rows) {
            std::cout << row << "\n";
        }
        return "";
    }
    if (command == "STATS") {
        return statsDocuments(store, args);
    }
    return "ERR CMD";
}

int run() {
    Store store;
    History history;
    std::string raw;
    while (std::getline(std::cin, raw)) {
        std::string line = trim(raw);
        if (line.empty()) {
            continue;
        }
        if (line == "QUIT") {
            break;
        }
        std::vector<std::string> tokens = tokenize(line);
        std::string result;
        try {
            result = dispatch(tokens, store, history);
        } catch (...) {
            result = "ERR ARG";
        }
        if (!result.empty()) {
            std::cout << result << "\n";
        }
    }
    return 0;
}

int main() {
    return run();
}
